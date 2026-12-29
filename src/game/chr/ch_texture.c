/* tu_023 0x116cb8-0x117d38: medium; ~Ch (config/tu_map.tsv) */
/* Texture and palette tables of characters. It turns the texture block of a loaded model into upload records for
 * images and palettes (CLUTs) and GS TEX0 settings, and prepares the shared specular texture, which Ch_DrawMain sends
 * when needed. It also makes a private copy of a character's palettes, so that effects can recolor it; opu_color.c
 * changes hue, saturation and value of the copy. A petrified character gets no new copy. */
#include "ffx/source_lines.h"
#include "common.h"
#include "ch_func_check.h"
#ifdef FFX_TARGET_OPM
extern char g_ChTextureIndexExpr[], g_ChTextureWidthExpr[], g_ChTextureHeightExpr[];
extern char g_ChTextureClutIndexExpr[], g_ChTextureSizeExpr[];
extern char g_ChrClutDisposeFmt[], g_ChrClutCreateFmt[];
#endif
#include "ffx/gs_psm.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/chr_gs_packet.h"
#include "chr_packet.h"


void Ch_TexDataMapping(ChrParamSub *s)
{
    s32 diff;
    s32 i;

    if (s == 0 || s->version < 0x1029) {
        return;
    }
    diff = DISC_ADDR(s) - s->mappedBase;
    if (diff == 0) {
        return;
    }
    DISC_MOVE(ChrTextureLink, s->links, diff);
    DISC_MOVE(ChrPaletteSource, s->palettes, diff);
    DISC_MOVE(ChrTextureImage, s->images, diff);
    s->mappedBase = DISC_ADDR(s);
    if (s->version >= 0x1126 && s->animation != 0) {
        s->animation += diff;
    }
    for (i = 0; i < s->paletteCount; i++) {
        DISC_MOVE(u8, CHR_TEX_PALETTES(s)[i].data, diff);
        if (DISC_GET(u8, CHR_TEX_PALETTES(s)[i].data)[0] == 0 && DISC_GET(u8, CHR_TEX_PALETTES(s)[i].data)[1] == 0xFF && DISC_GET(u8, CHR_TEX_PALETTES(s)[i].data)[2] == 0) {
            u8 *p = DISC_GET(u8, CHR_TEX_PALETTES(s)[i].data);
            p[0] = p[1] = p[2] = p[3] = 0;
        }
        if (DISC_GET(u8, CHR_TEX_PALETTES(s)[i].data)[0] == 0xFF && DISC_GET(u8, CHR_TEX_PALETTES(s)[i].data)[1] == 0 && DISC_GET(u8, CHR_TEX_PALETTES(s)[i].data)[2] == 0) {
            u8 *p = DISC_GET(u8, CHR_TEX_PALETTES(s)[i].data);
            p[0] = p[1] = p[2] = p[3] = 0;
        }
    }
    for (i = 0; i < s->imageCount; i++) {
        if (CHR_TEX_IMAGES(s)[i].data != 0) {
            CHR_TEX_IMAGES(s)[i].data += diff;
        }
    }
}

s32 Sg_GsloadSetBase(ChrTextureUpload *t)
{
    t->pk.bitbltbuf.DBP = t->tbp;
    NO_RESULT;
}

QwPkt *Ch_TextureUploadPktWrite(QwPkt *pkt, ChrTextureUpload *t)
{
    QwPkt *ret;

    pkt->dma.address = 0;
    pkt->dma.vif = 0;
    pkt->dma.tag = 0x10000006;
    pkt++;
    ret = pkt + 6;
    *(V0GsLoadPk *)pkt = t->pk;
    return ret;
}

void Sg_GsloadInitPacket(V0GsLoadPk *p, int dbw, int dpsm, int dsax, int dsay, int rrw, int rrh)
{
    memset(p, 0, sizeof(V0GsLoadPk));
    p->vif1 = 0x51000005;
    p->giftag.NLOOP = 4;
    p->giftag.EOP = 1;
    p->giftag.FLG = 0;
    p->giftag.NREG = 1;
    p->giftag.REGS0 = 0xE;
    p->bitbltbufaddr = 0x50;
    p->bitbltbuf.DBW = dbw;
    p->bitbltbuf.DPSM = dpsm;
    p->trxposaddr = 0x51;
    p->trxpos.DSAX = dsax;
    p->trxpos.DSAY = dsay;
    p->trxregaddr = 0x52;
    p->trxreg.RRW = rrw;
    p->trxreg.RRH = rrh;
    p->trxdiraddr = 0x53;
}

void Ch_TextureSetImage(ChrTextureImage *h, ChrTextureUpload *t)
{
    t->tbw = h->w >> 6;
    t->data = h->data;
    t->blocks = h->blocks;
    Sg_GsloadInitPacket(&t->pk, t->tbw, h->psm, h->x, h->y, h->w, h->h);
}

void Ch_TextureSetClut(ChrPaletteSource *in, ChrTextureUpload *t)
{
    int rrh;

    if (in->count <= 16) {
        t->clutBlocks = 1;
        rrh = 2;
    } else {
        t->clutBlocks = 4;
        rrh = 16;
    }
    t->data = in->data;
    t->blocks = t->clutBlocks;
    Sg_GsloadInitPacket(&t->pk, 1, SCE_GS_PSMCT32, 0, 0, 16, rrh);
}

void Ch_TextureSetRegs(const ChrTextureLink *src, ChrTextureInfo *dst)
{
    s32 th = 0;
    s32 tw = 0;

    dst->clutIndex = src->clutIndex;
    dst->imageIndex = src->imageIndex;
    dst->imageWidth = src->width;
    dst->imageHeight = src->height;
    dst->alphaMode = src->offsets & 0xFF;
    dst->alphaFix = src->offsets >> 8;
    dst->height = 1;
    dst->width = 1;
    while (dst->height < src->height) {
        dst->height <<= 1;
        th++;
    }
    while (dst->width < src->width) {
        dst->width <<= 1;
        tw++;
    }
    dst->tex0.bits.TBW = dst->imageWidth / 64;
    dst->tex0.bits.TW = tw;
    dst->tex0.bits.TH = th;
    dst->tex0.bits.PSM = src->format;
    dst->tex0.bits.TCC = 1;
    dst->tex0.bits.TFX = 0;
    dst->tex0.bits.CPSM = SCE_GS_PSMCT32;
    dst->tex0.bits.CSM = 0;
    dst->tex0.bits.CSA = 0;
    dst->tex0.bits.CLD = 1;
}

ChrTextureUpload *Ch_TextureGetClutUploads(void)
{
    return g_ChrTexClutUploads;
}

s32 func_00117340(void)
{
    return D_0057F6BC;
}

ChrTextureUpload *Ch_TextureGetImageUploads(void)
{
    return g_ChrTexImageUploads;
}

s32 func_00117360(void)
{
    return D_0057F6B8;
}

s32 func_00117370(void)
{
    return D_0057F6C0;
}

void Ch_TextureReMapping(Chr *chr)
{
    ChrParamSub *s = chr->param->textures;
    u8 *work;
    s32 i;
    s32 n;
    u16 ntex;

    if (s == 0 || s->version < 0x1029) {
        return;
    }
    work = chr->work6E8;
    if (work == 0) {
        return;
    }
    i = s->linkCount * (int)sizeof(ChrTextureInfo);
    n = s->paletteCount * (int)sizeof(ChrTextureUpload);
    chr->clutUploads = (ChrTextureUpload *)(work + i);
    chr->clutCount = s->paletteCount;
    chr->imageCount = s->imageCount;
    ntex = s->linkCount;
    g_ChrTexClutUploads = chr->clutUploads;
    chr->textureLinks = (ChrTextureInfo *)work;
    g_ChrTexImageUploads = (ChrTextureUpload *)(n + (u8 *)chr->clutUploads);
    chr->imageUploads = g_ChrTexImageUploads;
    chr->textureLinkCount = ntex;
    n = 0;
    for (i = 0; i < s->paletteCount; i++) {
        Ch_TextureSetClut(&CHR_TEX_PALETTES(s)[i], g_ChrTexClutUploads + i);
        n += g_ChrTexClutUploads[i].blocks;
    }
    chr->clutBlocks = n;
    n = 0;
    for (i = 0; i < s->imageCount; i++) {
        Ch_TextureSetImage(&CHR_TEX_IMAGES(s)[i], (ChrTextureUpload *)g_ChrTexImageUploads + i);
        n += ((ChrTextureUpload *)g_ChrTexImageUploads)[i].blocks;
    }
    chr->imageBlocks = n;
    for (i = 0; i < s->linkCount; i++) {
        Ch_TextureSetRegs(&CHR_TEX_LINKS(s)[i], (ChrTextureInfo *)work + i);
    }
    if (chr->clutEnabled) {
        Ch_ClutEnable(chr, 1);
    }
    if (s->version >= 0x1126) {
        chr->textureAnim = DISC_PTR(TexAnimHeader, s->animation);
    }
}

u16 Ch_TextureGetNbImage(Chr *chr)
{
    ChrParamSub *s;

    CH_CHECK(g_ChTexture, chr, 215);
    s = chr->param->textures;
    if (s == 0) {
        return 0;
    }
    return s->imageCount;
}

u16 Ch_TextureGetNbClut(Chr *chr)
{
    ChrParamSub *s;

    CH_CHECK(g_ChTexture, chr, 223);
    s = chr->param->textures;
    if (s == 0) {
        return 0;
    }
    return s->paletteCount;
}

void *Ch_TextureGetImagePtr(Chr *chr, s32 i, s32 *width, s32 *height)
{
    ChrParamSub *s;
    ChrTextureImage *e;

    CH_CHECK(g_ChTexture, chr, 232);
    s = chr->param->textures;
    if (s == 0) {
        return 0;
    }
#ifdef FFX_TARGET_OPM
    CH_ASSERT(g_ChTexture, i < s->imageCount, g_ChTextureIndexExpr, 235, 0);
    CH_ASSERT(g_ChTexture, width, g_ChTextureWidthExpr, 236, 0);
    CH_ASSERT(g_ChTexture, height, g_ChTextureHeightExpr, 237, 0);
#endif
    e = &CHR_TEX_IMAGES(s)[i];
    *width = e->w;
    *height = e->h;
    return DISC_PTR(void, e->data);
}

void *Ch_TextureGetClutPtr(Chr *chr, int i, s32 *out)
{
    ChrParamSub *sub;
    ChrPaletteSource *p;
    void *data;

    CH_CHECK(g_ChTexture, chr, 247);
    sub = chr->param->textures;
    if (sub == 0) {
        return 0;
    }
#ifdef FFX_TARGET_OPM
    CH_ASSERT(g_ChTexture, i < sub->paletteCount, g_ChTextureClutIndexExpr, 250, 0);
    CH_ASSERT(g_ChTexture, out, g_ChTextureSizeExpr, 251, 0);
#endif
    p = &CHR_TEX_PALETTES(sub)[i];
    data = DISC_PTR(void, p->data);
    *out = p->count;
    return data;
}

extern ChrParamSub *g_ChrSpecularTexData;
extern ChrTextureUpload g_ChrSpecularImageUpload;
extern ChrTextureUpload g_ChrSpecularClutUpload;

void Ch_TextureSpecInitAll(void)
{
    ChrParamSub *s = g_ChrSpecularTexData;

    Ch_TexDataMapping(s);
    Ch_TextureSetClut(CHR_TEX_PALETTES(s), &g_ChrSpecularClutUpload);
    Ch_TextureSetImage(CHR_TEX_IMAGES(s), &g_ChrSpecularImageUpload);
    Ch_TextureSetRegs(CHR_TEX_LINKS(s), &g_ChrSpecularInfo);
    g_ChrSpecularImageUpload.tbp = 0x2EA0;
    g_ChrSpecularClutUpload.tbp = 0x2EF8;
    Sg_GsloadSetBase(&g_ChrSpecularImageUpload);
    Sg_GsloadSetBase(&g_ChrSpecularClutUpload);
    g_ChrSpecularInfo.tex0.bits.TBP0 = g_ChrSpecularImageUpload.tbp;
    g_ChrSpecularInfo.tex0.bits.CBP = g_ChrSpecularClutUpload.tbp;
}

ChrTextureInfo *Sg_TextureGetSpecular(void)
{
    return &g_ChrSpecularInfo;
}

typedef struct {
    u8 pad[0x7FEC];
    u32 vif1;
    u32 gif;
} TexDataHdr;

QwPkt *Ch_TextureSendSpecular(QwPkt *pkt)
{
    ChrTextureUpload *t;
    s32 d;

    t = &g_ChrSpecularImageUpload;
    pkt->dma.tag = 0x30000006;
    pkt->dma.address = DISC_ADDR(t);
    pkt->dma.vif = 0;
    pkt++;
    {
        TexDataHdr *h;
        d = t->data;
        h = DISC_PTR(TexDataHdr, d - 0x8000);
        h->vif1 = (u16)h->vif1 | 0x51000000;
        pkt->dma.tag = ((h->gif & 0x7FFF) + 2) | 0x30000000;
    }
    pkt->dma.address = t->data - 0x20;
    pkt->dma.vif = 0;
    pkt++;
    t = &g_ChrSpecularClutUpload;
    pkt->dma.tag = 0x30000006;
    pkt->dma.address = DISC_ADDR(t);
    pkt->dma.vif = 0;
    pkt++;
    {
        TexDataHdr *h;
        d = t->data;
        h = DISC_PTR(TexDataHdr, d - 0x8000);
        h->vif1 = (u16)h->vif1 | 0x51000000;
        pkt->dma.tag = ((h->gif & 0x7FFF) + 2) | 0x30000000;
    }
    pkt->dma.address = t->data - 0x20;
    pkt->dma.vif = 0;
    return pkt + 1;
}

void Ch_TextureSetup(Chr *chr)
{
    ChrParamSub *parameters;
    u8 *work;

    parameters = chr->param->textures;
    if ((parameters != 0) && (parameters->version >= 0x1029U))
    {
        work = user_malloc((parameters->linkCount * sizeof(ChrTextureInfo)) + (parameters->paletteCount * sizeof(ChrTextureUpload)) + (parameters->imageCount * sizeof(ChrTextureUpload)), MEM_OWNER_SUGI, g_ChrTextureSrcFileName, 0x170);
        memset(work, 0, Sg_MemGetSize(work));
        Sg_MemSetStr(work, g_ChrTextureMemLabel, -1);
        chr->work6E8 = work;
        Ch_TextureReMapping(chr);
        if (chr->textureAnim != 0)
        {
            chr->textureAnimSlot = chr_texanim_set(chr->param->textures, chr);
        }
    }
}

void Ch_ClutEnable(Chr *chr, int v)
{
    ChrClut *p = chr->cluts;
    ChrTextureUpload *d = chr->clutUploads;
    int i;

    if (p) {
        for (i = 0, chr->clutEnabled = v; i < chr->clutCount; i++) {
            d[i].data = DISC_ADDR(v ? p[i].copy : p[i].source);
        }
    }
}

void Ch_ClutDispose(void *p)
{
    Chr *chr = p;

    if (chr->cluts) {
#ifdef FFX_TARGET_OPM
        DebugPrintf(g_ChrClutDisposeFmt, chr->name, op_get_chr_status_stone(chr));
#endif
        if (op_get_chr_status_stone(chr) == 0) {
            Ch_ClutEnable(chr, 0);
            user_free(chr->cluts, MEM_OWNER_SUGI);
            chr->cluts = 0;
        }
    }
}

static inline s32 clutCopySize(const u8 *src)
{
    return ((*(const u32 *)(src - 0x10) & 0x7FFF) + 2) << 4;
}

void Ch_ClutMapping(Chr *chr, s32 copy)
{
    u8 unused[0x20];
    ChrParamSub *sub = chr->param->textures;
    ChrClut *tbl = chr->cluts;
    s32 i, off, dataOff;

    if (tbl != 0) {
        off = chr->clutCount * sizeof(ChrClut);
        for (i = 0; i < chr->clutCount; i++) {
            u8 *src;

            while ((off + 0x20) & 0x7F) {
                off++;
            }
            dataOff = off + 0x20;
            src = DISC_GET(u8, CHR_TEX_PALETTES(sub)[i].data);
            tbl[i].copy = (u8 *)tbl + dataOff;
            tbl[i].size = clutCopySize(src);
            tbl[i].source = src;
            tbl[i].count = CHR_TEX_PALETTES(sub)[i].count;
            if (copy != 0) {
                memcpy(tbl[i].copy - 0x20, src - 0x20, tbl[i].size);
            }
            off = dataOff + tbl[i].size;
        }
    }
}

extern char g_ChrClutMemLabelFmt[];

void Ch_ClutCreate(Chr *chr)
{
    char name[0x20];
    ChrParamSub *sub = chr->param->textures;
    s32 i, off, dataOff;

#ifdef FFX_TARGET_OPM
    DebugPrintf(g_ChrClutCreateFmt, chr->name, op_get_chr_status_stone(chr));
#endif
    if (op_get_chr_status_stone(chr) == 0) {
        Ch_ClutDispose(chr);
        off = chr->clutCount * sizeof(ChrClut);
        for (i = 0; i < chr->clutCount; i++) {
            u8 *src;

            while ((off + 0x20) & 0x7F) {
                off++;
            }
            dataOff = off + 0x20;
            src = DISC_GET(u8, CHR_TEX_PALETTES(sub)[i].data);
            off = dataOff + clutCopySize(src);
        }
        Sg_MemSetAlign(0x40);
        chr->cluts = user_malloc(off, MEM_OWNER_SUGI, g_ChrTextureSrcFileName, 0x1CA + CHR_CLUT_LINE);
        sprintf(name, g_ChrClutMemLabelFmt, chr->name);
        Sg_MemSetStr(chr->cluts, (u8 *)name, -1);
        Ch_ClutMapping(chr, 1);
        Ch_ClutEnable(chr, 1);
    }
}

s16 Ch_ClutGetNb(Chr *chr)
{
    return chr->clutCount;
}

s32 Ch_ClutGetSize(Chr *chr, s32 i)
{
    if (chr->cluts == 0) {
        return 0;
    }
    return (chr->cluts[i].size - 32) / 4;
}

u8 *Ch_ClutGetPtr(Chr *chr, s32 i)
{
    ChrClut *tbl = chr->cluts;

    if (tbl == 0) {
        return 0;
    }
    return tbl[i].copy;
}

void *Ch_ClutGetOrgPtr(Chr *chr, s32 i)
{
    ChrClut *tbl = chr->cluts;

    if (tbl == 0) {
        return 0;
    }
    return tbl[i].source;
}

void Ch_ClutSetGray(Chr *chr)
{
    int i, j;
    int n = Ch_ClutGetNb(chr);

    for (i = 0; i < n; i++) {
        int size = Ch_ClutGetSize(chr, i);
        u8 *dst = Ch_ClutGetPtr(chr, i);
        u8 *src = Ch_ClutGetOrgPtr(chr, i);

        for (j = 0; j < size; j++) {
            int v = (src[0] + src[1] + src[2]) / 3;

            src += 4;
            dst[2] = v;
            dst[1] = v;
            dst[0] = v;
            dst += 4;
        }
    }
}

#ifndef FFX_PARTIAL_EE
/* Ch_TextureSpecInitAll maps the offsets in the embedded specular texture. */
extern ChrParamSub g_ChrSpecularTexFile;
ChrParamSub *g_ChrSpecularTexData PAL_DATA("chr_specular_texture") = &g_ChrSpecularTexFile;
#endif
