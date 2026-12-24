#ifndef FFX_GS_IMAGE_H
#define FFX_GS_IMAGE_H

#include "ffx/types.h"

typedef struct GsLoadImage {
    SgGifTag giftag1;
    unsigned long bitbltbuf;
    unsigned long bitbltbufaddr;
    unsigned long trxpos;
    unsigned long trxposaddr;
    unsigned long trxreg;
    unsigned long trxregaddr;
    unsigned long trxdir;
    unsigned long trxdiraddr;
    SgGifTag giftag2;
} GsLoadImage;

/* The YI path sends these six GIF quadwords directly, without VIF commands. */
typedef struct GsReadbackGif {
    SgGifTag giftag;
    union {
        unsigned long value;
        struct { u64 base : 14; u64 : 2; u64 width : 6; u64 : 2; u64 format : 6; } source;
    } bitbltbuf;
    unsigned long bitbltbufaddr;
    unsigned long trxpos;
    unsigned long trxposaddr;
    union {
        unsigned long value;
        struct { u64 width : 12; u64 : 20; u64 height : 12; } size;
    } trxreg;
    unsigned long trxregaddr;
    unsigned long finish;
    unsigned long finishaddr;
    unsigned long trxdir;
    unsigned long trxdiraddr;
} GsReadbackGif;

typedef struct GsStoreImage {
    u32 vifcode[4];
    GsReadbackGif gif;
} GsStoreImage;

/* Value of the GS register BITBLTBUF (same shape as SCE_GS_SET_BITBLTBUF) */
#define GS_SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm) \
    ((u64)(sbp) | ((u64)(sbw) << 16) | ((u64)(spsm) << 24) | ((u64)(dbp) << 32) | ((u64)(dbw) << 48) | ((u64)(dpsm) << 56))

int sceGsSetDefStoreImage(GsStoreImage *p, s16 sbp, s16 sbw, s16 spsm, s16 x, s16 y, s16 w, s16 h);
int sceGsExecStoreImage(GsStoreImage *sp, void *destination);

#endif
