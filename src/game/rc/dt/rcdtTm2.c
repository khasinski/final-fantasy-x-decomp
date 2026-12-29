/* tu_168 0x19f190-0x19fc00: medium; rcdtTm2 (config/tu_map.tsv) */
/* Loader for TIM2 pictures with 4-bit or 8-bit pixels: reads the file, converts the palette's alpha to the PS2 range,
 * and sends the picture, a part of it or the palette to GS memory. Two more functions find the rectangle that holds
 * the pixels of black palette colors or the visible pixels. The game does not use it: only rcDummyLinkRefs in
 * rcLink.c refers to it. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"

enum {
    TIM2_INDEX4 = 4,
    TIM2_INDEX8 = 5,
    LOAD_IMAGE_BYTES = 0x60,
    CLUT_WIDTH = 16,
    CLUT_COLORS = CLUT_WIDTH * CLUT_WIDTH,
    RGB_MASK = 0x00FFFFFF,
    ALPHA_SHIFT = 24,
    TIM2_OPAQUE = 255,
    GS_OPAQUE = 128
};

Tim2Img *rcdtTm2New(void) {
    Tim2Img *p = _rcAlloc(sizeof(Tim2Img), g_RcdtTm2SrcName, 27);

    rcdtTm2Init(p);
    return p;
}

void rcdtTm2Delete(Tim2Img *p) {
    rcdtTm2Fini(p);
    _rcFree(p);
}

void rcdtTm2Init(Tim2Img *p) {
    memset(p, 0, sizeof(*p));
}

void rcdtTm2Fini(Tim2Img *o) {
    if (o->image != 0) {
        _rcFree(o->image);
        o->image = 0;
    }
    if (o->clut != 0) {
        _rcFree(o->clut);
        o->clut = 0;
    }
}

int rcdtTm2LoadEx(Tim2Img *t, char *file, int swizzle) {
    RcdtChunk *blk;
    RcdtParse *rd;
    Tim2Pic *pic = &t->pic;
    int size;
    int ofs;
    int w;
    int h;

    blk = rcdtChunkNew();
    if (rcdtChunkLoadFromFile(blk, file) == 0) {
        if (blk != 0) {
            rcdtChunkDelete(blk);
        }
        rcPrint(g_RcdtTm2ErrorFmt, g_RcdtTm2SrcName, 63);
        rcPrint(g_RcdtTm2NotFoundMsg);
        return 0;
    }
    rcdtTm2Fini(t);
    rd = rcdtParseNew();
    rcdtParseSet(rd, blk);
    rcdtParseGetBin(rd, &t->fileHdr, sizeof(t->fileHdr));
    rcdtParseGetBin(rd, pic, sizeof(*pic));
    t->texType = rcdtTm2GetPsm(pic);
    w = pic->width;
    h = pic->height;
    switch (pic->imageType) {
    case TIM2_INDEX4:
        size = w * h / 2;
        break;
    case TIM2_INDEX8:
        size = w * h;
        break;
    default:
        rcPrint(g_RcdtTm2ErrorFmt, g_RcdtTm2SrcName, 88);
        rcPrint(g_RcdtTm2ImageTypeErrorMsg);
        return 0;
    }
    ofs = pic->headerSize + sizeof(t->fileHdr);
    rcdtParseSetPos(rd, ofs);
    t->image = _rcAlloc(size, g_RcdtTm2SrcName, 94);
    rcdtParseGetBin(rd, t->image, size);
    rcdtParseSetPos(rd, ofs + pic->imageSize);
    t->clut = _rcAlloc(pic->clutSize, g_RcdtTm2SrcName, 99);
    rcdtParseGetBin(rd, t->clut, pic->clutSize);
    if (swizzle != 0) {
        rcdtTm2ClutAlphaToPs2(t->clut);
    }
    if (rd != 0) {
        rcdtParseDelete(rd);
    }
    if (blk != 0) {
        rcdtChunkDelete(blk);
    }
    return 1;
}

int rcdtTm2Load(Tim2Img *o, char *file) {
    return rcdtTm2LoadEx(o, file, 1);
}

int rcdtTm2LoadEff(Tim2Img *o, char *file) {
    return rcdtTm2LoadEx(o, file, 0);
}

/* sends the whole image to GS memory at bp */
void rcdtTm2SendImage(Tim2Img *t, int bp, int bw) {
    Tim2Pic *pic = &t->pic;
    u8 li[LOAD_IMAGE_BYTES];

    sceGsSetDefLoadImage(li, bp, bw, t->texType, 0, 0, pic->width, pic->height);
    FlushCache(0);
    sceGsExecLoadImage(li, t->image);
    sceGsSyncPath(0, 0);
}

/* sends the w x h block at (x, y) of the image to GS memory at bp, position (dx, dy) */
void rcdtTm2SendRect(Tim2Img *t, int bp, int bw, int x, int y, int w, int h, int dx, int dy) {
    u8 li[LOAD_IMAGE_BYTES];
    int bw8 = (w + 7) & ~7;
    int bh2 = (h + 1) & ~1;
    u8 *buf;

    buf = _rcCalloc(1, bw8 * bh2, g_RcdtTm2SrcName, 162);
    rcdtTm2CopyRect(t, buf, x, y, w, h);
    sceGsSetDefLoadImage(li, bp, bw, t->texType, dx, dy, bw8, bh2);
    FlushCache(0);
    sceGsExecLoadImage(li, buf);
    sceGsSyncPath(0, 0);
    _rcFree(buf);
}

void rcdtTm2CopyRect(Tim2Img *t, u8 *dst, int x, int y, int w, int h) {
    Tim2Pic *pic = &t->pic;
    int bw8 = (w + 7) & ~7;
    u8 *src = (u8 *)t->image + (y * pic->width + x);
    int i;

    for (i = 0; i < h; i++) {
        memcpy(dst, src, w);
        dst += bw8;
        src += pic->width;
    }
}

typedef struct {
    u32 c[8];
} Tim2Clut8;

/* The GS takes a 16 by 16 palette. For a four-bit image, put the two
 * groups of eight colors at the start of consecutive rows. */
void rcdtTm2SendClut(Tim2Img *t, int bp) {
    u8 li[LOAD_IMAGE_BYTES];
    Tim2Clut8 rows[CLUT_WIDTH][2];
    Tim2Pic *pic = &t->pic;

    if (pic->clutColors == CLUT_COLORS) {
        sceGsSetDefLoadImage(li, bp, 1, SCE_GS_PSMCT32, 0, 0, CLUT_WIDTH, pic->clutColors / CLUT_WIDTH);
        FlushCache(0);
        sceGsExecLoadImage(li, t->clut);
        sceGsSyncPath(0, 0);
    } else if (pic->clutColors == 16) {
        Tim2Clut8 *palette;
        memset(rows, 0, sizeof(rows));
        palette = t->clut;
        rows[0][0] = palette[0];
        rows[1][0] = palette[1];
        sceGsSetDefLoadImage(li, bp, 1, SCE_GS_PSMCT32, 0, 0, CLUT_WIDTH, CLUT_WIDTH);
        FlushCache(0);
        sceGsExecLoadImage(li, rows);
        sceGsSyncPath(0, 0);
    }
}

void rcdtTm2KeyBounds(Tim2Img *t, int *px, int *py, int *pw, int *ph)
{
    int tbl[CLUT_COLORS];
    u32 *clut = t->clut;
    Tim2Pic *pic;
    u8 *image;
    u8 *src;
    int x;
    int y;
    int minx;
    int maxx;
    int miny;
    int maxy;

    memset(tbl, 0, sizeof(tbl));
    for (y = 0; y < CLUT_COLORS; y++) {
        if ((clut[y] & RGB_MASK) == 0) {
            tbl[y] = 1;
        }
    }
    pic = &t->pic;
    image = t->image;
    src = image;
    minx = pic->width - 1;
    maxx = 0;
    miny = pic->height - 1;
    maxy = 0;
    for (y = 0; y < pic->height; y++) {
        for (x = 0; x < pic->width; x++) {
            if (tbl[*src] != 0) {
                if (x < minx) {
                    minx = x;
                }
                if (x > maxx) {
                    maxx = x;
                }
                if (y < miny) {
                    miny = y;
                }
                if (y > maxy) {
                    maxy = y;
                }
            }
            src++;
        }
    }
    {
        int sw = maxx - minx + 1;
        int sh = maxy - miny + 1;
        *px = minx;
        *py = miny;
        *pw = sw;
        *ph = sh;
    }
}

void rcdtTm2OpaqueBounds(Tim2Img *t, int *px, int *py, int *pw, int *ph)
{
    int tbl[CLUT_COLORS];
    u32 *clut = t->clut;
    Tim2Pic *pic;
    u8 *image;
    u8 *src;
    int x;
    int y;
    int minx;
    int maxx;
    int miny;
    int maxy;
    int sx;
    int sw;
    int sh;

    memset(tbl, 0, sizeof(tbl));
    for (y = 0; y < CLUT_COLORS; y++) {
        if (clut[y] & ~RGB_MASK) {
            tbl[y] = 1;
        }
    }
    pic = &t->pic;
    image = t->image;
    src = image;
    minx = pic->width - 1;
    maxx = 0;
    miny = pic->height - 1;
    maxy = 0;
    for (y = 0; y < pic->height; y++) {
        for (x = 0; x < pic->width; x++) {
            if (tbl[*src] != 0) {
                if (x < minx) {
                    minx = x;
                }
                if (x > maxx) {
                    maxx = x;
                }
                if (y < miny) {
                    miny = y;
                }
                if (y > maxy) {
                    maxy = y;
                }
            }
            src++;
        }
    }
    sx = minx;
    sw = maxx - sx + 1;
    sh = maxy - miny + 1;
    if (sx & 1) {
        sw++;
        sx--;
    }
    *px = sx;
    *py = miny;
    sw += sw & 1;
    *pw = sw;
    *ph = sh;
}

int rcdtTm2GetPsm(Tim2Pic *o) {
    int v = 0;

    if (o->imageType != 0) {
        v = g_RcdtTm2PsmTable[o->imageType - 1];
    }
    return v;
}

/* Fully transparent source colors lose their RGB too. Alpha 1 rounds to
 * zero during conversion but retains its RGB. */
void rcdtTm2ClutAlphaToPs2(void *clut) {
    u32 *palette = clut;
    s32 i;

    for (i = 0; i < CLUT_COLORS; i++) {
        u32 color = palette[i];
        /* Shifting alone drops the original mask load and AND. */
        u32 alpha = (color & ~RGB_MASK) >> ALPHA_SHIFT;

        if (alpha != 0) {
            alpha = alpha * GS_OPAQUE / TIM2_OPAQUE;
            palette[i] = (color & RGB_MASK) | (alpha << ALPHA_SHIFT);
        } else {
            palette[i] = 0;
        }
    }
}

/* No caller establishes what this trailing stub reports. */
s32 func_0019FBF8(void) {
    return -1;
}

#ifndef FFX_PARTIAL_EE
#include "ffx/gs_psm.h"

/* rcdtTm2GetPsm indexes the TIM2 image types starting at one. */
int g_RcdtTm2PsmTable[5] PAL_DATA("rcdt_tm2_psm") = {
    SCE_GS_PSMCT16, SCE_GS_PSMCT24, SCE_GS_PSMCT32, SCE_GS_PSMT4, SCE_GS_PSMT8,
};
#endif
