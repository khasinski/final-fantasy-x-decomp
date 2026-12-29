/* tu_125 0x178648-0x1787e8: low; unk_178648 (config/tu_map.tsv) */
/* Sends the map textures that are kept in main memory (those from GS block 0x3C00 on) and the color palettes of the
 * map renderer to the GS by GIF DMA, each followed by a texture flush. Both lie as ready packets in the work of the
 * map renderer. Used by yiOmdTex.c just before it draws a piece of the map into a texture. */
#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_values.h"
#include "ffx/dma_channel.h"
#include "ffx/yi_map.h"
#include "ffx/atel_movie.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"

enum {
    GIF_DMA_CHANNEL = 2,
    GIF_SYNC_TIMEOUT = 0x100,
    CHCR_FROM_MEMORY = 1,
    CHCR_TAG_TRANSFER = 1 << 6,
    CHCR_TAG_INTERRUPT = 1 << 7,
    QUADWORD_BYTES = 16,
    FIRST_CLUT_MODE = 2,
    LAST_CLUT_MODE = 4
};

void yiSendGifDma(const void *packet, s32 qwc) {
    DmaChannel *gif;

    Sg_MFIFOSync();
    sceGsSyncPath(0, 0);
    gif = sceDmaGetChan(GIF_DMA_CHANNEL);
    sceDmaSync(gif, 0, GIF_SYNC_TIMEOUT);
    gif->chcr.bytes[0] |= CHCR_FROM_MEMORY;
    gif->chcr.bytes[0] |= CHCR_TAG_TRANSFER;
    gif->chcr.bytes[0] &= ~CHCR_TAG_INTERRUPT;
    DMA_SET_NORMAL_MODE(gif);
    FlushCache(0);
    sceDmaSendN(gif, packet, qwc);
    sceGsSyncPath(0, 0);
}

/* Direct GIF DMA skips the leading VIF command built in yiRender.c. */
void yiSendTexPacket(sptr work) {
    YiRenderWork *ctx = (YiRenderWork *)work;
    enum { PACKET_QWC = (sizeof(ctx->textureHead) + sizeof(ctx->textureData)) / QUADWORD_BYTES };

    yiSendGifDma(ctx->textureHead + QUADWORD_BYTES, PACKET_QWC - 1);
    yiSendTexFlush(work);
}

void yiSendClutPacket(YiRenderWork *ctx) {
    u32 mode = ctx->mode;

    /* A combined range check folds the two branches into a single comparison. */
    if (mode >= FIRST_CLUT_MODE) {
        if (mode <= LAST_CLUT_MODE) {
            yiSendGifDma(ctx->source, ctx->clutPacketQwc - 1);
        }
    }
    yiSendTexFlush((sptr)ctx);
}

void yiSendTexFlush(sptr unused) {
    YiTexFlushPacket req;
    V2Quad *reg;
    const u64 tag = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1);

    req.tag.w4 = tag >> 32;
    req.tag.w8 = GIF_REG_AD;
    req.tag.wC = 0;
    reg = &req.reg;
    reg->w0 = 0;
    reg->w8 = GS_REG_TEXFLUSH;
    reg->w4 = 0;
    reg->wC = 0;
    req.tag.w0 = (u32)tag;
    /* Send just the tag and the A+D write, excluding the stack padding. */
    yiSendGifDma(&req, 2);
}
