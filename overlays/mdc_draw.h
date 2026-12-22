#ifndef FFX_OVERLAY_MDC_DRAW_H
#define FFX_OVERLAY_MDC_DRAW_H

#include "ffx/mdc_model.h"
#include "ffx/model_draw_types.h"

/* Overlay callers build the request in a 0x70-byte slot, writing drawId
 * and x1C a byte at a time and x0C and x40 in halfwords. */
typedef struct {
    s32 flags;
    void *packetStart;
    u8 drawIdLo, drawIdHi, x0A, pad0B;
    u16 x0C, x0E;
    s32 u, v;
    u8 red, green, blue, alpha;
    s8 x1C, x1D, x1E;
    u8 x1F;
    void *matrix, *lightColors, *lightPositions, *localMatrix;
    void *x30;
    /* These callers clear the packet, point list and extension words as floats. */
    float clearPacket, clearPoints, clear3C;
    u16 x40, x42;
    float clear44, clear48;
    u8 baseLevel, lightLevel;
    u8 pad4E[0x22];
} __attribute__((aligned(8))) OverlayDraw;

/* The renderer consumes the same prefix through its resident request type. */
static __inline__ OpMdDrawReq *mdcRequest(OverlayDraw *draw)
{
    return (OpMdDrawReq *)draw;
}

/* Both symbol spellings resolve to the resident renderer at 0x002B7BE8. */
u8 *op1_mdc_draw(MdcHdr *, OpMdDrawReq *, void *, void *, void *);
u8 *op1_mdc_draw(MdcHdr *, OpMdDrawReq *, void *, void *, void *);

#endif
