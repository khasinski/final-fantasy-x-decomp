/* tu_130 0x17dc98-0x180618: low; ~yiImage (config/tu_map.tsv) */
/* Image manager of the map renderer: it reads TIM and TIM2 files, packs small pictures into 256 by 256 texture pages,
 * gives them GS memory and palettes, and uploads them. In the game only its first function runs: yiRender_init calls
 * it to set up the memory areas. Nothing calls the readers, the upload or the usage printout; the map loader takes
 * textures from the map file with their addresses already fixed. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_image.h"
#include "ffx/gs_image.h"
#include "ffx/gs_values.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"

/* YI tracks texture memory in 32-bit words. A GS base pointer counts
 * blocks of 64 words and a texture buffer width counts 64 pixels. */
enum {
    BP_SHIFT = 6, BP_WORDS = 1 << BP_SHIFT, TBW_PIXELS = 64,
    PAGE_SIDE = 256, PAGE_PIXELS = PAGE_SIDE * PAGE_SIDE,
    REGION0_END = 0xe0000, REGION1_BASE = 0xf0000, VRAM_END = 0x100000,
    HIGH_BYTE_END = 0xb8000 >> BP_SHIFT,
    RESERVE_SHIFT = 14, RESERVE_WORDS = 1 << RESERVE_SHIFT
};
enum { TIM2_MAGIC = 0x324d4954, TIM2_IMAGE_TYPE = 0x7f, TIM2_CLUT_TYPE = 0x1f };
enum { TIM_INDEX4, TIM_INDEX8, TIM_RGB16, TIM_RGB24 };
enum { IMAGE_TRANSPARENT = 1, IMAGE_ERROR = 2, IMAGE_UPLOADED = 0x10, IMAGE_HALF_WIDTH = 0x100 };

void yiImage_GSSInit(int reservedBlocks, int mode)
{
    switch (mode) {
    case 0:
        g_YiVramRegion2Start = g_YiVramRegion2Next = 0;
        g_YiVramRegion2Limit = 0x90000;
        g_YiVramRegion3Start = g_YiVramRegion3Next = g_YiVramRegion3Limit = 0;
        g_YiLastAreaStart = g_YiLastAreaNext = 0x90000;
        g_YiLastAreaEnd = 0x9C000;
        break;
    case 1:
        g_YiVramRegion2Start = g_YiVramRegion2Next = 0x1C000;
        g_YiVramRegion2Limit = 0xAC000;
        g_YiVramRegion3Start = g_YiVramRegion3Next = g_YiVramRegion3Limit = 0;
        g_YiLastAreaStart = g_YiLastAreaNext = 0xAC000;
        g_YiLastAreaEnd = 0xB8000;
        break;
    case 2:
        g_YiVramRegion2Start = g_YiVramRegion2Next = 0;
        g_YiVramRegion2Limit = 0x60000;
        g_YiVramRegion3Start = g_YiVramRegion3Next = 0x84000;
        g_YiVramRegion3Limit = 0xB4000;
        g_YiLastAreaStart = g_YiLastAreaNext = 0x60000;
        g_YiLastAreaEnd = 0x68000;
        break;
    }
    g_YiVramRegion0Start = g_YiVramRegion0Next = 0xBC000;
    g_YiVramRegion0Limit = REGION0_END - (reservedBlocks << RESERVE_SHIFT);
    g_YiVramRegion1Start = g_YiVramRegion1Next = REGION1_BASE;
    g_YiVramRegion1Limit = VRAM_END;
    g_YiPsmt4PageCache = 0xFFFFFFFF;
}

/* Indexed textures can overflow into the high byte of 32-bit pixels
 * in regions 2 and 3. Each word then holds one index or one nibble. */
u32 yiImage_AllocVram(u32 words, s32 fmt)
{
    s32 size = words;
    s32 blocks = (size + BP_WORDS - 1) / BP_WORDS;

    size = blocks << BP_SHIFT;
    if (g_YiVramRegion0Next + size <= g_YiVramRegion0Limit) {
        u32 r = g_YiVramRegion0Next;
        g_YiVramRegion0Next = r + size;
        return r >> BP_SHIFT;
    }
    if (g_YiVramRegion1Next + size <= g_YiVramRegion1Limit) {
        u32 r = g_YiVramRegion1Next;
        g_YiVramRegion1Next = r + size;
        return r >> BP_SHIFT;
    }
    switch (fmt) {
    case SCE_GS_PSMT4:
        size = blocks << (BP_SHIFT + 3);
        break;
    case SCE_GS_PSMT8:
        size = blocks << (BP_SHIFT + 2);
        break;
    default:
        return 0xFFFFFFFF;
    }
    if (g_YiVramRegion3Next + size <= g_YiVramRegion3Limit) {
        u32 r = g_YiVramRegion3Next;
        g_YiVramRegion3Next = r + size;
        return r >> BP_SHIFT;
    }
    if (g_YiVramRegion2Next + size <= g_YiVramRegion2Limit) {
        u32 r = g_YiVramRegion2Next;
        g_YiVramRegion2Next = r + size;
        return r >> BP_SHIFT;
    }
    return 0xFFFFFFFF;
}

s32 yiVramIsRegion1PartlyUsed(void) {
    if (g_YiVramRegion1Next != g_YiVramRegion1Limit && g_YiVramRegion1Next != REGION1_BASE) {
        return 1;
    }
    return 0;
}

void yiVramSetLimit(s32 reservedBlocks) {
    g_YiVramRegion0Limit = REGION0_END - (reservedBlocks << RESERVE_SHIFT);
}

extern u32 g_YiClutBase;
extern char g_YiImageMemUseTexMFmt[];
extern char g_YiImageMemUseTexLFmt[];
extern char g_YiImageMemUseTexULFmt[];
extern char g_YiImageMemUseTexUUFmt[];
extern char g_YiImageMemUseTexEFmt[];
extern char g_YiImageMemUseClutFmt[];

void yiImage_printusemem(YiRenderWork *ctx) {
    float total;
    float used;
    float ratio;

    total = (float)(u32)(g_YiVramRegion0Limit - g_YiVramRegion0Start);
    used = (float)(u32)(g_YiVramRegion0Next - g_YiVramRegion0Start);
    printf(g_YiImageMemUseTexMFmt, (used / total) * 100.0f, used / RESERVE_WORDS, total / RESERVE_WORDS);

    total = (float)(u32)(g_YiVramRegion1Limit - g_YiVramRegion1Start);
    used = (float)(u32)(g_YiVramRegion1Next - g_YiVramRegion1Start);
    printf(g_YiImageMemUseTexLFmt, (used / total) * 100.0f, used / RESERVE_WORDS, total / RESERVE_WORDS);

    if (g_YiVramRegion3Limit != g_YiVramRegion3Start) {
        total = (float)(u32)(g_YiVramRegion3Limit - g_YiVramRegion3Start);
        used = (float)(u32)(g_YiVramRegion3Next - g_YiVramRegion3Start);
        total *= 0.25f;
        used *= 0.25f;
        printf(g_YiImageMemUseTexULFmt, (used / total) * 100.0f, used / RESERVE_WORDS, total / RESERVE_WORDS);
    }

    total = (float)(u32)(g_YiVramRegion2Limit - g_YiVramRegion2Start);
    used = (float)(u32)(g_YiVramRegion2Next - g_YiVramRegion2Start);
    total *= 0.25f;
    used *= 0.25f;
    ratio = used / total;
    printf(g_YiImageMemUseTexUUFmt, ratio * 100.0f, used / RESERVE_WORDS, total / RESERVE_WORDS);

    if (g_YiLastAreaEnd != g_YiLastAreaStart) {
        total = (float)(u32)(g_YiLastAreaEnd - g_YiLastAreaStart);
        used = (float)(u32)(g_YiLastAreaNext - g_YiLastAreaStart);
        total *= 0.25f;
        used *= 0.25f;
        ratio = used / total;
        printf(g_YiImageMemUseTexEFmt, ratio * 100.0f, used / RESERVE_WORDS, total / RESERVE_WORDS);
    }

    switch (ctx->mode) {
    case 0:
    case 1:
        total = (float)(u32)(g_YiClutEnd - g_YiClutBase);
        used = (float)(u32)(g_YiClutNext - g_YiClutBase);
        total *= 0.25f;
        used *= 0.25f;
        ratio = used / total;
        break;
    case 2:
        used = (float)yiClutAlloc_get256idx();
        total = YI_PALETTE_COUNT;
        ratio = used / total;
        break;
    case 3:
        used = (float)yiClutAlloc_get256idx();
        total = YI_PALETTE_COUNT;
        ratio = used / total;
        break;
    case 4:
        used = (float)yiClutAlloc_get256idx();
        total = YI_PALETTE_COUNT;
        ratio = used / total;
        break;
    }
    printf(g_YiImageMemUseClutFmt, ratio * 100.0f, used, total);
}

s32 yiVramAlloc(s32 words) {
    u32 start = g_YiVramRegion0Next;
    u32 end = start + (((words + BP_WORDS - 1) / BP_WORDS) << BP_SHIFT);
    if (g_YiVramRegion0Limit >= end) {
        g_YiVramRegion0Next = end;
        return start >> BP_SHIFT;
    }
    return -1;
}

/* A pair of PSMT4 pages can share the high byte, HH first and HL second. */
int yiImageVramAlloc(YiTexturePage *r) {
    switch (r->psm) {
    case SCE_GS_PSMT4:
        if (g_YiPsmt4PageCache != 0xFFFFFFFFU) {
            r->bp = g_YiPsmt4PageCache;
            r->psm = SCE_GS_PSMT4HL;
            g_YiPsmt4PageCache = 0xFFFFFFFFU;
        } else {
            r->bp = yiImage_AllocVram(PAGE_PIXELS / 8, SCE_GS_PSMT4);
            if (r->bp < HIGH_BYTE_END) {
                r->psm = SCE_GS_PSMT4HH;
                g_YiPsmt4PageCache = r->bp;
            }
        }
        break;
    case SCE_GS_PSMT8:
        r->bp = yiImage_AllocVram(PAGE_PIXELS / 4, SCE_GS_PSMT8);
        if (r->bp < HIGH_BYTE_END) {
            r->psm = SCE_GS_PSMT8H;
        }
        break;
    case SCE_GS_PSMCT16:
        r->bp = yiImage_AllocVram(PAGE_PIXELS / 2, SCE_GS_PSMCT16);
        break;
    case SCE_GS_PSMCT32:
    case SCE_GS_PSMCT24:
        r->bp = yiImage_AllocVram(PAGE_PIXELS, SCE_GS_PSMCT32);
        break;
    }
    NO_RESULT;
}

extern u8 g_YiLastAreaPsmt4Flag;

/* The final area can hold a short page with a full row of 256 pixels. */
int yiImageTakeLastPage(YiTexturePage *page, YiImage *img) {
    u32 rows = (u32)(g_YiLastAreaEnd - g_YiLastAreaStart) / PAGE_SIDE;

    if (rows < img->h) {
        return 0;
    }
    if (g_YiLastAreaNext == g_YiLastAreaStart) {
        g_YiLastAreaPsmt4Flag = 0;
        switch (page->psm) {
        case SCE_GS_PSMT4:
            g_YiLastAreaPsmt4Flag = 1;
            page->psm = SCE_GS_PSMT4HH;
            break;
        case SCE_GS_PSMT8:
            page->psm = SCE_GS_PSMT8H;
            break;
        default:
            return 0;
        }
        page->h = rows;
        page->bp = (u32)g_YiLastAreaStart >> BP_SHIFT;
        g_YiLastAreaNext = g_YiLastAreaEnd;
    } else {
        if (g_YiLastAreaPsmt4Flag != 0) {
            switch (page->psm) {
            case SCE_GS_PSMT4:
                page->psm = SCE_GS_PSMT4HL;
                page->bp = (u32)g_YiLastAreaStart >> BP_SHIFT;
                page->h = rows;
                g_YiLastAreaPsmt4Flag = 0;
                return 1;
            }
        }
        return 0;
    }
    HOST_ONLY(return 1;) /* the caller tests $v0, which holds the page address: not zero */
}

void yiImage_SetClutRange(s32 start, s32 end) {
    g_YiClutBase = g_YiClutNext = start;
    g_YiClutEnd = end;
    g_YiClutCbp = 0;
    g_YiClutCsaCounter = 0;
}

/* Each 16-color palette occupies an 8x2 rectangle of a shared 16x16 CLUT. */
int yiImage_AllocUploadClut(YiRenderWork *ctx, YiImage *d, void *clut) {
    GsLoadImage upload;

    switch (d->psm) {
    case SCE_GS_PSMT4:
    case SCE_GS_PSMT4HL:
    case SCE_GS_PSMT4HH:
        d->csa = g_YiClutCsaCounter;
        if (d->csa == 0) {
            if (ctx->mode >= 2) {
                if (ctx->mode < 5) {
                    g_YiClutIndex = yiClutAlloc_get256idx();
                    g_YiClutCbp = yiClutAlloc_get256(ctx->mode);
                }
            } else {
                g_YiClutCbp = yiImage_GSmallocclut(YI_PALETTE_COLORS);
            }
        }
        d->cbp = g_YiClutCbp;
        d->clutIndex = g_YiClutIndex;
        if (ctx->mode >= 2) {
            if (ctx->mode < 5) {
                yiClutAlloc_copy16(ctx, clut, d->clutIndex, d->csa);
            }
        }
        sceGsSetDefLoadImage(&upload, d->cbp, 1, SCE_GS_PSMCT32, (d->csa & 1) << 3, (d->csa >> 1) << 1, 8, 2);
        g_YiClutCsaCounter++;
        if (g_YiClutCsaCounter >= 16) {
            g_YiClutCsaCounter = 0;
        }
        break;
    case SCE_GS_PSMT8:
    case SCE_GS_PSMT8H:
        if (ctx->mode < 2) {
            d->cbp = yiImage_GSmallocclut(YI_PALETTE_COLORS);
        } else if (ctx->mode < 5) {
            d->clutIndex = yiClutAlloc_get256idx();
            d->cbp = yiClutAlloc_get256(ctx->mode);
            yiClutAlloc_copy256(ctx, clut, d->clutIndex);
        }
        d->csa = 0;
        sceGsSetDefLoadImage(&upload, d->cbp, 1, SCE_GS_PSMCT32, 0, 0, 16, 16);
        break;
    default:
        return 0;
    }
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceGsExecLoadImage(&upload, clut);
    NO_RESULT;
}

u32 yiImage_GetClutNext(void) {
    return g_YiClutNext;
}

int yiImage_GSmallocclut(int colors) {
    u32 p = g_YiClutNext;

    g_YiClutNext = p + ((u32)(colors + BP_WORDS - 1) >> BP_SHIFT);
    if (g_YiClutNext > g_YiClutEnd) {
        yiAssert(0, g_YiImageGsMallocImageAssertName, g_YiImageClutOverflowMsg);
    } else {
        return p;
    }
    HOST_ONLY(return p;) /* not set in the original */
}

void yiImage_ResetEntry(YiImage *o) {
    o->flags = 0;
    o->w114 = 0;
    o->referenceCount = 0;
    o->name[0] = g_YiImageEmptyName;
    o->next = 0;
    o->texData = 0;
    o->w174 = 0;
    o->fadeIndex = 0xFFFFFFFF;
}

int yiLog2Ceil16(int mask) {
    int first = -1;
    int i;

    for (i = 0; i < 16; i++) {
        if ((mask >> i) & 1) {
            if (first != -1) {
                first = i + 1;
            } else {
                first = i;
            }
        }
    }
    return first;
}

int yiIsPow2(int mask) {
    int first = -1;
    int i;

    for (i = 0; i < 16; i++) {
        if ((mask >> i) & 1) {
            if (first != -1) {
                return 0;
            }
            first = i;
        }
    }
    return 1;
}

int yiImage_SizeToRegionMask(int pixels) {
    return pixels - 1;
}

int yiImage_WidthToTbw(int width) {
    int tbw = width / TBW_PIXELS;

    if (tbw <= 0) {
        tbw = 1;
    }
    return tbw;
}

void yiImage_BuildTexRegs(YiRenderWork *s, YiImage *img)
{
    enum { REGION_CLAMP = 2, REGION_REPEAT = 3 };

    if (img->psm == SCE_GS_PSMT4 || img->psm == SCE_GS_PSMT4HH || img->psm == SCE_GS_PSMT4HL) {
        /* First load all 256 colors as PSMT8, then select the 16-color bank. */
        img->tex0 = SCE_GS_SET_TEX0(img->bp, img->tbw, SCE_GS_PSMT8,
                                   yiLog2Ceil16(s->res[img->res].w), yiLog2Ceil16(s->res[img->res].h),
                                   1, 0, img->cbp, SCE_GS_PSMCT32, 0, 0, 3);
        img->tex0Indexed = SCE_GS_SET_TEX0(img->bp, img->tbw, img->psm,
                                          yiLog2Ceil16(s->res[img->res].w), yiLog2Ceil16(s->res[img->res].h),
                                          1, 0, img->cbp, SCE_GS_PSMCT32, 0, img->csa, 0);
    } else {
        img->tex0 = SCE_GS_SET_TEX0(img->bp, img->tbw, img->psm,
                                   yiLog2Ceil16(s->res[img->res].w), yiLog2Ceil16(s->res[img->res].h),
                                   1, 0, img->cbp, SCE_GS_PSMCT32, 0, 0, 3);
    }
    img->regionRepeat = SCE_GS_SET_CLAMP(REGION_REPEAT, REGION_REPEAT,
                                         yiImage_SizeToRegionMask(img->w), (u32)img->x,
                                         yiImage_SizeToRegionMask(img->h), (u32)img->y);
    img->regionClamp = SCE_GS_SET_CLAMP(REGION_CLAMP, REGION_CLAMP, (u32)img->x, img->x + img->w - 1,
                                        (u32)img->y, img->y + img->h - 1);
}

/* Try occupied pages with a compatible pixel format before allocating one. */
int yiImageRman_entry(YiRenderWork *s, YiImage *img) {
    u32 i;
    u32 psm;
    int size;
    YiImage *p;

    for (i = 0; i < s->texturePageCount; i++) {
        if (!(s->res[i].used & 2)) {
            psm = s->res[i].psm;
            if (psm == SCE_GS_PSMT4HL || psm == SCE_GS_PSMT4HH) {
                psm = SCE_GS_PSMT4;
            }
            if (psm == SCE_GS_PSMT8H) {
                psm = SCE_GS_PSMT8;
            }
            if (psm == img->psm && yiImageRman_serch(s, &s->res[i], img)) {
                break;
            }
        }
    }
    if (i < s->texturePageCount) {
        for (p = s->res[i].list; p->next != 0; p = p->next) {
        }
        p->next = img;
        img->bp = s->res[i].bp;
        img->tbw = s->res[i].tbw;
        img->psm = s->res[i].psm;
        img->res = i;
        return 1;
    }
    s->res[s->texturePageCount].used = 1;
    s->res[s->texturePageCount].psm = img->psm;
    s->res[s->texturePageCount].tbw = PAGE_SIDE / TBW_PIXELS;
    s->res[s->texturePageCount].w18 = 0;
    s->res[s->texturePageCount].list = 0;
    s->res[s->texturePageCount].w = PAGE_SIDE;
    s->res[s->texturePageCount].h = PAGE_SIDE;
    s->res[s->texturePageCount].list = img;
    switch (s->res[s->texturePageCount].psm) {
    default:
        yiAssert(0, g_YiImageRmanEntryAssertName, g_YiImageRmanColorModeMsg);
        return 0;
    case SCE_GS_PSMCT32: /* size is never used; it keeps one table entry per mode */
        size = PAGE_PIXELS * 4;
        break;
    case SCE_GS_PSMCT24:
        size = PAGE_PIXELS * 3;
        break;
    case SCE_GS_PSMCT16:
        size = PAGE_PIXELS * 2;
        break;
    case SCE_GS_PSMT8:
        size = PAGE_PIXELS;
        break;
    case SCE_GS_PSMT4:
        size = PAGE_PIXELS / 2;
        break;
    }
    yiImageVramAlloc(&s->res[s->texturePageCount]);
    if (s->res[s->texturePageCount].bp == -1 && !yiImageTakeLastPage(&s->res[s->texturePageCount], img)) {
        yiImage_dumpall(s);
        yiAssert(0, g_YiImageRmanEntryAssertName, g_YiImageGsMemOverflowFmt, img->w, img->h, img->name);
    }
    img->bp = s->res[s->texturePageCount].bp;
    img->tbw = s->res[s->texturePageCount].tbw;
    img->psm = s->res[s->texturePageCount].psm;
    img->y = 0;
    img->x = 0;
    img->res = s->texturePageCount;
    s->texturePageCount++;
    return 1;
}

int yiPow2Ceil(int a) {
    int i;

    for (i = 0; i < 16; i++) {
        if ((1 << i) >= a) {
            return 1 << i;
        }
    }
    return 0;
}

/* Allocate an exclusive power-of-two page for a buffer-aligned image. */
int yiImageRman_foecrentry(YiRenderWork *s, YiImage *img) {
    int w;
    int h;
    int size;

    if (img->w < TBW_PIXELS || (img->w & (TBW_PIXELS - 1))) {
        return -1;
    }
    s->res[s->texturePageCount].used = 1;
    s->res[s->texturePageCount].psm = img->psm;
    s->res[s->texturePageCount].tbw = yiPow2Ceil(img->w) / TBW_PIXELS;
    s->res[s->texturePageCount].w18 = 0;
    s->res[s->texturePageCount].list = 0;
    w = s->res[s->texturePageCount].w = yiPow2Ceil(img->w);
    h = s->res[s->texturePageCount].h = yiPow2Ceil(img->h);
    s->res[s->texturePageCount].list = img;
    switch (s->res[s->texturePageCount].psm) {
    case SCE_GS_PSMT4:
        size = w * h / 8;
        break;
    case SCE_GS_PSMT8:
        size = w * h / 4;
        break;
    case SCE_GS_PSMCT16:
        size = w * h / 2;
        break;
    case SCE_GS_PSMCT32:
    case SCE_GS_PSMCT24:
        size = w * h;
        break;
    default:
        yiAssert(0, g_YiImageRmanEntryAssertName, g_YiImageRmanColorModeMsg);
        return 0;
    }
    s->res[s->texturePageCount].bp = yiImage_AllocVram(size, s->res[s->texturePageCount].psm);
    if (s->res[s->texturePageCount].bp == -1) {
        yiImage_dumpall(s);
        yiAssert(0, g_YiImageRmanEntryAssertName, g_YiImageGsMemOverflowMsg);
    }
    img->bp = s->res[s->texturePageCount].bp;
    img->tbw = s->res[s->texturePageCount].tbw;
    img->psm = s->res[s->texturePageCount].psm;
    img->y = 0;
    img->x = 0;
    img->res = s->texturePageCount;
    s->texturePageCount++;
    return 1;
}

int yiImageRectFree(YiTexturePage *r, YiImage *list, YiImage *img) {
    int x0 = img->x;
    int y0 = img->y;
    int x1 = x0 + img->w - 1;
    int y1 = y0 + img->h - 1;
    YiImage *p;

    if (x1 >= r->w || y1 >= r->h) {
        return 0;
    }
    if (x0 < 0 || y0 < 0) {
        return 0;
    }
    if (yiIsPow2(img->w) && (u32)img->x % img->w) {
        return 0;
    }
    if (yiIsPow2(img->h) && (u32)img->y % img->h) {
        return 0;
    }
    for (p = list; p != 0; p = p->next) {
        int px0, py0, px1, py1;

        if (p == img) {
            continue;
        }
        px0 = p->x;
        py0 = p->y;
        px1 = px0 + p->w - 1;
        py1 = py0 + p->h - 1;
        if ((x0 >= px0 && x0 <= px1) || (x1 >= px0 && x1 <= px1) || (px0 >= x0 && px0 <= x1) || (px1 >= x0 && px1 <= x1)) {
            if ((y0 >= py0 && y0 <= py1) || (y1 >= py0 && y1 <= py1) || (py0 >= y0 && py0 <= y1) || (py1 >= y0 && py1 <= y1)) {
                break;
            }
        }
    }
    return p == 0;
}

/* Check each neighbor's four edges, then both bottom corners of the page. */
int yiImageRman_serch(YiRenderWork *s, YiTexturePage *r, YiImage *img) {
    YiImage *p;

    for (p = r->list; p != 0; p = p->next) {
        img->x = p->x + p->w;
        img->y = p->y;
        if (yiImageRectFree(r, r->list, img)) {
            return 1;
        }
        img->x = p->x;
        img->y = p->y + p->h;
        if (yiImageRectFree(r, r->list, img)) {
            return 1;
        }
        img->x = p->x - img->w;
        img->y = p->y;
        if (yiImageRectFree(r, r->list, img)) {
            return 1;
        }
        img->x = p->x;
        img->y = p->y - img->h;
        if (yiImageRectFree(r, r->list, img)) {
            return 1;
        }
    }
    img->x = 0;
    img->y = r->h - img->h;
    if (yiImageRectFree(r, r->list, img)) {
        return 1;
    }
    img->x = r->w - img->w;
    img->y = r->h - img->h;
    return yiImageRectFree(r, r->list, img) != 0;
}

int yiImage_dumpall(YiRenderWork *s) {
    u32 i;
    int k;
    YiImage *img;
    u32 used;
    u32 total;

    for (i = 0; i < s->texturePageCount; i++) {
        for (k = 0; g_YiPsmNameTable[k].name != 0; k++) {
            if (s->res[i].psm == g_YiPsmNameTable[k].psm) {
                break;
            }
        }
        printf(g_YiImageDumpModeFmt, g_YiPsmNameTable[k].name, s->res[i].bp << BP_SHIFT);
        used = 0;
        for (img = s->res[i].list; img != 0; img = img->next) {
            printf(g_YiImageDumpNameFmt, img->name);
            printf(g_YiImageDumpRectFmt, img->x, img->y, img->w, img->h);
            printf(g_YiImageDumpClutFmt, img->cbp << BP_SHIFT, img->csa);
            used += img->w * img->h;
        }
        total = s->res[i].w * s->res[i].h;
        {
            float pct = (float)used / (float)total;
            printf(g_YiImageDumpTotalFmt, (double)(pct * 100.0f));
        }
    }
    NO_RESULT;
}

extern char g_YiImageHostPathFmt[];
extern char g_YiImageLoadTimAssertName[];
extern char g_YiImageFileMissingFmt[];
extern char g_YiImageLoadTim2AssertNameA[];
extern char g_YiImageTim2InvalidParamMsg[];
extern char g_YiImageLoadTim2AssertNameB[];
extern char g_YiImageTim2ClutModeMsg[];
extern char g_YiImageTim2ClutModeFmt[];
extern u32 g_YiTim2ImagePsmTable[];
extern u32 g_YiTim2ClutPsmTable[];
void *yiMalloc(int size);

u32 yiImage_readonlyTIM2(void *unused, char *name, YiImage *img)
{
    Tim2Img tim;
    char path[0x560];
    int fd;
    u8 *clut;
    int i;

    yiImage_ResetEntry(img);
    sprintf(path, g_YiImageHostPathFmt, name);
    fd = sceOpen(path, 1);
    if (fd < 0) {
        img->flags |= IMAGE_ERROR;
        yiAssert(0, g_YiImageLoadTimAssertName, g_YiImageFileMissingFmt, path);
        return 0xFFFFFFFFU;
    }
    sceRead(fd, &tim.fileHdr, sizeof(tim.fileHdr));
    if (tim.fileHdr.pictureCount != 0) {
        sceRead(fd, &tim.pic, sizeof(tim.pic));
        if (tim.pic.headerSize != sizeof(tim.pic)) {
            yiAssert(0, g_YiImageLoadTim2AssertNameA, g_YiImageTim2InvalidParamMsg);
        }
        img->texData = yiMalloc(tim.pic.imageSize);
        if (tim.pic.imageSize != 0) {
            sceRead(fd, img->texData, tim.pic.imageSize);
        }
        {
            /* Direct indexing exchanges the table and image width registers
             * and changes the following CLUT test. */
            register u32 *psmTbl __asm__("$4") = g_YiTim2ImagePsmTable;

            img->w = tim.pic.width;
            img->h = tim.pic.height;
            img->psm = psmTbl[tim.pic.imageType & TIM2_IMAGE_TYPE];
        }
        if ((tim.pic.clutType & TIM2_CLUT_TYPE) != 0) {
            img->clutFlag = 1;
            img->clutPsm = g_YiTim2ClutPsmTable[tim.pic.clutType & TIM2_CLUT_TYPE];
            if (tim.pic.clutSize != 0) {
                img->clutData = yiMalloc(tim.pic.clutSize);
                clut = img->clutData;
                sceRead(fd, clut, tim.pic.clutSize);
            }
            if (img->clutPsm != SCE_GS_PSMCT32) {
                img->flags |= IMAGE_ERROR;
                yiAssert(0, g_YiImageLoadTim2AssertNameB, g_YiImageTim2ClutModeMsg);
            }
            switch (img->psm) {
            case SCE_GS_PSMT4:
                for (i = 0; i < 16; i++) {
                    if (clut[i * 4 + 3] == 0) {
                        img->flags |= IMAGE_TRANSPARENT;
                        break;
                    }
                }
                break;
            case SCE_GS_PSMT8:
                for (i = 0; i < YI_PALETTE_COLORS; i++) {
                    if (clut[i * 4 + 3] == 0) {
                        img->flags |= IMAGE_TRANSPARENT;
                        break;
                    }
                }
                break;
            default:
                yiAssert(0, g_YiImageLoadTim2AssertNameB, g_YiImageTim2ClutModeFmt, img->psm, tim.pic.clutType);
                return 0xFFFFFFFFU;
            }
        }
    }
    sceClose(fd);
    return 0;
}

typedef struct {
    u16 r : 5;
    u16 g : 5;
    u16 b : 5;
    u16 a : 1;
} YiTimColor;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} YiTimRgba;

/* The reader extracts the color mode and CLUT flag from a single
 * doubleword load. Reading the flags as a separate word loses that load. */
typedef struct {
    u32 magic;
    u32 colorMode : 3;
    u32 hasClut : 1;
    u32 reserved : 28;
} YiTimHdr;

extern YiTimRgba g_YiTimClutWork[YI_PALETTE_COLORS];
extern char g_YiImageLoadTim1AssertName[];
extern char g_YiImageTim1ColorModeMsg[];

u32 yiImage_ReadTim1File(void *unused, char *name, YiImage *img)
{
    YiTimHdr hdr;
    ChrTimBlock clutHdr;
    ChrTimBlock imgHdr;
    char path[0x100];
    YiTimColor clutBuf[YI_PALETTE_COLORS];
    YiTimRgba tmp[8];
    int fd;
    int clutSize HOST_ONLY(= 0); /* not set in the original when the file has no palette */
    int allocSize;
    int imgSize;
    int i;
    int j;

    yiImage_ResetEntry(img);
    sprintf(path, g_YiImageHostPathFmt, name);
    fd = sceOpen(path, 1);
    if (fd < 0) {
        img->flags |= IMAGE_ERROR;
        yiAssert(0, g_YiImageLoadTimAssertName, g_YiImageFileMissingFmt, path);
        return 0xFFFFFFFFU;
    }
    sceRead(fd, &hdr, sizeof(hdr));
    if (hdr.magic == TIM2_MAGIC) {
        sceClose(fd);
        return 0xFFFFFFFFU;
    }
    if (hdr.hasClut == 1) {
        sceRead(fd, &clutHdr, sizeof(clutHdr));
        FlushCache(0);
        clutSize = clutHdr.bytes - sizeof(clutHdr);
        sceRead(fd, clutBuf, clutSize);
        FlushCache(0);
        for (i = 0; i < clutSize / 2; i++) {
            g_YiTimClutWork[i].r = clutBuf[i].r << 3;
            g_YiTimClutWork[i].g = clutBuf[i].g << 3;
            g_YiTimClutWork[i].b = clutBuf[i].b << 3;
            if (clutBuf[i].a == 1) {
                g_YiTimClutWork[i].a = 0;
                img->flags |= IMAGE_TRANSPARENT;
            } else {
                g_YiTimClutWork[i].a = 0x80;
            }
        }
        /* Swap the two middle groups of eight colors in each 32-color GS block. */
        for (i = 0; i < clutSize / 64; i++) {
            for (j = 0; j < 8; j++) {
                tmp[j] = g_YiTimClutWork[i * 32 + 8 + j];
            }
            for (j = 0; j < 8; j++) {
                g_YiTimClutWork[i * 32 + 8 + j] = g_YiTimClutWork[i * 32 + 16 + j];
            }
            for (j = 0; j < 8; j++) {
                g_YiTimClutWork[i * 32 + 16 + j] = tmp[j];
            }
        }
    }
    allocSize = clutSize * 2;
    img->clutData = yiMalloc(allocSize);
    memcpy(img->clutData, g_YiTimClutWork, allocSize);
    sceRead(fd, &imgHdr, sizeof(imgHdr));
    imgSize = imgHdr.bytes - sizeof(imgHdr);
    img->texData = yiMalloc(imgSize);
    sceRead(fd, img->texData, imgSize);
    sceClose(fd);
    /* A TIM scanline is measured in 16-bit words. */
    img->w = (u16)imgHdr.rect.widthWords;
    img->h = imgHdr.rect.height;
    switch (hdr.colorMode) {
    case TIM_INDEX4:
        img->psm = SCE_GS_PSMT4;
        img->w *= 4;
        break;
    case TIM_INDEX8:
        img->psm = SCE_GS_PSMT8;
        img->w *= 2;
        break;
    case TIM_RGB16:
        img->psm = SCE_GS_PSMCT16;
        break;
    case TIM_RGB24:
        img->psm = SCE_GS_PSMCT24;
        img->w = (img->w / 3) * 2;
        break;
    default:
        yiAssert(0, g_YiImageLoadTim1AssertName, g_YiImageTim1ColorModeMsg);
        break;
    }
    return 0;
}

extern char g_YiImageReadTim2AssertName[];
extern char g_YiImageAllocErrorMsg[];

/* Reads no file: uploads an image that is already in memory, and its CLUT, into a shared GS page. */
int yiImage_readonlyTIM1(YiRenderWork *s, YiImage *img)
{
    GsLoadImage upload;

    if (!yiImageRman_entry(s, img)) {
        img->flags |= IMAGE_ERROR;
        yiAssert(0, g_YiImageReadTim2AssertName, g_YiImageAllocErrorMsg);
        return -1;
    }
    sceGsSetDefLoadImage(&upload, img->bp, img->tbw, img->psm, img->x, img->y, img->w, img->h);
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceGsExecLoadImage(&upload, img->texData);
    yiImage_AllocUploadClut(s, img, img->clutData);
    sceGsSyncPath(0, 0);
    yiImage_BuildTexRegs(s, img);
    img->flags |= IMAGE_UPLOADED;
    return 0;
}

int yiImage_Upload(YiRenderWork *s, YiImage *img)
{
    GsLoadImage upload;

    if (!yiImageRman_foecrentry(s, img)) {
        img->flags |= IMAGE_ERROR;
        yiAssert(0, g_YiImageReadTim2AssertName, g_YiImageAllocErrorMsg);
        return -1;
    }
    sceGsSetDefLoadImage(&upload, img->bp, img->tbw, img->psm, img->x, img->y, img->w, img->h);
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceGsExecLoadImage(&upload, img->texData);
    yiImage_AllocUploadClut(s, img, img->clutData);
    yiImage_BuildTexRegs(s, img);
    img->flags |= IMAGE_UPLOADED;
    return 0;
}

int yiImage_DuplicatePixelPairs(YiRenderWork *s, YiImage *img)
{
    u8 *p;
    u32 x;
    u32 y;

    switch (img->psm) {
    case SCE_GS_PSMCT32:
        break;
    case SCE_GS_PSMT4:
        p = img->texData;
        for (y = 0; y < img->h; y++) {
            for (x = 0; x < img->w / 2; x++, p++) {
                *p = (*p << 4) | (*p & 0xF);
            }
        }
        break;
    case SCE_GS_PSMT8:
        p = img->texData;
        for (y = 0; y < img->h; y++) {
            for (x = 0; x < img->w / 2; x++, p += 2) {
                p[1] = p[0];
            }
        }
        break;
    }
    NO_RESULT;
}

void func_00180370(void)
{
}

void *yiMalloc(int size);

void yiImage_PackHalfWidth(YiRenderWork *s, YiImage *img)
{
    u8 *p;
    u8 *dst;
    u8 *buf;
    int size;
    u32 x;
    u32 y;

    size = img->h * img->w;
    switch (img->psm) {
    case SCE_GS_PSMCT32:
        return;
    case SCE_GS_PSMT4:
        buf = yiMalloc(size / 4);
        dst = buf;
        p = img->texData;
        for (y = 0; y < img->h; y++) {
            for (x = 0; x < img->w / 4; x++, dst++) {
                u8 c0 = *p++ & 0xF;
                u8 c1 = *p++ & 0xF;
                *dst = c0 | (c1 << 4);
            }
        }
        break;
    case SCE_GS_PSMT8:
        buf = yiMalloc(size / 2);
        dst = buf;
        p = img->texData;
        for (y = 0; y < img->h; y++) {
            for (x = 0; x < img->w / 2; x++, p += 2, dst++) {
                *dst = *p;
            }
        }
        break;
    default:
        return;
    }
    yiFree(img->texData);
    img->texData = buf;
    img->w /= 2;
    img->flags |= IMAGE_HALF_WIDTH;
}

void func_00180520(void)
{
}

int yiImage_UploadByRefCount(YiRenderWork *s)
{
    u32 i;
    u32 j;
    u32 max_val;
    u32 best_idx;

    for (i = 0; i < s->imageCount; i++) {
        max_val = 0;
        for (j = 0; j < s->imageCount; j++) {
            if (!(s->images[j].flags & IMAGE_UPLOADED)) {
                if (max_val < s->images[j].referenceCount) {
                    max_val = s->images[j].referenceCount;
                    best_idx = j;
                }
            }
        }
        if (max_val == 0) {
            break;
        }
        yiImage_readonlyTIM1(s, &s->images[best_idx]);
    }
    NO_RESULT;
}

#ifndef FFX_PARTIAL_EE
/* TIM2 type zero means no data. Palette types share the direct color
 * entries with image types, which also include the two indexed formats. */
u32 g_YiTim2ClutPsmTable[] PAL_DATA("yi_tim2_clut") = {
    0, SCE_GS_PSMCT16, SCE_GS_PSMCT24, SCE_GS_PSMCT32
};
u32 g_YiTim2ImagePsmTable[] PAL_DATA("yi_tim2_image") = {
    0, SCE_GS_PSMCT16, SCE_GS_PSMCT24, SCE_GS_PSMCT32, SCE_GS_PSMT4, SCE_GS_PSMT8
};

/* yiImage_dumpall stops at the null name. Keep the names in their
 * original read-only string slots. */
extern char g_YiPsmNameCT32[], g_YiPsmNameCT24[], g_YiPsmNameCT16[], g_YiPsmNameCT16S[];
extern char g_YiPsmNameT8[], g_YiPsmNameT4[], g_YiPsmNameT8H[], g_YiPsmNameT4HL[], g_YiPsmNameT4HH[];
extern char g_YiPsmNameZ32[], g_YiPsmNameZ24[], g_YiPsmNameZ16[], g_YiPsmNameZ16S[];
YiPsmName g_YiPsmNameTable[] PAL_DATA("yi_psm_names") = {
    { g_YiPsmNameCT32, SCE_GS_PSMCT32 },
    { g_YiPsmNameCT24, SCE_GS_PSMCT24 },
    { g_YiPsmNameCT16, SCE_GS_PSMCT16 },
    { g_YiPsmNameCT16S, SCE_GS_PSMCT16S },
    { g_YiPsmNameT8, SCE_GS_PSMT8 },
    { g_YiPsmNameT4, SCE_GS_PSMT4 },
    { g_YiPsmNameT8H, SCE_GS_PSMT8H },
    { g_YiPsmNameT4HL, SCE_GS_PSMT4HL },
    { g_YiPsmNameT4HH, SCE_GS_PSMT4HH },
    { g_YiPsmNameZ32, SCE_GS_PSMZ32 },
    { g_YiPsmNameZ24, SCE_GS_PSMZ24 },
    { g_YiPsmNameZ16, SCE_GS_PSMZ16 },
    { g_YiPsmNameZ16S, SCE_GS_PSMZ16S },
    { 0, 0xff }
};
#endif
