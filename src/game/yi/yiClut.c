/* tu_136 0x18aa10-0x18b680: low; ~yiClutAlloc (config/tu_map.tsv) */
/* Palettes (CLUTs) of the map textures: up to 72 blocks of 256 colors, each with a fixed place in GS memory for each
 * layout mode. The map loader gives the palettes of a map file to this file, which builds the GIF packet that
 * yiRender_draw sends in every pass. Two copy functions replace one 256 or 16 color palette inside that packet; the
 * texture animation uses them. The functions that read back or upload all palettes directly are not called. */
#include "common.h"
#include "ffx/gs_psm.h"
#include "ffx/gs_image.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/yi_snd_req.h"

extern s32 g_YiClutAllocBase;
extern s32 g_YiClutAllocNext;
extern u32 g_YiClutAllocSplit;
extern u32 g_YiClutAllocSub;

void yiClutAlloc_init(int mode)
{
    switch (mode) {
    case 2:
        g_YiClutAllocBase = g_YiClutAllocNext = 0xB4000;
        g_YiClutAllocSplit = 0x20;
        break;
    case 3:
        g_YiClutAllocBase = g_YiClutAllocNext = 0x18000;
        g_YiClutAllocSplit = 0x20;
        break;
    case 4:
        g_YiClutAllocBase = g_YiClutAllocNext = 0x82000;
        g_YiClutAllocSplit = 0x10;
        break;
    }
    g_YiClutAllocCount = 0;
    g_YiClutAllocSub = 0;
}

int yiClutAlloc_get256idx(void) {
    return g_YiClutAllocCount;
}

extern u32 g_YiClutOffsetsMode2[4];
extern u32 g_YiClutOffsetsMode34[4];

/* next CLUT address in VRAM words / 64; q3.h declares the slot counter g_YiClutAllocCount as int, it is compared unsigned */
s32 yiClutAlloc_get256(s32 mode) {
    const u32 *ofs;
    s32 addr;

    if ((u32)g_YiClutAllocCount >= YI_PALETTE_COUNT) {
#ifndef FFX_TARGET_JP
        BREAK();
#endif
        return -1;
    }
    if (mode == 2) {
        ofs = g_YiClutOffsetsMode2;
    } else if (mode >= 2) {
        if (mode < 5) {
            ofs = g_YiClutOffsetsMode34;
        }
    }
    if ((u32)g_YiClutAllocCount == g_YiClutAllocSplit) {
        g_YiClutAllocNext = 0xB8000;
    }
    if ((u32)g_YiClutAllocCount < g_YiClutAllocSplit) {
        addr = g_YiClutAllocNext + ofs[g_YiClutAllocSub++];
        if (g_YiClutAllocSub >= 4U) {
            g_YiClutAllocSub = 0;
            g_YiClutAllocNext += 0x800;
        }
    } else {
        addr = g_YiClutAllocNext;
        g_YiClutAllocNext += 0x100;
    }
    g_YiClutAllocCount += 1;
    return addr / 64;
}

void yiClutAlloc_ReadbackAll(u8 *dst, int count, int mode)
{
    GsStoreImage tag;
    int addr;
    u32 *tbl;
    int sub;
    int i;

    switch (mode) {
    case 2:
        addr = 0xB4000;
        tbl = g_YiClutOffsetsMode2;
        g_YiClutAllocSplit = 0x20;
        break;
    case 3:
        addr = 0x18000;
        tbl = g_YiClutOffsetsMode34;
        g_YiClutAllocSplit = 0x20;
        break;
    case 4:
        addr = 0x82000;
        g_YiClutAllocSplit = 0x10;
        tbl = g_YiClutOffsetsMode34;
        break;
    }
    sub = 0;
    for (i = 0; i < count; i++, dst += 0x400) {
        if ((u32)i == g_YiClutAllocSplit) {
            addr = 0xB8000;
        }
        if ((u32)i < g_YiClutAllocSplit) {
            sceGsSetDefStoreImage(&tag, (s16)(addr / 64 + (tbl[sub++] >> 6)), 1, SCE_GS_PSMCT32, 0, 0, 0x10, 0x10);
            FlushCache(0);
            sceGsSyncPath(0, 0);
            sceGsExecStoreImage(&tag, dst);
            if (sub >= 4) {
                sub = 0;
                addr += 0x800;
            }
        } else {
            sceGsSetDefStoreImage(&tag, (s16)(addr / 64), 1, SCE_GS_PSMCT32, 0, 0, 0x10, 0x10);
            addr += 0x100;
            FlushCache(0);
            sceGsSyncPath(0, 0);
            sceGsExecStoreImage(&tag, dst);
        }
    }
}

/* int, but it returns nothing: with void the branch at the end of the loop is bne, in the original it is bnel. */
int yiClutAlloc_ReadbackAllToPacket(YiRenderWork *o, int count, int mode)
{
    GsStoreImage tag;
    int addr;
    u32 *tbl;
    int sub;
    int i;

    switch (mode) {
    case 2:
        addr = 0xB4000;
        tbl = g_YiClutOffsetsMode2;
        g_YiClutAllocSplit = 0x20;
        break;
    case 3:
        addr = 0x18000;
        tbl = g_YiClutOffsetsMode34;
        g_YiClutAllocSplit = 0x20;
        break;
    case 4:
        addr = 0x82000;
        g_YiClutAllocSplit = 0x10;
        tbl = g_YiClutOffsetsMode34;
        break;
    }
    sub = 0;
    for (i = 0; i < count; i++) {
        if ((u32)i == g_YiClutAllocSplit) {
            addr = 0xB8000;
        }
        if ((u32)i < g_YiClutAllocSplit) {
            sceGsSetDefStoreImage(&tag, (s16)(addr / 64 + (tbl[sub++] >> 6)), 1, SCE_GS_PSMCT32, 0, 0, 0x10, 0x10);
            FlushCache(0);
            sceGsSyncPath(0, 0);
            sceGsExecStoreImage(&tag, o->source[i].colors);
            if (sub >= 4) {
                sub = 0;
                addr += 0x800;
            }
        } else {
            sceGsSetDefStoreImage(&tag, (s16)(addr / 64), 1, SCE_GS_PSMCT32, 0, 0, 0x10, 0x10);
            addr += 0x100;
            FlushCache(0);
            sceGsSyncPath(0, 0);
            sceGsExecStoreImage(&tag, o->source[i].colors);
        }
    }
    NO_RESULT;
}

void yiClutAlloc_UploadAll(u8 *dst, int count, int mode)
{
    GsLoadImage tag;
    int addr;
    u32 *tbl;
    int sub;
    int i;

    switch (mode) {
    case 2:
        addr = 0xB4000;
        tbl = g_YiClutOffsetsMode2;
        g_YiClutAllocSplit = 0x20;
        break;
    case 3:
        addr = 0x18000;
        tbl = g_YiClutOffsetsMode34;
        g_YiClutAllocSplit = 0x20;
        break;
    case 4:
        addr = 0x82000;
        g_YiClutAllocSplit = 0x10;
        tbl = g_YiClutOffsetsMode34;
        break;
    }
    sub = 0;
    for (i = 0; i < count; i++, dst += 0x400) {
        if ((u32)i == g_YiClutAllocSplit) {
            addr = 0xB8000;
        }
        if ((u32)i < g_YiClutAllocSplit) {
            sceGsSetDefLoadImage(&tag, (s16)(addr / 64 + (tbl[sub++] >> 6)), 1, SCE_GS_PSMCT32, 0, 0, 0x10, 0x10);
            FlushCache(0);
            sceGsSyncPath(0, 0);
            sceGsExecLoadImage(&tag, dst);
            if (sub >= 4) {
                sub = 0;
                addr += 0x800;
            }
        } else {
            sceGsSetDefLoadImage(&tag, (s16)(addr / 64), 1, SCE_GS_PSMCT32, 0, 0, 0x10, 0x10);
            addr += 0x100;
            FlushCache(0);
            sceGsSyncPath(0, 0);
            sceGsExecLoadImage(&tag, dst);
        }
    }
}

typedef struct {
    u64 tag[2];
    YiPaletteRow rec[YI_PALETTE_COUNT];
} YiClutPacketBuffer;

typedef struct {
    YiClutPacketBuffer packet;
    u32 packetQwc;
    u8 pad13B14[0xC];
    YiClutPacketBuffer copy;
    u8 pad27630[0x676B0 - 0x27630];
    u32 copyQwc;
    u8 pad676B4[0x67F38 - 0x676B4];
    u32 mode;
} YiClutAlloc;

enum { GS_BITBLTBUF = 0x50, GS_TRXPOS = 0x51, GS_TRXREG = 0x52, GS_TRXDIR = 0x53 };

static inline void write_gs_register(u32 *q, u32 reg, u32 lo, u32 hi)
{
    q[0] = lo;
    q[1] = hi;
    q[2] = reg;
    q[3] = 0;
}

void yiClutAlloc_makepacket(void *ctx, const R2Quad *src, int count, u32 mode)
{
    /* The drawing context holds the active mode. */
    YiClutAlloc *o = ctx;
    u32 addr;
    u32 *tbl;
    u32 sub;
    int i, j;
    u32 *p;

    switch (o->mode) {
    case 2:
        addr = 0xB4000;
        tbl = g_YiClutOffsetsMode2;
        g_YiClutAllocSplit = 0x20;
        break;
    case 3:
        addr = 0x18000;
        tbl = g_YiClutOffsetsMode34;
        g_YiClutAllocSplit = 0x20;
        break;
    case 4:
        addr = 0x82000;
        tbl = g_YiClutOffsetsMode34;
        g_YiClutAllocSplit = 0x10;
        break;
    default:
        addr = 0xB4000;
        tbl = g_YiClutOffsetsMode2;
        break;
    }

    p = (u32 *)o->packet.tag;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = (count * 0x46) | 0x51000000;

    sub = 0;
    for (i = 0; i < YI_PALETTE_COUNT; i++) {
        u32 *qp;
        u64 trxpos = GS_TRXPOS;

        if ((u32)i == g_YiClutAllocSplit) {
            addr = 0xB8000;
        }
        qp = (u32 *)&o->packet.rec[i];
        qp[0] = 4;
        qp[1] = 0x10030000;
        qp[2] = 0xE;
        qp[3] = 0;
        qp += 4;
        if ((u32)i < g_YiClutAllocSplit) {
            u64 v = ((u64)((addr >> 6) + (tbl[sub++] >> 6)) << 32) | ((u64)1 << 48);
            u32 *q = qp;
            qp += 4;
            write_gs_register(q, GS_BITBLTBUF, v, v >> 32);
            if (sub >= 4) {
                sub = 0;
                addr += 0x800;
            }
        } else {
            u64 v = ((u64)(addr >> 6) << 32) | ((u64)1 << 48);
            u32 *q = qp;
            qp += 4;
            write_gs_register(q, GS_BITBLTBUF, v, v >> 32);
            addr += 0x100;
        }
        {
            u32 *q = qp;
            qp += 4;
            write_gs_register(q, trxpos, 0, 0);
        }
        {
            u32 *q = qp;
            qp += 4;
            write_gs_register(q, GS_TRXREG, 0x10, 0x10);
        }
        {
            u32 *q = qp;
            qp += 4;
            write_gs_register(q, GS_TRXDIR, 0, 0);
        }
        qp[0] = 0x8040;
        qp[1] = 0x08000000;
        qp[2] = 0;
        qp[3] = 0;
        qp += 4;
        if (src != 0) {
            for (j = 0; j < 64; j++) {
                qp[0] = src->a;
                qp[1] = src->b;
                qp[2] = src->c;
                qp[3] = src->d;
                src++;
                qp += 4;
            }
        }
    }
    o->packetQwc = count * 0x46 + 1;
    o->copy = o->packet;
    o->copyQwc = o->packetQwc;
}

void yiClutAlloc_copy256(YiRenderWork *o, R2Quad *src, int idx) {
    R2Quad *d = (R2Quad *)o->source[idx].colors;
    int i;

    for (i = 0; i < 64; i++) {
        d[i].a = src[i].a;
        d[i].b = src[i].b;
        d[i].c = src[i].c;
        d[i].d = src[i].d;
    }
}

void yiClutAlloc_copy16(YiRenderWork *o, R2Quad *src, int idx, int sub) {
    R2Quad *d = &((R2Quad *)o->source[idx].colors)[(sub / 2) * 8 + (sub % 2) * 2];

    d->a = src->a;
    d->b = src->b;
    d->c = src->c;
    d->d = src->d;
    src++;
    d++;
    d->a = src->a;
    d->b = src->b;
    d->c = src->c;
    d->d = src->d;
    src++;
    d += 3;
    d->a = src->a;
    d->b = src->b;
    d->c = src->c;
    d->d = src->d;
    src++;
    d++;
    d->a = src->a;
    d->b = src->b;
    d->c = src->c;
    d->d = src->d;
}

#ifndef FFX_PARTIAL_EE
/* CLUT addresses within one 0x800-word allocation. The slot counter in
 * yiClutAlloc_get256 wraps after each group of four palettes. */
u32 g_YiClutOffsetsMode2[4] PAL_DATA("yi_clut_mode2") = { 0x400, 0x500, 0x600, 0x700 };
u32 g_YiClutOffsetsMode34[4] PAL_DATA("yi_clut_mode34") = { 0x100, 0x300, 0x500, 0x700 };
#endif
