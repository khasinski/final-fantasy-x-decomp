/* tu_231 0x209460-0x20cc98: low; ~TOSetExeWindowArea (config/tu_map.tsv) */
#include "common.h"
#include "ffx/gs_image.h"
#include "ffx/dma_channel.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_track.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_panel.h"


u8 *TOGetSaveChrName(int i)
{
    if (i >= 20) {
        return MsGetRamChrName(i);
    }
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        Atel_NameFromLang1((u8 *)MsGetSaveChrName(i), g_TOSaveChrNames[i].text);
        return g_TOSaveChrNames[i].text;
    }
    return (u8 *)MsGetSaveChrName(i);
}

void TOInitPadData(void)
{
    memset(&toPad, 0, 0x40);
    toPad.leftX = 0x80;
    toPad.leftY = 0x80;
    toPad.b20 = 0x80;
    toPad.b21 = 0x80;
}

/* Head of a font file; the names are guessed from TOFTCTransfer, offsets count from the head. */
typedef struct FtcHdr {
    u8 pad00[4];
    /* 0x04 */ u16 version;
    u16 pad06;
    /* 0x08 */ u16 font; /* index in g_TOFonts */
    u8 pad0A[6];
    /* 0x10 */ u32 widthsSize;
    u8 pad14[0xC];
    /* 0x20 */ u32 pixelsOffset;
    /* 0x24 */ u32 pixelsSize;
    /* 0x28 */ u16 width;
    /* 0x2A */ u16 height;
    u8 pad2C[4];
    /* 0x30 */ u32 widthsOffset;
} FtcHdr;


int TOFTCTransfer(FtcHdr *p)
{
    if (p->version < 0xC8) {
        return 1;
    }
    g_TOFonts[p->font].pixels = (u8 *)p + p->pixelsOffset;
    g_TOFonts[p->font].pixelSize = p->pixelsSize;
    g_TOFonts[p->font].width = p->width;
    g_TOFonts[p->font].height = p->height;
    if (p->font == 0) {
        memcpy(g_TOFont0PixelBuf, (u8 *)p + p->pixelsOffset, p->pixelsSize);
        g_TOFonts[p->font].pixels = g_TOFont0PixelBuf;
    }
    if (p->font == 4) {
        memcpy(g_TOFontPixelBuf, (u8 *)p + p->pixelsOffset, p->pixelsSize);
        g_TOFonts[p->font].pixels = g_TOFontPixelBuf;
    }
    switch (p->font) {
    case 0:
        g_TOFonts[p->font].widths = g_TOFont0Widths;
        break;
    case 1:
        g_TOFonts[p->font].widths = g_TOFont1Widths;
        break;
    case 2:
        g_TOFonts[p->font].widths = g_TOFont2Widths;
        break;
    case 3:
        g_TOFonts[p->font].widths = g_TOFont3Widths;
        break;
    case 4:
        g_TOFonts[p->font].widths = g_TOFont4Widths;
        break;
    default:
        g_TOFonts[p->font].widths = 0;
        return 1;
    }
    memcpy(g_TOFonts[p->font].widths, (u8 *)p + p->widthsOffset, p->widthsSize);
    return 0;
}

void TOTransImageHL(const void *addr, int dbp, int psm, int x, int y, int w, int h)
{
    Qword tag[2];
    DmaChannel *ch = sceDmaGetChan(2);
    int size;
    int qwc;
    int bw;

    tag[0].ul128 = 0;
    tag[0].ui32[0] = 0x30000006;
    tag[0].ui32[1] = (u32)(uptr)g_TOGsCopyPacket;
    switch (psm) {
    case 0:
        size = w * (h << 2);
        break;
    case 1:
        size = w * ((h << 1) + h);
        break;
    case 2:
    case 10:
        size = w * (h << 1);
        break;
    case 19:
    case 27:
        size = w * h;
        break;
    case 20:
    case 36:
    case 44:
        size = w / 2 * h;
        break;
    }
    bw = w / 64;
    qwc = size / 16;
    if (bw == 0) {
        bw = 1;
    }
    tag[1].ul128 = 0;
    tag[1].ui32[1] = (u32)(uptr)addr;
    g_TOGsCopyPacket[0] = 0x1000000000000004;
    g_TOGsCopyPacket[1] = 0xE;
    g_TOGsCopyPacket[2] = ((u64)dbp << 32) | ((u64)bw << 48) | ((u64)psm << 56);
    g_TOGsCopyPacket[3] = 0x50;
    g_TOGsCopyPacket[4] = ((u64)x << 32) | ((u64)y << 48);
    g_TOGsCopyPacket[5] = 0x51;
    g_TOGsCopyPacket[6] = w | ((u64)h << 32);
    g_TOGsCopyPacket[7] = 0x52;
    g_TOGsCopyPacket[8] = 0;
    g_TOGsCopyPacket[9] = 0x53;
    g_TOGsCopyPacket[10] = qwc | 0x8000 | ((u64)0x8000 << 44);
    g_TOGsCopyPacket[11] = 0x54;
    tag[1].ui32[0] = qwc;
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceDmaSend(ch, tag);
    sceGsSyncPath(0, 0);
}

void TOTransImageLH(void *dst, int a, int b, int c, int d, int e, int f)
{
    GsStoreImage ctx;

    sceGsSetDefStoreImage(&ctx, a, e / 64, b, c, d, e, f);
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceGsExecStoreImage(&ctx, dst);
    sceGsSyncPath(0, 0);
}

void TOCopyGsLocalImage(int sbp, int spsm, int ssax, int ssay, int unused4, int unused5, int dbp, int dpsm, int dsax, int dsay, int rrw, int rrh)
{
    DmaChannel *dma = sceDmaGetChan(2);
    Qword dmatag;
    int bw = rrw / 64;

    if (bw == 0) {
        bw = 1;
    }
    dmatag.ul128 = 0;
    dmatag.ui32[0] = 5;
    dmatag.ui32[1] = (u32)(uptr)g_TOGsCopyPacket;
    g_TOGsCopyPacket[0] = 0x1000000000008004UL;
    g_TOGsCopyPacket[1] = 0xE;
    g_TOGsCopyPacket[2] = (u64)sbp | ((u64)bw << 16) | ((u64)spsm << 24) | ((u64)dbp << 32) | ((u64)bw << 48) | ((u64)dpsm << 56);
    g_TOGsCopyPacket[3] = 0x50;
    g_TOGsCopyPacket[4] = (u64)ssax | ((u64)ssay << 16) | ((u64)dsax << 32) | ((u64)dsay << 48);
    g_TOGsCopyPacket[5] = 0x51;
    g_TOGsCopyPacket[6] = (u64)rrw | ((u64)rrh << 32);
    g_TOGsCopyPacket[7] = 0x52;
    g_TOGsCopyPacket[8] = 2;
    g_TOGsCopyPacket[9] = 0x53;
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceDmaSend(dma, &dmatag);
    sceGsSyncPath(0, 0);
}

void TOTransTexture(void)
{
    MenuFont *font;

    font = &g_TOFonts[TOGetInternationalBaseDicType()];
    TOTransImageHL(font->pixels, 0x3C00, 0x14, 0, 0, (s32) font->width, (s32) font->height);
    if (MsBattleGetStatus() != 0)
    {
        if (MsBattleGetFontAddress() != 0)
        {
            TOTransImageHL(g_TOFonts[2].pixels, 0x3D00, 0x14, 0, 0, (s32) g_TOFonts[2].width, (s32) g_TOFonts[2].height);
        }
        if (TOGetFFXLang() == 0)
        {
            TOTransImageHL(g_TOFonts[4].pixels, 0x3D40, 0x14, 0, 0, (s32) g_TOFonts[4].width, (s32) g_TOFonts[4].height);
        }
    }
    else if (AtelGetExpandFTCAdrs() != 0)
    {
        TOTransImageHL(g_TOFonts[1].pixels, 0x3D00, 0x14, 0, 0, (s32) g_TOFonts[1].width, (s32) g_TOFonts[1].height);
    }
    TOTransImageHL(g_TOTextureImage, 0x3D80, 0x14, 0, 0, 0x80, 0x100);
    TOTransImageHL(g_TOIconTexAdrs, 0x3DC0, 0x14, 0, 0, 0x100, 0x80);
    TOTransImageHL(g_TOMenuTexAdrs, 0x3E00, 0x13, 0, 0, 0x100, 0x100);
    TOTransImageHL(TOGetBtlMenuTexAdrs(), 0x3F00, 0x13, 0, 0, 0x100, 0x100);
    TOTransImageHL(g_TOClutPackAdrs, 0x2EA0, 0, 0, 0, 0x40, 0x40);
}

void TOTransTextureMenu(void)
{
    int type = TOGetInternationalBaseDicType();

    if (TOGetFFXLang() == 0) {
        TOTransImageHL(g_TOFonts[0].pixels, 0x3C00, 0x14, 0, 0, g_TOFonts[0].width, g_TOFonts[0].height);
        TOTransImageHL(g_TOFonts[4].pixels, 0x3D40, 0x14, 0, 0, g_TOFonts[4].width, g_TOFonts[4].height);
    } else {
        TOTransImageHL(g_TOFonts[type].pixels, 0x3C00, 0x14, 0, 0, g_TOFonts[type].width, g_TOFonts[type].height);
    }
    if (SaMenuGetFtcBuf() != 0) {
        TOTransImageHL(g_TOFonts[3].pixels, 0x3D00, 0x14, 0, 0, g_TOFonts[3].width, g_TOFonts[3].height);
    }
    TOTransImageHL(g_TOTextureImage, 0x3D80, 0x14, 0, 0, 0x80, 0x100);
    TOTransImageHL(g_TOIconTexAdrs, 0x3DC0, 0x14, 0, 0, 0x100, 0x80);
    TOTransImageHL(g_TOStrTexAdrs, 0x3F00, 0x14, 0, 0, 0x200, 0x80);
    if (TOGetSwapEnvExecFlag() == 0) {
        TOTransImageHL(g_TOMenuTexAdrs, 0x3E00, 0x13, 0, 0, 0x100, 0x100);
        TOTransImageHL(g_TOClutPackAdrs, 0x2EA0, 0, 0, 0, 0x40, 0x40);
    }
}

void TOTransBtlMenuTexture(void)
{
    TOTransImageHL(TOGetBtlMenuTexAdrs(), 0x3F00, 0x13, 0, 0, 0x100, 0x100);
}

void TODVDFileRead(int group, int id, void *buf)
{
    SysVt *vt = GetCD();

    vt->f10(group);
    vt->readFile(id, buf, 0, 0);
    vt->f8(0);
}
