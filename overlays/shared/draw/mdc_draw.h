#ifndef FFX_OVERLAY_MDC_DRAW_H
#define FFX_OVERLAY_MDC_DRAW_H

#include "ffx/mdc_model.h"
#include "ffx/model_draw_types.h"

/* Overlay callers build the request in a 0x70-byte slot, writing the blend
 * mode and the specular color a byte at a time and the texture offsets and
 * the depth in halfwords. */
typedef struct {
    s32 flags;
    void *packetStart;
    u8 alphaMode, alphaFix, unused0A, pad0B;
    u16 textureOffset, paletteOffset;
    s32 u, v;
    u8 red, green, blue, alpha;
    s8 specularRed, specularGreen, specularBlue;
    u8 specularAlpha;
    void *matrix, *lightColors, *lightPositions, *localMatrix;
    void *viewMatrix;
    /* These callers clear the packet, point list and extension words as floats. */
    float clearPacket, clearPoints, clear3C;
    u16 otIndex, depthBias;
    float clear44, clear48;
    u8 baseLevel, lightLevel;
    u8 pad4E[0x22];
} __attribute__((aligned(8))) OverlayDraw;

/* The renderer consumes the same prefix through its resident request type. */
static __inline__ OpMdDrawReq *mdcRequest(OverlayDraw *draw)
{
    return (OpMdDrawReq *)draw;
}

/* Resident model renderers (see include/ffx/model_draw.h). */
struct OmdH;
u8 *op1_mdc_draw(MdcHdr *, OpMdDrawReq *, void *, void *, void *);
u8 *op1_md_draw(struct OmdH *, OpMdDrawReq *);

#endif
