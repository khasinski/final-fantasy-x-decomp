/* tu_001 0x103c28-0x1041c8: low; unk_103C28 (config/tu_map.tsv) */
/* Turns a TIM image with 4-bit or 8-bit pixels and a palette into a texture for the GS. It rounds width and height up
 * to powers of two, converts the 15-bit colors to 32 bits in GS palette order, assigns the next free place in video
 * memory and builds the two load packets; a second function sends image and palette. No C code in the game calls
 * these functions. */
#include "ffx/source_lines.h"
#include "common.h"
#include "ffx/gs_psm.h"
#include "ffx/gs_image.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

void Ch_TexSetVramBases(s32 textureBase, s32 paletteBase)
{
    g_ChrTexTbp = textureBase;
    g_ChrTexCbp = paletteBase;
}

u32 Ch_RelocOffsetTable(u32 *p)
{
    u32 i;

    for (i = 1; i <= p[0]; i++) {
        p[i] += DISC_ADDR(p); /* offsets to addresses */
    }
    return p[0];
}

void Ch_TimSetSource(ChrTimHeader *tim)
{
    g_ChrTimHeader = tim;
}

ChrTimView *Ch_TimGetView(ChrTimView *out)
{
    ChrTimHeader *hdr = g_ChrTimHeader;
    u8 *block = (u8 *)hdr;

    block += sizeof(*hdr);
    if (hdr->magic != 0x10) {
#ifdef FFX_TARGET_OPM
        extern char g_ChrReadTimError[];
        void DebugPrintf(char *fmt, ...);
        DebugPrintf(g_ChrReadTimError);
#endif
        func_002EA328(-1);
    }
    out->flags = hdr->flags;
    if (hdr->flags & 8) {
        out->palette = &((ChrTimBlock *)block)->rect;
        out->colors = (s16 *)(block + sizeof(ChrTimBlock));
        block += ((ChrTimBlock *)block)->bytes;
    }
    out->image = &((ChrTimBlock *)block)->rect;
    out->pixels = block + sizeof(ChrTimBlock);
    return out;
}

extern char g_ChrTexEmptyName[];

typedef struct ChrTexture {
    u16 cbp;
    u16 tbp;
    u16 stride;
    s8 bpp;
    s8 clut_h;
    u8 *img_buf;
    u8 *clut_buf;
    GsLoadImage img_dma;
    GsLoadImage clut_dma;
    u16 tex_w;
    u16 tex_h;
    u16 src_w;
    u16 src_h;
} ChrTexture;

static __inline__ u16 _chr_src_w(ChrTexture *t)
{
    return t->src_w;
}

void Ch_TexInitFromTim(ChrTexture *tex, ChrTimHeader *tim_addr)
{
    ChrTimView rp;
    u8 pad[0x270];
    s32 psm;
    s32 ofs;
    s32 i;
    u16 new_var;
    s32 j;
    u8 *src;
    u8 *dst;
    s32 clut_cnt;
    s16 *csrc;
    u8 *cdst;

    Ch_TimSetSource(tim_addr);
    Ch_TimGetView(&rp);
    psm = SCE_GS_PSMCT32;
    switch (rp.flags & 7) {
    case 0: {
        s32 w = rp.image->widthWords * 4;
        tex->bpp = 4;
        psm = SCE_GS_PSMT4;
        tex->src_w = w;
        break;
    }
    case 1: {
        s32 w = rp.image->widthWords * 2;
        tex->bpp = 8;
        psm = SCE_GS_PSMT8;
        tex->src_w = w;
        break;
    }
    }
    tex->tbp = g_ChrTexTbp;
    tex->cbp = g_ChrTexCbp;
    tex->src_h = rp.image->height;
    tex->tex_w = 1;
    tex->tex_h = 1;
    while (tex->tex_w < tex->src_w) {
        tex->tex_w <<= 1;
    }
    while (tex->tex_h < tex->src_h) {
        tex->tex_h <<= 1;
    }
    if (tex->bpp == 4) {
        new_var = tex->tex_w;
        tex->stride = new_var >> 1;
    } else {
        tex->stride = tex->tex_w;
    }
    dst = user_malloc(tex->stride * tex->src_h, MEM_OWNER_SUGI, g_ChrTexEmptyName, 0x9C + CHR_TIM_LINE);
    tex->img_buf = dst;
    src = rp.pixels;
    if (tex->bpp == 4) {
        new_var = tex->tex_w;
        tex->stride = new_var >> 1;
        for (i = 0; i < tex->src_h; i++) {
            ofs = (i * tex->tex_w) / 2;
            for (j = 0; j < (_chr_src_w(tex) >> 1); j++) {
                dst[ofs++] = *src++;
            }
        }
    } else {
        for (i = 0; i < tex->src_h; i++) {
            ofs = i * tex->tex_w;
            for (j = 0; j < tex->src_w; j++) {
                dst[ofs++] = *src++;
            }
        }
    }
    g_ChrTexTbp += (tex->stride * tex->tex_h) / 256;
    if (tex->bpp == 4) {
        tex->clut_h = 2;
        clut_cnt = 16;
        g_ChrTexCbp += 1;
        tex->clut_buf = user_malloc(0x80, MEM_OWNER_SUGI, g_ChrTexEmptyName, 0xC3 + CHR_TIM_LINE);
    } else {
        tex->clut_h = 16;
        clut_cnt = 256;
        g_ChrTexCbp += 4;
        tex->clut_buf = user_malloc(0x400, MEM_OWNER_SUGI, g_ChrTexEmptyName, 0xC8 + CHR_TIM_LINE);
    }
    cdst = tex->clut_buf;
    csrc = rp.colors;
    for (j = 0; j < clut_cnt; j++) {
        s32 idx = j & 0xE7;
        s8 *out;
        if (j & 8) {
            idx += 0x10;
        }
        if (j & 0x10) {
            idx = (idx + 8) * 4;
        } else {
            idx = idx * 4;
        }
        out = (s8 *)cdst + idx;
        out[0] = (csrc[j] & 0x1F) << 3;
        out[1] = ((csrc[j] >> 5) & 0x1F) << 3;
        out[2] = (((u16)csrc[j] >> 10) & 0x1F) << 3;
        /* The unconditional alpha overwrite below is present even for transparent colors. */
        if (csrc[j] != 0) {
            out[3] = -0x80;
        } else {
            out[3] = 0;
        }
        out[3] = -0x80;
    }
    tex->clut_buf[3] = 0;
    sceGsSetDefLoadImage(&tex->img_dma, (s16)tex->tbp, tex->stride >> 6, (s16)psm, 0, 0, (s16)tex->tex_w, (s16)tex->tex_h);
    sceGsSetDefLoadImage(&tex->clut_dma, (s16)tex->cbp, 1, SCE_GS_PSMCT32, 0, 0, 0x10, tex->clut_h);
}

void Ch_TexSendToGs(ChrTexture *p)
{
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceGsExecLoadImage(&p->img_dma, p->img_buf);
    sceGsSyncPath(0, 0);
    sceGsExecLoadImage(&p->clut_dma, p->clut_buf);
    sceGsSyncPath(0, 0);
}

char *func_001041B8(Chr *chr)
{
    return chr->name;
}

void func_001041C0(void) {
}
