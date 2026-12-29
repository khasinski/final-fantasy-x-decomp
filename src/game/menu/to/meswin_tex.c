/* tu_231 0x209460-0x20cc98: low; ~TOSetExeWindowArea (config/tu_map.tsv) */
/* Fonts and textures of the TO text and menu code. It registers a font file with its pixels and letter widths, and
 * copies images by DMA from main memory to GS memory, back, or inside GS memory. Two functions upload the whole set
 * of fonts, icons, window textures and palettes, one for the message and battle windows, one for the menu. Also here:
 * the name of a character for display, the reset of the pad data, and a blocking file read from disc. */
#include "common.h"
#include "ffx/menu_vram.h"
#include "ffx/gs_image.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_psm.h"
#include "ffx/dma_channel.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_track.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_panel.h"


u8 *TOGetSaveChrName(int chr)
{
    if (chr >= 20) {
        return MsGetRamChrName(chr);
    }
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        Atel_NameFromLang1((u8 *)MsGetSaveChrName(chr), g_TOSaveChrNames[chr].text);
        return g_TOSaveChrNames[chr].text;
    }
    return (u8 *)MsGetSaveChrName(chr);
}

void TOInitPadData(void)
{
    memset(&toPad, 0, 0x40);
    toPad.leftX = 0x80;
    toPad.leftY = 0x80;
    toPad.rightX = 0x80;
    toPad.rightY = 0x80;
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


int TOFTCTransfer(FtcHdr *file)
{
#ifdef FFX_MSG_EARLY
    u8 *widths;
#endif

    if (file->version < 0xC8) {
        return 1;
    }
#ifdef FFX_MSG_EARLY
    widths = TOGetFontWidthTblAdrs(file->font);
#endif
    g_TOFonts[file->font].pixels = (u8 *)file + file->pixelsOffset;
    g_TOFonts[file->font].pixelSize = file->pixelsSize;
    g_TOFonts[file->font].width = file->width;
    g_TOFonts[file->font].height = file->height;
    if (file->font == 0) {
        memcpy(g_TOFont0PixelBuf, (u8 *)file + file->pixelsOffset, file->pixelsSize);
        g_TOFonts[file->font].pixels = g_TOFont0PixelBuf;
    }
#ifndef FFX_MSG_EARLY
    if (file->font == 4) {
        memcpy(g_TOFontPixelBuf, (u8 *)file + file->pixelsOffset, file->pixelsSize);
        g_TOFonts[file->font].pixels = g_TOFontPixelBuf;
    }
    switch (file->font) {
    case 0:
        g_TOFonts[file->font].widths = g_TOFont0Widths;
        break;
    case 1:
        g_TOFonts[file->font].widths = g_TOFont1Widths;
        break;
    case 2:
        g_TOFonts[file->font].widths = g_TOFont2Widths;
        break;
    case 3:
        g_TOFonts[file->font].widths = g_TOFont3Widths;
        break;
    case 4:
        g_TOFonts[file->font].widths = g_TOFont4Widths;
        break;
    default:
        g_TOFonts[file->font].widths = 0;
        return 1;
    }
    memcpy(g_TOFonts[file->font].widths, (u8 *)file + file->widthsOffset, file->widthsSize);
#else
    memcpy(widths, (u8 *)file + file->widthsOffset, file->widthsSize);
#endif
    return 0;
}

void TOTransImageHL(const void *addr, int dbp, int psm, int x, int y, int w, int h)
{
    Qword tag[2];
    DmaChannel *channel = sceDmaGetChan(2);
    int size;
    int qwc;
    int bufferWidth;

    tag[0].ul128 = 0;
    tag[0].ui32[0] = DMA_TAG_REF(6);
    tag[0].ui32[1] = (u32)(uptr)g_TOGsCopyPacket;
    switch (psm) {
    case SCE_GS_PSMCT32:
        size = w * (h << 2);
        break;
    case SCE_GS_PSMCT24:
        size = w * ((h << 1) + h);
        break;
    case SCE_GS_PSMCT16:
    case SCE_GS_PSMCT16S:
        size = w * (h << 1);
        break;
    case SCE_GS_PSMT8:
    case SCE_GS_PSMT8H:
        size = w * h;
        break;
    case SCE_GS_PSMT4:
    case SCE_GS_PSMT4HL:
    case SCE_GS_PSMT4HH:
        size = w / 2 * h;
        break;
    }
    bufferWidth = w / 64;
    qwc = size / 16;
    if (bufferWidth == 0) {
        bufferWidth = 1;
    }
    tag[1].ul128 = 0;
    tag[1].ui32[1] = (u32)(uptr)addr;
    g_TOGsCopyPacket[0] = SCE_GIF_SET_TAG(4, 0, 0, 0, 0, 1);
    g_TOGsCopyPacket[1] = 0xE; /* A+D */
    g_TOGsCopyPacket[2] = GS_SET_BITBLTBUF(0, 0, 0, dbp, bufferWidth, psm);
    g_TOGsCopyPacket[3] = GS_REG_BITBLTBUF;
    g_TOGsCopyPacket[4] = ((u64)x << 32) | ((u64)y << 48);
    g_TOGsCopyPacket[5] = GS_REG_TRXPOS;
    g_TOGsCopyPacket[6] = w | ((u64)h << 32);
    g_TOGsCopyPacket[7] = GS_REG_TRXREG;
    g_TOGsCopyPacket[8] = 0; /* from main memory to the GS */
    g_TOGsCopyPacket[9] = GS_REG_TRXDIR;
    g_TOGsCopyPacket[10] = SCE_GIF_SET_TAG(qwc, 1, 0, 0, 2, 0); /* IMAGE data */
    g_TOGsCopyPacket[11] = GS_REG_HWREG;
    tag[1].ui32[0] = qwc;
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceDmaSend(channel, tag);
    sceGsSyncPath(0, 0);
}

void TOTransImageLH(void *dst, int sbp, int psm, int x, int y, int w, int h)
{
    GsStoreImage store;

    sceGsSetDefStoreImage(&store, sbp, w / 64, psm, x, y, w, h);
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceGsExecStoreImage(&store, dst);
    sceGsSyncPath(0, 0);
}

void TOCopyGsLocalImage(int sbp, int spsm, int ssax, int ssay, int unused4, int unused5, int dbp, int dpsm, int dsax, int dsay, int rrw, int rrh)
{
    DmaChannel *channel = sceDmaGetChan(2);
    Qword tag;
    int bufferWidth = rrw / 64;

    if (bufferWidth == 0) {
        bufferWidth = 1;
    }
    tag.ul128 = 0;
    tag.ui32[0] = 5; /* REFE, 5 quadwords */
    tag.ui32[1] = (u32)(uptr)g_TOGsCopyPacket;
    g_TOGsCopyPacket[0] = SCE_GIF_SET_TAG(4, 1, 0, 0, 0, 1);
    g_TOGsCopyPacket[1] = 0xE; /* A+D */
    g_TOGsCopyPacket[2] = GS_SET_BITBLTBUF(sbp, bufferWidth, spsm, dbp, bufferWidth, dpsm);
    g_TOGsCopyPacket[3] = GS_REG_BITBLTBUF;
    g_TOGsCopyPacket[4] = (u64)ssax | ((u64)ssay << 16) | ((u64)dsax << 32) | ((u64)dsay << 48);
    g_TOGsCopyPacket[5] = GS_REG_TRXPOS;
    g_TOGsCopyPacket[6] = (u64)rrw | ((u64)rrh << 32);
    g_TOGsCopyPacket[7] = GS_REG_TRXREG;
    g_TOGsCopyPacket[8] = 2; /* inside the GS */
    g_TOGsCopyPacket[9] = GS_REG_TRXDIR;
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceDmaSend(channel, &tag);
    sceGsSyncPath(0, 0);
}

#if defined(FFX_MSG_US) || defined(FFX_TARGET_JP_INTL)
static inline int toBaseFont(void)
{
    int type;
    if (FFXGetLang() == 0) {
        if (MsGetSaveConfigEnglish() == 0) {
            type = 0;
        } else {
            type = 4;
        }
    } else {
        type = 4;
    }
    return type;
}
#define TO_FONT_LANG() FFXGetLang()
#else
#define toBaseFont() TOGetInternationalBaseDicType()
#define TO_FONT_LANG() TOGetFFXLang()
#endif

void TOTransTexture(void)
{
#ifdef FFX_MSG_EARLY
    TOTransImageHL(g_TOFonts[0].pixels, TO_VRAM_FONT, SCE_GS_PSMT4, 0, 0, g_TOFonts[0].width, g_TOFonts[0].height);
#else
    MenuFont *font = &g_TOFonts[toBaseFont()];
    TOTransImageHL(font->pixels, TO_VRAM_FONT, SCE_GS_PSMT4, 0, 0, font->width, font->height);
#endif
    if (MsBattleGetStatus() != 0) {
        if (MsBattleGetFontAddress() != 0) {
            TOTransImageHL(g_TOFonts[2].pixels, 0x3D00, SCE_GS_PSMT4, 0, 0, g_TOFonts[2].width, g_TOFonts[2].height);
        }
#ifndef FFX_MSG_EARLY
        if (TO_FONT_LANG() == 0) {
            TOTransImageHL(g_TOFonts[4].pixels, 0x3D40, SCE_GS_PSMT4, 0, 0, g_TOFonts[4].width, g_TOFonts[4].height);
        }
#endif
    } else if (AtelGetExpandFTCAdrs() != 0) {
        TOTransImageHL(g_TOFonts[1].pixels, 0x3D00, SCE_GS_PSMT4, 0, 0, g_TOFonts[1].width, g_TOFonts[1].height);
    }
    TOTransImageHL(g_TOTextureImage, TO_VRAM_ASCII_FONT, SCE_GS_PSMT4, 0, 0, 0x80, 0x100);
    TOTransImageHL(g_TOIconTexAdrs, TO_VRAM_ICON, SCE_GS_PSMT4, 0, 0, 0x100, 0x80);
    TOTransImageHL(g_TOMenuTexAdrs, TO_VRAM_MENU, SCE_GS_PSMT8, 0, 0, 0x100, 0x100);
    TOTransImageHL(TOGetBtlMenuTexAdrs(), TO_VRAM_BTL_MENU, SCE_GS_PSMT8, 0, 0, 0x100, 0x100);
    TOTransImageHL(g_TOClutPackAdrs, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 0x40, 0x40);
}

void TOTransTextureMenu(void)
{
#ifdef FFX_MSG_EARLY
    TOTransImageHL(g_TOFonts[0].pixels, TO_VRAM_FONT, SCE_GS_PSMT4, 0, 0, g_TOFonts[0].width, g_TOFonts[0].height);
#else
    int type = toBaseFont();

    if (TO_FONT_LANG() == 0) {
        TOTransImageHL(g_TOFonts[0].pixels, TO_VRAM_FONT, SCE_GS_PSMT4, 0, 0, g_TOFonts[0].width, g_TOFonts[0].height);
        TOTransImageHL(g_TOFonts[4].pixels, 0x3D40, SCE_GS_PSMT4, 0, 0, g_TOFonts[4].width, g_TOFonts[4].height);
    } else {
        TOTransImageHL(g_TOFonts[type].pixels, TO_VRAM_FONT, SCE_GS_PSMT4, 0, 0, g_TOFonts[type].width, g_TOFonts[type].height);
    }
#endif
    if (SaMenuGetFtcBuf() != 0) {
        TOTransImageHL(g_TOFonts[3].pixels, 0x3D00, SCE_GS_PSMT4, 0, 0, g_TOFonts[3].width, g_TOFonts[3].height);
    }
    TOTransImageHL(g_TOTextureImage, TO_VRAM_ASCII_FONT, SCE_GS_PSMT4, 0, 0, 0x80, 0x100);
    TOTransImageHL(g_TOIconTexAdrs, TO_VRAM_ICON, SCE_GS_PSMT4, 0, 0, 0x100, 0x80);
#ifdef FFX_MSG_EARLY
    TOTransImageHL(g_TOMenuTexAdrs, TO_VRAM_MENU, SCE_GS_PSMT8, 0, 0, 0x100, 0x100);
    TOTransImageHL(g_TOStrTexAdrs, TO_VRAM_STR, SCE_GS_PSMT4, 0, 0, 0x200, 0x80);
    TOTransImageHL(g_TOClutPackAdrs, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 0x40, 0x40);
#else
    TOTransImageHL(g_TOStrTexAdrs, TO_VRAM_STR, SCE_GS_PSMT4, 0, 0, 0x200, 0x80);
    if (TOGetSwapEnvExecFlag() == 0) {
        TOTransImageHL(g_TOMenuTexAdrs, TO_VRAM_MENU, SCE_GS_PSMT8, 0, 0, 0x100, 0x100);
        TOTransImageHL(g_TOClutPackAdrs, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 0x40, 0x40);
    }
#endif
}

void TOTransBtlMenuTexture(void)
{
    TOTransImageHL(TOGetBtlMenuTexAdrs(), TO_VRAM_BTL_MENU, SCE_GS_PSMT8, 0, 0, 0x100, 0x100);
}

#ifdef FFX_MSG_EARLY
void TOReadMessageFile(int id, void *buf, int unused)
#else
void TODVDFileRead(int group, int id, void *buf)
#endif
{
    SysVt *cd = GetCD();

#ifdef FFX_MSG_EARLY
    cd->selectGroup(0x12);
#else
    cd->selectGroup(group);
#endif
    cd->readFile(id, buf, 0, 0);
    cd->sync(0);
}

#ifdef FFX_MSG_EARLY
void *TOReadMessageFileAuto(int id, int option)
{
    SysVt *cd = GetCD();
    void *buf;
#if defined(FFX_TARGET_JP)
    enum { allocLine = 2302 };
#elif defined(FFX_TARGET_SEP28)
    enum { allocLine = 2308 };
#else
    enum { allocLine = 2306 };
#endif

    cd->selectGroup(0x12);
    buf = user_malloc(cd->fileSize(id), MEM_OWNER_TONI, g_TOMeswinSrcFileName, allocLine);
    if (!buf) {
        return 0;
    }
    TOReadMessageFile(id, buf, option);
    return buf;
}
#endif

#ifndef FFX_PARTIAL_EE
/* TOInitPadData clears both sets of button masks and their repeat timers together. */
PadBlock toPad PAL_DATA("menu_pad") = { 0 };
#endif
