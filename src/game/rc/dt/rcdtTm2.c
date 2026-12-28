/* tu_168 0x19f190-0x19fc00: medium; rcdtTm2 (config/tu_map.tsv) */
/* Loader for TIM2 pictures with 4-bit or 8-bit pixels: reads the file, converts the palette's alpha to the PS2 range,
 * and sends the picture, a part of it or the palette to GS memory. Two more functions find the rectangle that holds
 * the pixels of black palette colors or the visible pixels. The game does not use it: only rcDummyLinkRefs in
 * rc_19D3C0.c refers to it. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"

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
    case 4:
        size = w * h / 2;
        break;
    case 5:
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
    u8 li[0x60];

    sceGsSetDefLoadImage(li, bp, bw, t->texType, 0, 0, pic->width, pic->height);
    FlushCache(0);
    sceGsExecLoadImage(li, t->image);
    sceGsSyncPath(0, 0);
}

/* sends the w x h block at (x, y) of the image to GS memory at bp, position (dx, dy) */
void rcdtTm2SendRect(Tim2Img *t, int bp, int bw, int x, int y, int w, int h, int dx, int dy) {
    u8 li[0x60];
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

void rcdtTm2SendClut(Tim2Img *t, int bp) {
    u8 li[0x60];
    u8 buf[0x400];
    Tim2Pic *pic = &t->pic;

    if (pic->clutColors == 0x100) {
        sceGsSetDefLoadImage(li, (short)bp, 1, SCE_GS_PSMCT32, 0, 0, 0x10, pic->clutColors / 16);
        FlushCache(0);
        sceGsExecLoadImage(li, t->clut);
        sceGsSyncPath(0, 0);
    } else if (pic->clutColors == 0x10) {
        memset(buf, 0, 0x400);
        *(Tim2Clut8 *)&buf[0] = ((Tim2Clut8 *)t->clut)[0];
        *(Tim2Clut8 *)&buf[0x40] = ((Tim2Clut8 *)t->clut)[1];
        sceGsSetDefLoadImage(li, (short)bp, 1, SCE_GS_PSMCT32, 0, 0, 0x10, 0x10);
        FlushCache(0);
        sceGsExecLoadImage(li, buf);
        sceGsSyncPath(0, 0);
    }
}

void rcdtTm2KeyBounds(Tim2Img *t, int *px, int *py, int *pw, int *ph)
{
    int tbl[256];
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
    for (y = 0; y < 256; y++) {
        if ((clut[y] & 0x00FFFFFF) == 0) {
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
    int tbl[256];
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
    for (y = 0; y < 256; y++) {
        if (clut[y] & 0xFF000000) {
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

void rcdtTm2ClutAlphaToPs2(void *clut) {
    s32 temp_2;
    s32 i;
    u32 temp_2_2;
    void *var_4;

    var_4 = clut;
    for (i = 0; i < 256; i++) {
        temp_2 = *(s32 *)(var_4);
        temp_2_2 = (u32) (temp_2 & 0xFF000000) >> 0x18;
        if (temp_2_2 != 0) {
            temp_2_2 = (temp_2_2 << 7) / 0xFF;
            *(s32 *)(var_4) = (s32) ((temp_2 & 0xFFFFFF) | (temp_2_2 << 0x18));
        } else {
            *(s32 *)(var_4) = 0;
        }
        var_4 += 4;
    }
}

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
