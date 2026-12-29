#ifndef OVERLAYS_TYPES_P2UPLOAD_H
#define OVERLAYS_TYPES_P2UPLOAD_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct P2Upload {
    u16 tbp;    /* 0x0 */
    s16 tbw;    /* 0x2 */
    u16 psm;    /* 0x4 */
    s16 x;      /* 0x6 */
    s16 y;      /* 0x8 */
    s16 w;      /* 0xA */
    s16 h;      /* 0xC */
} P2Upload;

#endif
