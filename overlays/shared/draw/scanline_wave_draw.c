#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"
#include "shared/draw/mesh/shard_types.h"

void opus_scanline_sprites_draw_wave(ScriptSub *sub, int alpha)
{
    u_long64 *pkt;
    P4Sprite *sprite;
    u_long64 *tail;
    int packet;
    int n;
    int line;
    float v;
    float u;

    line = 0;
    pkt = op_spr_alloc(0x1000);
    v = 0.0f;
    for (packet = 0; packet < 26; packet++) {
        pkt[0] = 0x70000059;
        pkt[1] = 0;
        pkt[2] = 0x4000000000000001;
        pkt[3] = 0xEEEE;
        pkt[4] = 0x264A21A00;
        pkt[5] = GS_REG_TEX0_1;
        pkt[6] = 1;
        pkt[7] = GS_REG_TEX1_1;
        pkt[8] = 0;
        pkt[9] = GS_REG_CLAMP_1;
        ((s32 *)pkt)[20] = alpha;
        ((s32 *)pkt)[21] = 0x80;
        pkt[11] = GS_REG_ALPHA_1;
        pkt[12] = 0x502B400000000010;
        pkt[13] = 0x42412;
        sprite = (P4Sprite *)(pkt + 14);
        for (n = 0; n < 16; n++) {
            u = op_random(sub->params[1].xyz[0] * (1.0f / 4096));
            sprite->st0[0] = u;
            sprite->st0[1] = v;
            sprite->st0[2] = 1.0f;
            sprite->rgba[0] = 0x80;
            sprite->rgba[1] = 0x80;
            sprite->rgba[2] = 0x80;
            sprite->rgba[3] = 0x80;
            sprite->xyz0[0] = 0x7000;
            sprite->xyz0[1] = line * 16 + 0x7300;
            sprite->xyz0[2] = -2;
            sprite->xyz0[3] = 0;
            sprite->st1[0] = u + 1.0f;
            sprite->st1[1] = v + 1.0f / 256;
            sprite->st1[2] = 1.0f;
            sprite->xyz1[0] = 0x9000;
            sprite->xyz1[1] = line * 16 + 0x7310;
            sprite->xyz1[2] = -2;
            sprite->xyz1[3] = 0;
            sprite++;
            line++;
            v += 1.0f / 512;
        }
        tail = (u_long64 *)sprite;
        tail[0] = 0x2000400000008001;
        tail[1] = 0xEE;
        ((u_long128 *)tail)[1] = g_GsEnvInitPacket[7];
        ((u_long128 *)tail)[2] = g_GsEnvInitPacket[9];
        FlushCache(0);
        sceGsSyncPath(0, 0);
        sceDmaSend(g_OpDmaGif, (void *)((sptr)pkt - (s32)0x80000000));
        sceGsSyncPath(0, 0);
    }
    op_spr_free(0x1000);
}
