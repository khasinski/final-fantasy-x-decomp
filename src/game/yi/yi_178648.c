/* tu_125 0x178648-0x1787e8: low; unk_178648 (config/tu_map.tsv) */
/* Sends the map textures that are kept in main memory (those from GS block 0x3C00 on) and the color palettes of the
 * map renderer to the GS by GIF DMA, each followed by a texture flush. Both lie as ready packets in the work of the
 * map renderer. Used by yi_184EA0.c just before it draws a piece of the map into a texture. */
#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"
#include "ffx/yi_map.h"
#include "ffx/atel_movie.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"

void yiSendGifDma(sptr a, s32 b) {
    DmaChannel *temp_2;

    Sg_MFIFOSync();
    sceGsSyncPath(0, 0);
    temp_2 = sceDmaGetChan(2);
    sceDmaSync(temp_2, 0, 0x100);
    temp_2->chcr.bytes[0] |= 1;
    temp_2->chcr.bytes[0] |= 0x40;
    temp_2->chcr.bytes[0] &= 0x7F;
    DMA_SET_NORMAL_MODE(temp_2);
    FlushCache(0);
    sceDmaSendN(temp_2, (void *)a, b);
    sceGsSyncPath(0, 0);
}

void yiSendTexPacket(sptr a) {
    yiSendGifDma(a + 0x27640, 0x4007);
    yiSendTexFlush(a);
}

void yiSendClutPacket(YiRenderWork *ctx) {
    u32 mode = ctx->mode;

    if (mode >= 2) {
        if (mode < 5) {
            yiSendGifDma((sptr)ctx->source, ctx->clutPacketQwc - 1);
        }
    }
    yiSendTexFlush((sptr)ctx);
}

void yiSendTexFlush(sptr a) {
    YiTexFlushPacket req;
    V2Quad *q;

    req.tag.w4 = 0x10000000;
    req.tag.w8 = 0xE;
    req.tag.wC = 0;
    q = &req.reg;
    q->w0 = 0;
    q->w8 = GS_REG_TEXFLUSH;
    q->w4 = 0;
    q->wC = 0;
    req.tag.w0 = 0x8001;
    yiSendGifDma((sptr)&req, 2);
}
