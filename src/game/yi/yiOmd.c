/* tu_132 0x180b70-0x184ea0: medium; ~yi (config/tu_map.tsv) */
/* Turns map geometry into an OMD model that effects can draw. The draw packets of the map are run through a small
 * software VIF, and the triangles, colors and texture coordinates are read from the VU memory it fills. Either one
 * whole map object is converted, or all triangles that touch an X-Z rectangle, as Earthquake (09342) does; the other
 * triangles of the same packets can go into a second model. Called through yiMap.c. */
#include "common.h"
#include "ffx/model_work.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_vu0.h"
#include "ffx/model_draw_types.h"
#include "ffx/vif.h"

void *yiMalloc(int size);

enum { YI_VU_QWORDS = 1024, YI_VU_ADDR_MASK = YI_VU_QWORDS - 1 };
enum { YI_VL_32, YI_VL_16, YI_VL_8, YI_VL_5_5_5_1 };
enum { YI_VN_SCALAR, YI_VN_VEC2, YI_VN_VEC3, YI_VN_VEC4 };

typedef struct {
    u32 w[4];
} YiVuQ;

typedef struct {
    YiVuQ vu[YI_VU_QWORDS];
    union {
        struct {
            u32 b0 : 7;
            u32 dbf : 1;
        } f;
        u64 q;
        u32 w;
    } stat;
    u32 w4008;
    u8 pad400C[0x44];
    u32 row[4];
    u32 col[4];
    u32 mask;
    u32 top;
    u32 tops;
    u32 base;
    u32 offset;
    u32 mode;
    u32 mark;
    u8 wl;
    u8 cl;
} YiVifCtx;

void yiVifCtx_Clear(YiVifCtx *o) {
    int i;
    int *p = (int *)o->vu;
    for (i = 0; i < YI_VU_QWORDS; i++) {
        p[0] = p[1] = p[2] = p[3] = 0;
        p += 4;
    }
    o->stat.w = 0;
    o->w4008 = 0;
    o->row[0] = o->row[1] = o->row[2] = o->row[3] = 0;
    o->col[0] = o->col[1] = o->col[2] = o->col[3] = 0;
    o->base = 0;
    o->offset = 0;
    o->top = 0;
    o->tops = 0;
    o->mode = 0;
    o->mark = 0;
    o->wl = 0;
    o->cl = 0;
}

void yiVifCtx_Dump(void *unused) {
    int i;
    int j;

    for (i = 0; i < YI_VU_QWORDS; i++) {
        for (j = 0; j < 4; j++) {
        }
        if ((i & 0xF) == 0) {
            sceGsSyncV(0);
        }
    }
}

typedef union {
    u32 w;
    struct {
        u16 imm;
        u8 num;
        u8 cmd;
    } s;
    struct {
        u8 cl;
        u8 wl;
        u8 num;
        u8 cmd;
    } c;
    struct {
        u16 imm;
        u8 num;
        struct {
            u8 vl : 2;
            u8 vn : 2;
            u8 pad : 4;
        } b;
    } b;
} YiVifCode;



/* the two-bit fields of an UNPACK command: vl at bit 0, vn at bit 2 */
static inline u64 yi_vif_field(u64 v, int pos)
{
    return (v >> pos) & 3;
}

s32 yiExecVIFpacketUNPACK(YiVifCtx *ctx, u32 *packet, YiVifCode *code)
{
    u64 vl = yi_vif_field(code->s.cmd, 0);
    u64 vn = yi_vif_field(code->s.cmd, 2);
    u64 relative = code->s.imm >> 15;
    u32 addr = code->s.imm & YI_VU_ADDR_MASK;
    u32 *p = packet;
    u32 data;
    int bits;
    int i;
    int j;

    if (relative == 1) {
        addr += ctx->tops;
    }
    switch (vl) {
    case YI_VL_32:
        switch (vn) {
        case YI_VN_SCALAR:
            for (i = 0; i < code->s.num; i++) {
                u32 *dst = ctx->vu[addr].w;
                data = *p++;
                dst[0] = data;
                dst[1] = data;
                dst[2] = data;
                dst[3] = data;
                addr++;
                if (addr >= YI_VU_QWORDS) {
                    YI_BREAK();
                }
            }
            break;
        case YI_VN_VEC2:
        case YI_VN_VEC3:
        case YI_VN_VEC4:
            for (i = 0; i < code->s.num; i++) {
                for (j = 0; j <= vn; j++) {
                    data = *p++;
                    ctx->vu[addr].w[j] = data;
                }
                addr++;
                if (addr >= YI_VU_QWORDS) {
                    YI_BREAK();
                }
            }
            break;
        }
        break;
    case YI_VL_16:
        bits = 0;
        switch (vn) {
        case YI_VN_SCALAR:
            for (i = 0; i < code->s.num; i++) {
                u32 *dst = ctx->vu[addr].w;
                if (bits == 0) {
                    data = *p++;
                    bits = 16;
                } else {
                    data >>= 16;
                    bits -= 16;
                }
                dst[0] = data & 0xFFFF;
                dst[1] = data & 0xFFFF;
                dst[2] = data & 0xFFFF;
                dst[3] = data & 0xFFFF;
                addr++;
                if (addr >= YI_VU_QWORDS) {
                    YI_BREAK();
                }
            }
            break;
        case YI_VN_VEC2:
        case YI_VN_VEC3:
        case YI_VN_VEC4:
            for (i = 0; i < code->s.num; i++) {
                for (j = 0; j <= vn; j++) {
                    if (bits == 0) {
                        data = *p++;
                        bits = 16;
                    } else {
                        data >>= 16;
                        bits -= 16;
                    }
                    ctx->vu[addr].w[j] = data & 0xFFFF;
                }
                addr++;
                if (addr >= YI_VU_QWORDS) {
                    YI_BREAK();
                }
            }
            break;
        }
        break;
    case YI_VL_8:
        bits = 0;
        switch (vn) {
        case YI_VN_SCALAR:
            for (i = 0; i < code->s.num; i++) {
                u32 *dst = ctx->vu[addr].w;
                if (bits == 0) {
                    data = *p++;
                    bits = 24;
                } else {
                    data >>= 8;
                    bits -= 8;
                }
                dst[0] = data & 0xFF;
                dst[1] = data & 0xFF;
                dst[2] = data & 0xFF;
                dst[3] = data & 0xFF;
                addr++;
                if (addr >= YI_VU_QWORDS) {
                    YI_BREAK();
                }
            }
            break;
        case YI_VN_VEC2:
        case YI_VN_VEC3:
        case YI_VN_VEC4:
            for (i = 0; i < code->s.num; i++) {
                for (j = 0; j <= vn; j++) {
                    if (bits == 0) {
                        data = *p++;
                        bits = 24;
                    } else {
                        data >>= 8;
                        bits -= 8;
                    }
                    ctx->vu[addr].w[j] = data & 0xFF;
                }
                addr++;
                if (addr >= YI_VU_QWORDS) {
                    YI_BREAK();
                }
            }
            break;
        }
        break;
    case YI_VL_5_5_5_1:
        bits = 0;
        for (i = 0; i < code->s.num; i++) {
            u32 *dst = ctx->vu[addr].w;
            if (bits == 0) {
                data = *p++;
                bits = 16;
            } else {
                data >>= 16;
                bits -= 16;
            }
            dst[0] = (data & 0x1F) << 3;
            dst[1] = ((data >> 5) & 0x1F) << 3;
            dst[2] = ((data >> 10) & 0x1F) << 3;
            dst[3] = ((data >> 15) & 1) << 7;
            addr++;
            if (addr >= YI_VU_QWORDS) {
                YI_BREAK();
            }
        }
        break;
    }
    return p - packet;
}

s32 yiExecVIFpacket(YiVifCtx *ctx, u32 *packet, u32 len)
{
    u32 *p = packet;
    YiVifCode code;
    u32 cmd;
    int i;

    while ((u32)(p - packet) < len) {
        code.w = *p++;
        cmd = code.s.cmd;
        cmd &= 0x7F;
        if ((cmd & VIF_OPCODE(VIF_UNPACK)) == VIF_OPCODE(VIF_UNPACK)) {
            cmd = VIF_OPCODE(VIF_UNPACK);
        }
        /* Only MSCAL, MSCALF and MSCNT end the packet scan. */
        switch (cmd) {
        case VIF_OPCODE(VIF_NOP):
        case VIF_OPCODE(VIF_MSKPATH3):
        case VIF_OPCODE(VIF_FLUSHE):
        case VIF_OPCODE(VIF_FLUSH):
        case VIF_OPCODE(VIF_FLUSHA):
            continue;
        case VIF_OPCODE(VIF_STCYCL):
            ctx->wl = code.s.imm >> 8;
            ctx->cl = code.c.cl;
            continue;
        case VIF_OPCODE(VIF_OFFSET):
            ctx->offset = code.s.imm & YI_VU_ADDR_MASK;
            ctx->stat.f.dbf = 0;
            ctx->tops = ctx->base;
            continue;
        case VIF_OPCODE(VIF_BASE):
            {
                u32 v = code.s.imm & YI_VU_ADDR_MASK;
                ctx->base = v;
                ctx->stat.f.dbf = 0;
                ctx->tops = v;
            }
            continue;
        case VIF_OPCODE(VIF_ITOP):
            ctx->tops = code.s.imm & YI_VU_ADDR_MASK;
            continue;
        case VIF_OPCODE(VIF_STMOD):
            ctx->mode = code.s.imm & 3;
            continue;
        case VIF_OPCODE(VIF_MARK):
            ctx->mark = code.s.imm;
            continue;
        case VIF_OPCODE(VIF_MSCAL):
        case VIF_OPCODE(VIF_MSCALF):
        case VIF_OPCODE(VIF_MSCNT):
            ctx->top = ctx->tops;
            if (ctx->stat.f.dbf != 0) {
                ctx->tops = ctx->base;
                ctx->stat.f.dbf = 0;
            } else {
                ctx->tops = ctx->base + ctx->offset;
                ctx->stat.f.dbf = 1;
            }
            break;
        case VIF_OPCODE(VIF_STMASK):
            ctx->mask = *p++;
            continue;
        case VIF_OPCODE(VIF_STROW):
            for (i = 0; i < 4; i++) {
                ctx->row[i] = *p++;
            }
            continue;
        case VIF_OPCODE(VIF_STCOL):
            for (i = 0; i < 4; i++) {
                ctx->col[i] = *p++;
            }
            continue;
        case VIF_OPCODE(VIF_MPG):
            for (i = 0; i < code.s.num; i++) {
                p += 2;
            }
            continue;
        case VIF_OPCODE(VIF_DIRECT):
#ifdef FFX_TARGET_JP
            /* DIRECT and DIRECTHL have separate handlers in the first release. */
            p += code.s.imm * 4;
            continue;
#endif
        case VIF_OPCODE(VIF_DIRECTHL):
            p += code.s.imm * 4;
            continue;
        case VIF_OPCODE(VIF_UNPACK):
            p += yiExecVIFpacketUNPACK(ctx, p, &code);
            continue;
        default:
            YI_BREAK();
            continue;
        }
        break;
    }
    return p - packet;
}

void func_001812C0(void)
{
}

int yiScanGifTags(void *unused, int *packet, u32 wordCount) {
    int *p = packet;
    int i;
    int j;
    SgGifTag *tag;

    while ((u32)(p - packet) < wordCount) {
        tag = (SgGifTag *)p;
        p++;
        for (i = 0; i < (int)tag->NLOOP; i++) {
            for (j = 0; j < (int)tag->NREG; j++) {
            }
        }
    }
    NO_RESULT;
}

extern u32 g_YiVifInitPacket[4];

/* run the packets of the first object through the VIF interpreter */
void yiVifExecPacketChain(YiRenderWork *work) {
    YiVifCtx ctx;
    YiPacketNode *head;
    YiPacketNode *node;

    yiVifCtx_Clear(&ctx);
    yiExecVIFpacket(&ctx, g_YiVifInitPacket, 4);
    head = work->ent[0].head;
    if (head != 0) {
        node = head;
        do {
            u32 *pkt = (u32 *)node->packet + 4; /* behind the DMA tag */
            u32 rem = node->qwc * 4;

            while (rem != 0) {
                u32 n = yiExecVIFpacket(&ctx, pkt, rem);

                rem -= n;
                pkt += n;
            }
            node = node->next;
        } while (node != 0);
    }
    yiVifCtx_Dump(&ctx);
}

/* The temporary on the stack ends before OmdH.prim[0]. */
typedef struct {
    u32 flag;
    u32 pa, va, na;
    u16 pc, vc, nc;
    u8 alpha, alphaFix;
    u32 reserved;
    u32 vna;
} YiOmdPrefix;

enum {
    YI_OMD_HEADER_SIZE = offsetof(OmdH, prim),
    YI_VU_COLOR_BASE = 10,
    YI_VU_MAX_TRIANGLES = 21,
    YI_VU_BATCH_BYTES = sizeof(OmdExtendedGroup) + YI_VU_MAX_TRIANGLES * (sizeof(OmdTriangle20) + 3 * sizeof(Vec4))
};

/* The converter emits individual TEX0 words. A doubleword field or a
 * nested OmdPrimH changes the store order in the empty and final groups. */
typedef struct {
    u8 flag;
    s8 ptype;
    u16 pc;
    u32 texture;
    u32 tex0Lo, tex0Hi;
    u32 secondTex0Lo, secondTex0Hi;
    u64 clamp;
} YiOmdGroupWords;

typedef char YiOmdLayoutCheck[
    sizeof(YiOmdPrefix) == YI_OMD_HEADER_SIZE &&
    sizeof(YiOmdGroupWords) == sizeof(OmdExtendedGroup) &&
    offsetof(YiOmdGroupWords, tex0Lo) == offsetof(OmdExtendedGroup, header.tex0) &&
    offsetof(YiOmdGroupWords, secondTex0Lo) == offsetof(OmdExtendedGroup, tex0) &&
    offsetof(YiOmdGroupWords, clamp) == offsetof(OmdExtendedGroup, clamp) ? 1 : -1];

void yiOmd_InitEmpty(OmdH *o) {
    u8 *p;
    YiOmdGroupWords *group;

    p = (u8 *)o + YI_OMD_HEADER_SIZE;
    o->flag = 0;
    o->vna = 0;
    o->pa = p - (u8 *)o;
    o->va = 0x100;
    o->na = 0x100;
    o->nc = 0;
    o->vc = 0;
    o->blend.bytes.alpha = 0;
    o->blend.bytes.alphafix = 0;
    o->pc = 0;

    group = (YiOmdGroupWords *)p;
    p += sizeof(*group);
    group->ptype = OMD_PRIM_END;
    group->pc = 0;
    group->tex0Lo = 0;
    group->tex0Hi = 0;
    group->secondTex0Lo = 0;
    group->secondTex0Hi = 0;
    o->pc++;

    group = (YiOmdGroupWords *)p;
    p += sizeof(*group) + sizeof(OmdTriangle20);
    group->ptype = OMD_EXTENDED_GT3;
    group->pc = 0;
    group->tex0Lo = 0;
    group->tex0Hi = 0;
    group->secondTex0Lo = 0;
    group->secondTex0Hi = 0;
    o->pc++;
    group->pc++;

    group = (YiOmdGroupWords *)p;
    p += sizeof(*group);
    group->tex0Lo = 0;
    o->pc++;
    group->ptype = OMD_PRIM_END;
    group->pc = 0;
    group->tex0Hi = 0;
    group->secondTex0Lo = 0;
    group->secondTex0Hi = 0;
}

/* The colours of the three corners of a triangle, from one VU word per channel. */
static inline void yi_vu_colors(u32 *colors, YiVuQ *v)
{
    u8 (*rgba)[4] = (u8 (*)[4])colors;
    rgba[0][0] = v[0].w[0]; rgba[0][1] = v[0].w[1]; rgba[0][2] = v[0].w[2]; rgba[0][3] = v[0].w[3];
    rgba[1][0] = v[1].w[0]; rgba[1][1] = v[1].w[1]; rgba[1][2] = v[1].w[2]; rgba[1][3] = v[1].w[3];
    rgba[2][0] = v[2].w[0]; rgba[2][1] = v[2].w[1]; rgba[2][2] = v[2].w[2]; rgba[2][3] = v[2].w[3];
}

/* Each batch supplies colors, UVs and positions in separate VU ranges.
 * Stage positions at the high end of the buffer until all groups are written. */
u32 yiPacketConvToOMD(YiRenderWork *work, void *buf, u32 idx)
{
    YiVifCtx *ctx;
    u32 *vptr;
    int has_tex;
    u8 *vbuf;
    YiPacketNode *node;
    u32 total_qwc;
    OmdH *dst;
    u8 *p;
    YiOmdGroupWords *sub;
    u8 *vout;
    u32 i;
    int j;
    u32 rem;

    if (idx >= work->dobjCount) return 0;
    if (work->ent[idx].head == 0) return 0;

    ctx = yiMalloc(sizeof(*ctx));
    yiVifCtx_Clear(ctx);

    total_qwc = 0;
    for (node = work->ent[idx].head; node != 0; node = node->next) {
        total_qwc += node->qwc;
    }

    dst = buf;
    vout = (u8 *)dst + (total_qwc << 4);
    vbuf = vout;
    dst->flag = MODEL_REQ_FLOAT_VERTICES;
    dst->pa = YI_OMD_HEADER_SIZE;
    p = (u8 *)dst + YI_OMD_HEADER_SIZE;
    dst->na = 0;
    dst->va = 0;
    dst->nc = 0;
    dst->vc = 0;
    dst->pc = 0;
    dst->vna = 0;
    for (node = work->ent[idx].head; node != 0; node = node->next) {
        u32 n;
        vptr = (u32 *)node->packet + 4;
        rem = node->qwc * 4;
        sub = (YiOmdGroupWords *)p;
        /* This path in the game passes the address of the pointer, unlike
         * the two bounds paths which pass their static context directly. */
        n = yiExecVIFpacket((YiVifCtx *)&ctx, g_YiVifInitPacket, 4);
        p += sizeof(*sub);
        vptr += n;
        dst->pc++;
        rem -= n;
        sub->ptype = OMD_EXTENDED_G3;
        has_tex = 0;
        sub->flag = 0;
        sub->pc = 0;
        sub->tex0Lo = 0;
        sub->tex0Hi = 0;
        sub->secondTex0Lo = 0;
        sub->secondTex0Hi = 0;

        while (rem != 0) {
            YiVuQ *vu;
            u32 col_idx, uv_idx, pos_idx;
            n = yiExecVIFpacket((YiVifCtx *)&ctx, vptr, rem);
            rem -= n;
            vptr += n;
            vu = &ctx->vu[ctx->top];
            if (vu[2].w[0] != 0) {
                dst->pc++;
                sub = (YiOmdGroupWords *)p;
                p += sizeof(*sub);
                sub->ptype = OMD_EXTENDED_GT3;
                sub->flag = 0;
                sub->pc = 0;
                sub->tex0Lo = vu[3].w[0];
                sub->tex0Hi = vu[3].w[1];
                if (vu[4].w[2] == 0) {
                    sub->secondTex0Lo = vu[3].w[0];
                    sub->secondTex0Hi = vu[3].w[1];
                } else {
                    sub->secondTex0Lo = vu[4].w[0];
                    sub->secondTex0Hi = vu[4].w[1];
                }
                has_tex = 1;
                sub->clamp = vu[5].w[0] | ((u64)vu[5].w[1] << 32);
            }
            col_idx = YI_VU_COLOR_BASE;
            uv_idx = vu[0].w[0] * 3 + YI_VU_COLOR_BASE;
            pos_idx = vu[0].w[0] * 6 + YI_VU_COLOR_BASE;
            if (vu[0].w[0] > YI_VU_MAX_TRIANGLES) YI_BREAK();
            if (has_tex != 0) {
                for (i = 0; i < vu[0].w[0]; i++) {
                    OmdTriangle20 *tri = (OmdTriangle20 *)p;
                    u8 (*rgba)[4] = (u8 (*)[4])tri->face.col;
                    p += sizeof(*tri);
                    dst->pc++;
                    sub->pc++;
                    tri->face.pad = 0;
                    /* This converter advances the VU cursor once per vertex.
                     * Sharing the bounds helper instead drops 26 instructions. */
                    rgba[0][0] = vu[col_idx].w[0]; rgba[0][1] = vu[col_idx].w[1];
                    rgba[0][2] = vu[col_idx].w[2]; rgba[0][3] = vu[col_idx].w[3];
                    col_idx++;
                    rgba[1][0] = vu[col_idx].w[0]; rgba[1][1] = vu[col_idx].w[1];
                    rgba[1][2] = vu[col_idx].w[2]; rgba[1][3] = vu[col_idx].w[3];
                    col_idx++;
                    rgba[2][0] = vu[col_idx].w[0]; rgba[2][1] = vu[col_idx].w[1];
                    rgba[2][2] = vu[col_idx].w[2]; rgba[2][3] = vu[col_idx].w[3];
                    col_idx++;
                    tri->st[0][0] = vu[uv_idx].w[0]; tri->st[0][1] = vu[uv_idx].w[1]; uv_idx++;
                    tri->st[1][0] = vu[uv_idx].w[0]; tri->st[1][1] = vu[uv_idx].w[1]; uv_idx++;
                    tri->st[2][0] = vu[uv_idx].w[0]; tri->st[2][1] = vu[uv_idx].w[1]; uv_idx++;
                    tri->face.v[0] = dst->vc++;
                    tri->face.v[1] = dst->vc++;
                    tri->face.v[2] = dst->vc++;
                    for (j = 0; j < 3; j++) {
                        ((u32 *)vout)[0] = vu[pos_idx].w[0];
                        ((u32 *)vout)[1] = vu[pos_idx].w[1];
                        ((u32 *)vout)[2] = vu[pos_idx].w[2];
                        pos_idx++;
                        vout += sizeof(Vec4);
                    }
                }
            } else {
                for (i = 0; i < vu[0].w[0]; i++) {
                    OmdG3 *tri = (OmdG3 *)p;
                    u8 (*rgba)[4] = (u8 (*)[4])tri->col;
                    p += sizeof(*tri);
                    dst->pc++;
                    sub->pc++;
                    tri->pad = 0;
                    rgba[0][0] = vu[col_idx].w[0]; rgba[0][1] = vu[col_idx].w[1];
                    rgba[0][2] = vu[col_idx].w[2]; rgba[0][3] = vu[col_idx].w[3];
                    col_idx++;
                    rgba[1][0] = vu[col_idx].w[0]; rgba[1][1] = vu[col_idx].w[1];
                    rgba[1][2] = vu[col_idx].w[2]; rgba[1][3] = vu[col_idx].w[3];
                    col_idx++;
                    rgba[2][0] = vu[col_idx].w[0]; rgba[2][1] = vu[col_idx].w[1];
                    rgba[2][2] = vu[col_idx].w[2]; rgba[2][3] = vu[col_idx].w[3];
                    col_idx++;
                    tri->v[0] = dst->vc++;
                    tri->v[1] = dst->vc++;
                    tri->v[2] = dst->vc++;
                    for (j = 0; j < 3; j++) {
                        ((u32 *)vout)[0] = vu[pos_idx].w[0];
                        ((u32 *)vout)[1] = vu[pos_idx].w[1];
                        ((u32 *)vout)[2] = vu[pos_idx].w[2];
                        pos_idx++;
                        vout += sizeof(Vec4);
                    }
                }
            }
        }
    }
    sub = (YiOmdGroupWords *)p;
    p += sizeof(*sub);
    sub->ptype = OMD_PRIM_END;
    sub->pc = 0;
    sub->tex0Lo = 0;
    sub->tex0Hi = 0;
    sub->secondTex0Lo = 0;
    sub->secondTex0Hi = 0;
    dst->pc++;
    dst->va = (((s32)(p - (u8 *)dst)) >> 2) << 2;
    vout = p;
    for (i = 0; (int)i < dst->vc; i++) {
        ((u32 *)vout)[0] = ((u32 *)vbuf)[0];
        ((u32 *)vout)[1] = ((u32 *)vbuf)[1];
        ((u32 *)vout)[2] = ((u32 *)vbuf)[2];
        ((u32 *)vout)[3] = 0x3F800000;
        vbuf += sizeof(Vec4);
        vout += sizeof(Vec4);
    }
    rem = (u32)(vout - (u8 *)dst);
    yiFree(ctx);
    return rem;
}

void yiVu0_TransformTriangles(float *p, int n)
{
    if (n > 0) do {
        yi_transform_triangle(p);
        p += 12;
        n--;
    } while (n != 0);
}

void yiVu0_TransformVertices(float *m, float *v, int cnt)
{
    int n;

    yi_load_point_matrix(m);
    n = cnt * 3;
    if (n > 0) do {
        yi_transform_point(v);
        v += 4;
        n--;
    } while (n != 0);
}

#ifndef FFX_PARTIAL_EE
/* Both splitting passes clear and reuse this software VIF, including
 * its 1024 quadwords of VU memory. */
YiVifCtx yiSplit_ctx __asm__("g_YiSplitCtx") PAL_DATA("yi_split_ctx") = { 0 };
#else
extern YiVifCtx yiSplit_ctx __asm__("g_YiSplitCtx");
/* DEBT(FAKE): the original translation unit defined this object itself, so the assembler knew it was not small
 * data when yiOmd_SplitByBounds was assembled.  Here it is an undefined external, and for those the assembler emits `la`
 * as a relaxable frag; a backward branch to a label right in front of such a frag is then mistaken for an R5900
 * short loop and padded with four nops.  Announcing the symbol with its size (what gcc itself prints at the end of
 * the file) before the function avoids that; it emits no code or data. */
ASM_EXTERN_SIZE(g_YiSplitCtx, 0x4090);
#endif

static inline int yiSplit_in_tri(float *a, float *b, float *c, float *p)
{
    float bx = b[0] - a[0];
    float cz = c[2] - a[2];
    float bz = b[2] - a[2];
    float cx = c[0] - a[0];
    float det = bx * cz - bz * cx;
    float px = p[0] - a[0];
    float pz = p[2] - a[2];
    float u = cz * px - cx * pz;
    float v = -bz * px + bx * pz;

    if (u > 0.0f && v > 0.0f && u + v < det) {
        return 1;
    }
    if (u < 0.0f && v < 0.0f && det < u + v) {
        return 1;
    }
    return 0;
}

static inline void yiSplit_rect(float (*r)[4], float *min, float *max)
{
    r[0][0] = min[0]; r[0][2] = min[2];
    r[1][0] = max[0]; r[1][2] = min[2];
    r[2][0] = max[0]; r[2][2] = max[2];
    r[3][0] = min[0]; r[3][2] = max[2];
    r[4][0] = min[0]; r[4][2] = min[2];
}

/* the triangle under test: the last three of the eight points */
static inline Vec4 *yiSplit_tri(float (*pts)[4])
{
    return (Vec4 *)&pts[5];
}

static inline int yiSplit_clip(float *min, float *max, float *mtx, YiVuQ *v)
{
    float pts[8][4];
    int i;

    yiSplit_rect(pts, min, max);
    if (mtx != 0) {
        for (i = 0; i < 3; i++) {
            v[i].w[3] = 0x3F800000;
            sceVu0ApplyMatrix(&yiSplit_tri(pts)[i], mtx, &v[i]);
        }
    } else {
        for (i = 0; i < 3; i++) {
            YiVuQ *q = &v[i];

            yiSplit_tri(pts)[i].x = q->w[0];
            yiSplit_tri(pts)[i].y = q->w[1];
            yiSplit_tri(pts)[i].z = q->w[2];
            yiSplit_tri(pts)[i].w = q->w[3];
        }
    }
    for (i = 0; i < 3; i++) {
        if (yiSplit_in_tri(pts[0], pts[1], pts[2], pts[5 + i])) {
            return 1;
        }
        if (yiSplit_in_tri(pts[2], pts[3], pts[4], pts[5 + i])) {
            return 1;
        }
    }
    for (i = 0; i < 4; i++) {
        if (yiSplit_in_tri(pts[5], pts[6], pts[7], pts[i])) {
            return 1;
        }
    }
    return 0;
}

#ifdef FFX_TARGET_JP
/* One sub-header (two quadwords) plus up to 21 textured triangles,
 * each with two record quadwords and three vertex quadwords.
 * DEBT(ORDER): accumulating a quadword at a time preserves the EE
 * compiler's stack slots for the loop index and clipping points. */
#define YI_SPLIT_RESERVE(words) { \
    (words) += 0x10;                 \
    (words) += 0x10;                 \
    (words) += 0x15 * 0x10;          \
    (words) += 0x15 * 0x10;          \
    (words) += 0x15 * 0x10;          \
    (words) += 0x15 * 0x10;          \
    (words) += 0x15 * 0x10;          \
    (words) >>= 2;                   \
}
#endif

/* Each output has its own primitive stream, vertex buffer and size in words. */
int yiOmd_SplitByBounds(YiRenderWork *work, YiPacketNode *node, OmdH *dst1, OmdH *dst2,
                        u32 *size1, u32 *size2, float *mtx, float *min, float *max, int debug)
{
    YiOmdPrefix hdr;
    YiOmdGroupWords sub;
    OmdG3 ct;
    OmdTriangle20 tt;
    YiOmdGroupWords unused; /* DEBT(PADDING): only the split path reserves another 0x20 bytes after tt. */
    YiOmdGroupWords *subp2;
    YiOmdGroupWords *subp1;
    u8 *vbase2;
    u8 *vout2;
    u8 *p2;
    int started2;
    u8 *vbase1;
    u8 *vout1;
    u8 *p1;
    int started1;
    u32 *vptr;
    int rem;
    u32 col_idx;
    u32 uv_idx;
    int has_tex;
    YiVuQ *vu;
    u32 pos_idx;
    u32 k;
    u32 i;
    int j;
    int n;
    int total;
    uptr estimate;
    u8 *q;
    YiVifCtx *ctx;

    if (mtx != 0) {
        VU0_LOAD_MATRIX_ROWS(mtx);
    }
    p1 = (u8 *)dst1;
    p2 = (u8 *)dst2;
    total = 0;
    for (estimate = (uptr)node; estimate != 0; estimate = (uptr)((YiPacketNode *)estimate)->link) {
        total += ((YiPacketNode *)estimate)->qwc;
    }
    vbase2 = yiMallocQuiet(total << 4);
    vout2 = vbase2;
    if (vbase2 == 0) {
        hdr.flag = MODEL_REQ_FLOAT_VERTICES;
        hdr.na = 0;
        hdr.va = 0;
        hdr.pa = 0;
        hdr.nc = 0;
        hdr.vc = 0;
        hdr.pc = 0;
        hdr.vna = 0;
        if (*size1 < sizeof(hdr)) {
            YI_BREAK();
        }
        memcpy(p1, &hdr, sizeof(hdr));
        if (*size2 < sizeof(hdr)) {
            YI_BREAK();
        }
        memcpy(p2, &hdr, sizeof(hdr));
        return 0;
    }
    vbase1 = yiMallocQuiet(total << 4);
    vout1 = vbase1;
    if (vbase1 == 0) {
        hdr.flag = MODEL_REQ_FLOAT_VERTICES;
        hdr.na = 0;
        hdr.va = 0;
        hdr.pa = 0;
        hdr.nc = 0;
        hdr.vc = 0;
        hdr.pc = 0;
        hdr.vna = 0;
        if (*size1 < sizeof(hdr)) {
            YI_BREAK();
        }
        memcpy(p1, &hdr, sizeof(hdr));
        if (*size2 < sizeof(hdr)) {
            YI_BREAK();
        }
        memcpy(p2, &hdr, sizeof(hdr));
        return 0;
    }
    yiVifCtx_Clear(&yiSplit_ctx);
    ctx = &yiSplit_ctx;
    hdr.flag = MODEL_REQ_FLOAT_VERTICES;
    hdr.pa = sizeof(hdr);
    hdr.na = 0;
    hdr.va = 0;
    hdr.nc = 0;
    hdr.vc = 0;
    hdr.pc = 0;
    hdr.vna = 0;
    if (*size1 < sizeof(hdr)) {
        YI_BREAK();
    }
    memcpy(dst1, &hdr, sizeof(hdr));
    p1 = (u8 *)dst1 + sizeof(hdr);
    if (*size2 < sizeof(hdr)) {
        YI_BREAK();
    }
    memcpy(dst2, &hdr, sizeof(hdr));
    p2 = (u8 *)dst2 + sizeof(hdr);
    if (*size1 < (u32)((u32 *)p1 - (u32 *)dst1)) {
        YI_BREAK();
    }
    if (*size1 < (u32)((u32 *)p2 - (u32 *)dst2)) {
        YI_BREAK();
    }
    for (; node != 0; node = node->link) {
        vptr = node->packet;
        rem = node->qwc * 4;
        n = yiExecVIFpacket(ctx, g_YiVifInitPacket, 4);
        subp1 = (YiOmdGroupWords *)p1;
        rem -= n;
        vptr += n;
        sub.ptype = OMD_EXTENDED_G3;
        sub.flag = 0;
        sub.pc = 0;
        sub.tex0Lo = 0;
        sub.tex0Hi = 0;
        sub.secondTex0Lo = 0;
        sub.secondTex0Hi = 0;
        if (*size1 < (u32)((p1 - (u8 *)dst1) + sizeof(sub))) {
            YI_BREAK();
        }
        dst1->pc++;
        memcpy(p1, &sub, sizeof(sub));
        p1 += sizeof(sub);
        subp2 = (YiOmdGroupWords *)p2;
        if (*size2 < (u32)((p2 - (u8 *)dst2) + sizeof(sub))) {
            YI_BREAK();
        }
        dst2->pc++;
        memcpy(p2, &sub, sizeof(sub));
        p2 += sizeof(sub);
        if (*size1 < (u32)((u32 *)p1 - (u32 *)dst1)) {
            YI_BREAK();
        }
        if (*size1 < (u32)((u32 *)p2 - (u32 *)dst2)) {
            YI_BREAK();
        }
        started1 = 0;
        started2 = 0;
        has_tex = 0;
        while (rem > 0) {
            if (debug == 0) {
#ifdef FFX_TARGET_JP
                u32 est = ((p1 - (u8 *)dst1) >> 2) * 4;
                est += dst1->vc * 16;
                YI_SPLIT_RESERVE(est);
                if (*size1 <= est) {
                    break;
                }
                est = ((p2 - (u8 *)dst2) >> 2) * 4;
                est += dst2->vc * 16;
                YI_SPLIT_RESERVE(est);
                if (*size2 <= est) {
                    break;
                }
#else
                estimate = (u32)(((p1 - (u8 *)dst1) >> 2) * 4 + dst1->vc * 16 + YI_VU_BATCH_BYTES) >> 2;
                if (*size1 <= estimate) {
                    break;
                }
                estimate = (u32)(((p2 - (u8 *)dst2) >> 2) * 4 + dst2->vc * 16 + YI_VU_BATCH_BYTES) >> 2;
                if (*size2 <= estimate) {
                    break;
                }
#endif
            }
            n = yiExecVIFpacket(ctx, vptr, rem);
            rem -= n;
            vptr += n;
            vu = &ctx->vu[ctx->top];
            if (vu[2].w[0] != 0) {
                sub.ptype = OMD_EXTENDED_GT3;
                sub.flag = 0;
                sub.pc = 0;
                sub.tex0Lo = vu[3].w[0];
                sub.tex0Hi = vu[3].w[1];
                if (vu[4].w[2] == 0) {
                    sub.secondTex0Lo = vu[3].w[0];
                    sub.secondTex0Hi = vu[3].w[1];
                } else {
                    sub.secondTex0Lo = vu[4].w[0];
                    sub.secondTex0Hi = vu[4].w[1];
                }
                has_tex = 1;
                started1 = 0;
                started2 = 0;
                sub.clamp = vu[5].w[0] | ((u64)vu[5].w[1] << 32);
            }
            col_idx = YI_VU_COLOR_BASE;
            uv_idx = vu[0].w[0] * 3 + YI_VU_COLOR_BASE;
            pos_idx = vu[0].w[0] * 6 + YI_VU_COLOR_BASE;
            if (vu[0].w[0] > YI_VU_MAX_TRIANGLES || vu[0].w[0] == 0) {
                YI_BREAK();
            }
            if (has_tex != 0) {
                for (i = 0; i < vu[0].w[0]; i++) {
                    tt.face.pad = 0;
                    for (k = col_idx; k < col_idx + 3; k++) {
                        vu[k].w[3] = 0x7F;
                    }
                    yi_vu_colors(tt.face.col, &vu[col_idx]);
                    col_idx += 3;
                    tt.st[0][0] = vu[uv_idx].w[0]; tt.st[0][1] = vu[uv_idx].w[1];
                    tt.st[1][0] = vu[uv_idx + 1].w[0]; tt.st[1][1] = vu[uv_idx + 1].w[1];
                    tt.st[2][0] = vu[uv_idx + 2].w[0]; tt.st[2][1] = vu[uv_idx + 2].w[1];
                    uv_idx += 3;
                    if (yiSplit_clip(min, max, mtx, &vu[pos_idx])) {
                        tt.face.v[0] = dst1->vc++;
                        tt.face.v[1] = dst1->vc++;
                        tt.face.v[2] = dst1->vc++;
                        for (j = 0; j < 3; j++) {
                            ((u32 *)vout1)[0] = vu[pos_idx].w[0];
                            ((u32 *)vout1)[1] = vu[pos_idx].w[1];
                            ((u32 *)vout1)[2] = vu[pos_idx].w[2];
                            pos_idx++;
                            vout1 += 0x10;
                        }
                        if (started1 == 0) {
                            subp1 = (YiOmdGroupWords *)p1;
                            if (*size1 < (u32)((p1 - (u8 *)dst1) + sizeof(sub))) {
                                YI_BREAK();
                            }
                            started1 = 1;
                            dst1->pc++;
                            memcpy(p1, &sub, sizeof(sub));
                            p1 += sizeof(sub);
                        }
                        if (*size1 < (u32)((p1 - (u8 *)dst1) + sizeof(tt))) {
                            YI_BREAK();
                        }
                        dst1->pc++;
                        subp1->pc++;
                        memcpy(p1, &tt, sizeof(tt));
                        p1 += sizeof(tt);
                        if (*size1 < (u32)((u32 *)p1 - (u32 *)dst1)) {
                            YI_BREAK();
                        }
                    } else {
                        /* DEBT(ORDER): the pointer behind the next record is kept in its own variable so that it is
                         * advanced right after p2 (addiu before the p2 - dst2 subtraction); plain `p2 += 0x20`
                         * twice gives the same values with the two instructions swapped. */
                        u8 *e2 = p2 + sizeof(tt);

                        tt.face.v[0] = dst2->vc++;
                        tt.face.v[1] = dst2->vc++;
                        tt.face.v[2] = dst2->vc++;
                        for (j = 0; j < 3; j++) {
                            ((u32 *)vout2)[0] = vu[pos_idx].w[0];
                            ((u32 *)vout2)[1] = vu[pos_idx].w[1];
                            ((u32 *)vout2)[2] = vu[pos_idx].w[2];
                            pos_idx++;
                            vout2 += 0x10;
                        }
                        if (started2 == 0) {
                            subp2 = (YiOmdGroupWords *)p2;
                            if (*size2 < (u32)((p2 - (u8 *)dst2) + sizeof(sub))) {
                                YI_BREAK();
                            }
                            started2 = 1;
                            dst2->pc++;
                            memcpy(p2, &sub, sizeof(sub));
                            p2 = e2;
                            e2 += sizeof(sub);
                        }
                        if (*size2 < (u32)((p2 - (u8 *)dst2) + sizeof(tt))) {
                            YI_BREAK();
                        }
                        dst2->pc++;
                        subp2->pc++;
                        memcpy(p2, &tt, sizeof(tt));
                        p2 = e2;
                        if (*size1 < (u32)((u32 *)p2 - (u32 *)dst2)) {
                            YI_BREAK();
                        }
                    }
                }
            } else {
                for (i = 0; i < vu[0].w[0]; i++) {
                    ct.pad = 0;
                    for (k = col_idx; k < col_idx + 3; k++) {
                        vu[k].w[3] = 0x80;
                    }
                    yi_vu_colors(ct.col, &vu[col_idx]);
                    col_idx += 3;
                    if (yiSplit_clip(min, max, mtx, &vu[pos_idx])) {
                        ct.v[0] = dst1->vc++;
                        ct.v[1] = dst1->vc++;
                        ct.v[2] = dst1->vc++;
                        for (j = 0; j < 3; j++) {
                            ((u32 *)vout1)[0] = vu[pos_idx].w[0];
                            ((u32 *)vout1)[1] = vu[pos_idx].w[1];
                            ((u32 *)vout1)[2] = vu[pos_idx].w[2];
                            pos_idx++;
                            vout1 += 0x10;
                        }
                        if (*size1 < (u32)((p1 - (u8 *)dst1) + sizeof(ct))) {
                            YI_BREAK();
                        }
                        dst1->pc++;
                        subp1->pc++;
                        memcpy(p1, &ct, sizeof(ct));
                        p1 += sizeof(ct);
                        if (*size1 < (u32)((u32 *)p1 - (u32 *)dst1)) {
                            YI_BREAK();
                        }
                    } else {
                        ct.v[0] = dst2->vc++;
                        ct.v[1] = dst2->vc++;
                        ct.v[2] = dst2->vc++;
                        for (j = 0; j < 3; j++) {
                            ((u32 *)vout2)[0] = vu[pos_idx].w[0];
                            ((u32 *)vout2)[1] = vu[pos_idx].w[1];
                            ((u32 *)vout2)[2] = vu[pos_idx].w[2];
                            pos_idx++;
                            vout2 += 0x10;
                        }
                        if (*size2 < (u32)((p2 - (u8 *)dst2) + sizeof(ct))) {
                            YI_BREAK();
                        }
                        dst2->pc++;
                        subp2->pc++;
                        memcpy(p2, &ct, sizeof(ct));
                        p2 += sizeof(ct);
                        if (*size1 < (u32)((u32 *)p2 - (u32 *)dst2)) {
                            YI_BREAK();
                        }
                    }
                }
            }
        }
    }
    sub.ptype = OMD_PRIM_END;
    sub.pc = 0;
    sub.tex0Lo = 0;
    sub.tex0Hi = 0;
    sub.secondTex0Lo = 0;
    sub.secondTex0Hi = 0;
    if (*size1 < (u32)((p1 - (u8 *)dst1) + sizeof(sub))) {
        YI_BREAK();
    }
    dst1->pc++;
    memcpy(p1, &sub, sizeof(sub));
    p1 += sizeof(sub);
    if (*size2 < (u32)((p2 - (u8 *)dst2) + sizeof(sub))) {
        YI_BREAK();
    }
    dst2->pc++;
    memcpy(p2, &sub, sizeof(sub));
    p2 += sizeof(sub);
    if (*size1 < (u32)((u32 *)p1 - (u32 *)dst1)) {
        YI_BREAK();
    }
    if (*size1 < (u32)((u32 *)p2 - (u32 *)dst2)) {
        YI_BREAK();
    }
    if (*size1 < (u32)(((u32 *)p1 - (u32 *)dst1) + dst1->vc * 4)) {
        YI_BREAK();
    }
    dst1->va = ((u32 *)p1 - (u32 *)dst1) << 2;
    q = p1;
    vout1 = vbase1;
    for (i = 0; (int)i < dst1->vc; i++) {
        ((u32 *)q)[0] = ((u32 *)vout1)[0];
        ((u32 *)q)[1] = ((u32 *)vout1)[1];
        ((u32 *)q)[2] = ((u32 *)vout1)[2];
        ((u32 *)q)[3] = 0x3F800000;
        if (mtx != 0) {
            sceVu0ApplyMatrix(q, mtx, q);
        }
        vout1 += 0x10;
        q += 0x10;
    }
    *size1 = ((u32 *)p1 - (u32 *)dst1) + dst1->vc * 4;
    if (*size2 < (u32)(((u32 *)p2 - (u32 *)dst2) + dst2->vc * 4)) {
        YI_BREAK();
    }
    dst2->va = ((u32 *)p2 - (u32 *)dst2) << 2;
    q = p2;
    vout2 = vbase2;
    for (i = 0; (int)i < dst2->vc; i++) {
        ((u32 *)q)[0] = ((u32 *)vout2)[0];
        ((u32 *)q)[1] = ((u32 *)vout2)[1];
        ((u32 *)q)[2] = ((u32 *)vout2)[2];
        ((u32 *)q)[3] = 0x3F800000;
        if (mtx != 0) {
            sceVu0ApplyMatrix(q, mtx, q);
        }
        vout2 += 0x10;
        q += 0x10;
    }
    *size2 = ((u32 *)p2 - (u32 *)dst2) + dst2->vc * 4;
    yiFree((void *)vbase2);
    yiFree((void *)vbase1);
    return 0;
}

#undef YI_SPLIT_RESERVE

int yiOmd_ExtractInBounds(YiRenderWork *work, YiPacketNode *node, OmdH *dst, u32 *size,
                          float *mtx, float *min, float *max, int debug)
{
    YiOmdPrefix hdr;
    YiOmdGroupWords sub;
    OmdG3 ct;
    OmdTriangle20 tt;
#ifndef FFX_TARGET_JP
    u8 *p;
#endif
    YiOmdGroupWords *subp;
    u8 *vbase;
#ifdef FFX_TARGET_JP
    u8 *p;
#endif
    int started;
    u32 *vptr;
    int rem;
    u32 uv_idx;
    int has_tex;
    int cnt;
    u8 *first;
    u8 *q;
    u8 *vout;
    YiVuQ *vu;
    u32 col_idx;
    u32 pos_idx;
    u32 k;
    int i;
    int j;
    int n;
    int est;
    YiPacketNode *t;
    YiVifCtx *ctx;

    p = (u8 *)dst;
#ifdef FFX_TARGET_JP
    for (t = node; t != 0; t = t->link) {
    }
    /* DEBT(ORDER): keep the header skip after the list walk and before
     * the address of the VIF context is loaded. */
    if (t == 0) {
        p = (u8 *)dst;
    }
    __asm__("");
    p += sizeof(hdr);
#else
    t = node;
    if (t != 0) {
        first = p + sizeof(hdr);
        do {
            t = t->link;
        } while (t != 0);
    } else {
        first = p + sizeof(hdr);
    }
#endif
    yiVifCtx_Clear(&yiSplit_ctx);
    ctx = &yiSplit_ctx;
    vout = Sg_PacketGetPtr();
    vbase = vout;
    hdr.flag = MODEL_REQ_FLOAT_VERTICES;
    hdr.pa = sizeof(hdr);
    hdr.na = 0;
    hdr.va = 0;
    hdr.nc = 0;
    hdr.vc = 0;
    hdr.pc = 0;
    hdr.vna = 0;
    if (*size < sizeof(hdr)) {
        YI_BREAK();
    }
    memcpy(dst, &hdr, sizeof(hdr));
#ifndef FFX_TARGET_JP
    p = first;
#endif
    if (*size < (u32)((u32 *)p - (u32 *)dst)) {
        YI_BREAK();
    }
    /* DEBT(FAKE): dead initialisation.  With two assignments the compiler does not know which object `vu` points
     * into until this one has been removed as dead, so the early passes re-read vu[3] after the stores to `sub`
     * (as the original does) instead of reusing the values. */
    vu = 0;
    for (; node != 0; node = node->link) {
        vptr = node->packet;
        rem = node->qwc * 4;
        n = yiExecVIFpacket(ctx, g_YiVifInitPacket, 4);
        subp = (YiOmdGroupWords *)p;
        rem -= n;
        vptr += n;
        sub.ptype = OMD_EXTENDED_G3;
        sub.flag = 0;
        sub.pc = 0;
        sub.tex0Lo = 0;
        sub.tex0Hi = 0;
        sub.secondTex0Lo = 0;
        sub.secondTex0Hi = 0;
        if (*size < (u32)((p - (u8 *)dst) + sizeof(sub))) {
            YI_BREAK();
        }
        dst->pc++;
        memcpy(p, &sub, sizeof(sub));
        p += sizeof(sub);
        if (*size < (u32)((u32 *)p - (u32 *)dst)) {
            YI_BREAK();
        }
        started = 0;
        has_tex = 0;
        while (rem > 0) {
            if (debug == 0) {
                /* Worst case for one more packet: a sub-header, 0x15 triangle records and their 3 * 0x15 vertices.
                 * DEBT(FAKE): the constants are added one by one (they fold back into single additions).  Written
                 * as one expression the second test is close enough to the loop top to be moved to the loop end
                 * together with the first one; the original keeps it at the top. */
#ifdef FFX_TARGET_JP
                est = ((p - (u8 *)dst) >> 2) * 4;
#else
                est = (p - (u8 *)dst) >> 2;
                est *= 4;
#endif
                est += dst->vc * 16;
                est += sizeof(sub);
                est += YI_VU_MAX_TRIANGLES * sizeof(tt);
                est += YI_VU_MAX_TRIANGLES * sizeof(Vec4);
                est += YI_VU_MAX_TRIANGLES * sizeof(Vec4);
                est += YI_VU_MAX_TRIANGLES * sizeof(Vec4);
                est = (u32)est >> 2;
                if (*size <= (u32)est) {
                    break;
                }
                est = (vout - vbase) >> 4;
                est += YI_VU_MAX_TRIANGLES * sizeof(Vec4);
                est += YI_VU_MAX_TRIANGLES * sizeof(Vec4);
                est += YI_VU_MAX_TRIANGLES * sizeof(Vec4);
                if (est > 0xFFFF) {
                    break;
                }
            }
            n = yiExecVIFpacket(ctx, vptr, rem);
            rem -= n;
            vptr += n;
            vu = &ctx->vu[ctx->top];
            cnt = vu[0].w[0];
            if (vu[2].w[0] != 0) {
                /* DEBT(FAKE): empty asm statements in this block only stop delay-slot filling from taking the
                 * instruction next to them (the original fills these two slots from the branch targets). */
                __asm__("");
                sub.ptype = OMD_EXTENDED_GT3;
                sub.tex0Lo = vu[3].w[0];
                sub.tex0Hi = vu[3].w[1];
                sub.flag = 0;
                sub.pc = 0;
                if (vu[4].w[2] == 0) {
                    u32 x = vu[3].w[0];
                    u32 y = vu[3].w[1];

                    __asm__(""); /* DEBT(ORDER): keeps the first store out of the code shared with the else part; 4 without */
                    sub.secondTex0Lo = x;
                    sub.secondTex0Hi = y;
                } else {
                    sub.secondTex0Lo = vu[4].w[0];
                    sub.secondTex0Hi = vu[4].w[1];
                }
                has_tex = 1;
                started = 0;
                /* DEBT(FAKE): the volatile read keeps the load of the low half apart from its 64-bit extension (lw +
                 * dsll32/dsrl32 as in the original; a plain read is folded into lwu). The high half is a signed word:
                 * the original loads it with lw, not lwu. */
                sub.clamp = *(volatile u32 *)&vu[5].w[0] | ((s64)(s32)vu[5].w[1] << 32);
            }
            col_idx = vu[0].w[1];
            uv_idx = col_idx + cnt * 3;
            pos_idx = uv_idx + cnt * 3;
            if (cnt > YI_VU_MAX_TRIANGLES || cnt == 0) {
                YI_BREAK();
            }
            if (has_tex != 0) {
                for (i = 0; i < cnt; i++) {
                    tt.face.pad = 0;
                    for (k = col_idx; k < col_idx + 3; k++) {
                        vu[k].w[3] = 0x7F;
                    }
                    yi_vu_colors(tt.face.col, &vu[col_idx]);
                    col_idx += 3;
                    tt.st[0][0] = vu[uv_idx + 0].w[0]; tt.st[0][1] = vu[uv_idx + 0].w[1];
                    tt.st[1][0] = vu[uv_idx + 1].w[0]; tt.st[1][1] = vu[uv_idx + 1].w[1];
                    tt.st[2][0] = vu[uv_idx + 2].w[0]; tt.st[2][1] = vu[uv_idx + 2].w[1];
                    uv_idx += 3;
                    if (yiSplit_clip(min, max, mtx, &vu[pos_idx])) {
                        tt.face.v[0] = dst->vc++;
                        tt.face.v[1] = dst->vc++;
                        tt.face.v[2] = dst->vc++;
                        for (j = 0, first = p + sizeof(tt); j < 3; j++) {
                            if (((vout - vbase) >> 4) > 0xFFFF) {
                                YI_BREAK();
                            }
                            ((u32 *)vout)[0] = vu[pos_idx].w[0];
                            ((u32 *)vout)[1] = vu[pos_idx].w[1];
                            ((u32 *)vout)[2] = vu[pos_idx].w[2];
                            ((u32 *)vout)[3] = vu[pos_idx].w[3];
                            pos_idx++;
                            vout += 0x10;
                        }
                        if (started == 0) {
                            subp = (YiOmdGroupWords *)p;
                            if (*size < (u32)((p - (u8 *)dst) + sizeof(sub))) {
                                YI_BREAK();
                            }
                            dst->pc++;
                            memcpy(p, &sub, sizeof(sub));
                            p = first;
                            if (*size < (u32)((u32 *)p - (u32 *)dst)) {
                                YI_BREAK();
                            }
                            started = 1;
                            first = p + sizeof(tt);
                        }
                        if (*size < (u32)((p - (u8 *)dst) + sizeof(tt))) {
                            YI_BREAK();
                        }
                        dst->pc++;
                        subp->pc++;
                        memcpy(p, &tt, sizeof(tt));
                        p = first;
                        if (*size < (u32)((u32 *)p - (u32 *)dst)) {
                            YI_BREAK();
                        }
                    } else {
                        pos_idx += 3;
                    }
                }
            } else {
                for (i = 0; i < cnt; i++) {
                    ct.pad = 0;
                    for (k = col_idx; k < col_idx + 3; k++) {
                        vu[k].w[3] = 0x80;
                    }
                    yi_vu_colors(ct.col, &vu[col_idx]);
                    col_idx += 3;
                    if (yiSplit_clip(min, max, mtx, &vu[pos_idx])) {
                        u8 *e;

                        ct.v[0] = dst->vc++;
                        ct.v[1] = dst->vc++;
                        ct.v[2] = dst->vc++;
                        for (j = 0, e = p + sizeof(ct); j < 3; j++) {
                            if (((vout - vbase) >> 4) > 0xFFFF) {
                                YI_BREAK();
                            }
                            ((u32 *)vout)[0] = vu[pos_idx].w[0];
                            ((u32 *)vout)[1] = vu[pos_idx].w[1];
                            ((u32 *)vout)[2] = vu[pos_idx].w[2];
                            ((u32 *)vout)[3] = vu[pos_idx].w[3];
                            pos_idx++;
                            vout += 0x10;
                        }
                        if (*size < (u32)((p - (u8 *)dst) + sizeof(ct))) {
                            YI_BREAK();
                        }
                        dst->pc++;
                        subp->pc++;
                        memcpy(p, &ct, sizeof(ct));
                        p = e;
                        if (*size < (u32)((u32 *)p - (u32 *)dst)) {
                            YI_BREAK();
                        }
                    } else {
                        pos_idx += 3;
                    }
                }
            }
        }
    }
    sub.ptype = OMD_PRIM_END;
    sub.pc = 0;
    sub.tex0Lo = 0;
    sub.tex0Hi = 0;
    sub.secondTex0Lo = 0;
    sub.secondTex0Hi = 0;
    if (*size < (u32)((p - (u8 *)dst) + sizeof(sub))) {
        YI_BREAK();
    }
    dst->pc++;
    memcpy(p, &sub, sizeof(sub));
    p += sizeof(sub);
    if (*size < (u32)((u32 *)p - (u32 *)dst)) {
        YI_BREAK();
    }
    if (*size < (u32)(((u32 *)p - (u32 *)dst) + dst->vc * 4)) {
        YI_BREAK();
    }
    dst->va = ((u32 *)p - (u32 *)dst) << 2;
    q = p;
    vout = vbase;
    for (i = 0; i < dst->vc; i++) {
        ((u32 *)q)[0] = ((u32 *)vout)[0];
        ((u32 *)q)[1] = ((u32 *)vout)[1];
        ((u32 *)q)[2] = ((u32 *)vout)[2];
        __asm__(""); /* DEBT(ORDER): keeps the constant store behind the three copies */
        ((u32 *)q)[3] = 0x3F800000;
        if (mtx != 0) {
            sceVu0ApplyMatrix(q, mtx, q);
        }
        vout += 0x10;
        q += 0x10;
    }
    *size = ((u32 *)p - (u32 *)dst) + dst->vc * 4;
    return 0;
}

void sceVu0ScaleVector(float *dst, float *src, float s);

/* Collect packet nodes whose bounding spheres overlap the XZ rectangle.
 * The link chain is temporary. The original object list uses next. */
int yiOmd_BuildInBounds(YiRenderWork *work, void *insideBuffer, u32 insideBytes, void *outsideBuffer,
                        u32 outsideBytes, void *matrix, float *cornerA, float *cornerB, int debug) {
    OmdH *inside = insideBuffer;
    OmdH *outside = outsideBuffer;
    float min[4];
    float max[4];
    float pad30[4];
    float bmin[4];
    float bmax[4];
    float pt[4];
    u32 insideWords;
    u32 outsideWords;
    YiPacketNode *head;
    YiPacketNode *tail;
    int cnt;
    u32 i;
    int j;

    if (matrix != 0) {
        for (i = 0; (int)i < 4; i++) {
            for (j = 0; j < 4; j++) {
            }
        }
    }

    sceVu0ScaleVector(min, cornerA, 1.0f);
    sceVu0ScaleVector(max, cornerB, 1.0f);

    for (i = 0; (int)i < 4; i++) {
        if (min[i] > max[i]) {
            float tmp = min[i];
            min[i] = max[i];
            max[i] = tmp;
        }
    }

    head = 0;
    cnt = 0;
    for (i = 0; i < work->dobjCount; i++) {
        /* Bias the base by one object at a time. Direct ent[i] indexing
         * splits the EE multiply-add into a multiply and two additions. */
        YiRenderWork *base = (YiRenderWork *)((u8 *)work + i * sizeof(YiDObj));
        YiPacketNode *node;
        if (base->ent[0].kind == 1) {
            continue;
        }
        if (base->ent[0].maskBit == 3) {
            continue;
        }
        for (node = base->ent[0].head; node != 0; node = node->next) {
            if (matrix != 0) {
                pt[0] = node->center[0];
                pt[1] = node->center[1];
                pt[2] = node->center[2];
                pt[3] = 1.0f;
                sceVu0ApplyMatrix(pt, matrix, pt);
                bmin[0] = pt[0] - node->radius[3];
                bmax[0] = pt[0] + node->radius[3];
                bmin[2] = pt[2] - node->radius[3];
                bmax[2] = pt[2] + node->radius[3];
            } else {
                bmin[0] = node->center[0] - node->radius[3];
                bmax[0] = node->center[0] + node->radius[3];
                bmin[2] = node->center[2] - node->radius[3];
                bmax[2] = node->center[2] + node->radius[3];
            }
            if (bmin[0] <= max[0] && bmax[0] >= min[0] && bmin[2] <= max[2] && bmax[2] >= min[2]) {
                if (head == 0) {
                    head = node;
                } else {
                    tail->link = node;
                }
                node->link = 0;
                cnt++;
                tail = node;
            }
        }
    }

    if (head == 0) {
        if (inside != 0) {
            inside->flag = MODEL_REQ_FLOAT_VERTICES;
            inside->na = 0;
            inside->va = 0;
            inside->pa = 0;
            inside->nc = 0;
            inside->vc = 0;
            inside->pc = 0;
            inside->vna = 0;
        }
        if (outside != 0) {
            outside->flag = MODEL_REQ_FLOAT_VERTICES;
            outside->na = 0;
            outside->va = 0;
            outside->pa = 0;
            outside->nc = 0;
            outside->vc = 0;
            outside->pc = 0;
            outside->vna = 0;
        }
        return 0;
    }

    if (outside == 0) {
        insideWords = insideBytes >> 2;
        yiOmd_ExtractInBounds(work, head, insideBuffer, &insideWords, matrix, min, max, debug);
    } else {
        insideWords = insideBytes >> 2;
        outsideWords = outsideBytes >> 2;
        yiOmd_SplitByBounds(work, head, insideBuffer, outsideBuffer, &insideWords, &outsideWords, matrix, min, max, debug);
    }
    return cnt;
}

#ifndef FFX_PARTIAL_EE
/* yiExecVIFpacket starts the map transform stream with MARK, BASE,
 * OFFSET and a final NOP. The same addresses are used by yiRender_draw. */
u32 g_YiVifInitPacket[4] PAL_DATA("yi_vif_init") = {
    VIF_MARK, VIF_BASE | 0x60, VIF_OFFSET | 0x1d0, VIF_NOP
};
#endif
