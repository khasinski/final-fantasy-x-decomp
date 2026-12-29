#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"
#include "shared/draw/mesh/shard_types.h"

#ifdef FFX_EFFECT_EARLY_SPRITES
extern void func_002B37A0(void);

void opus_scanline_sprites_draw_split(u_long64 *tex0)
#else
void opus_scanline_sprites_draw_split(u_long64 *tex0, int alpha)
#endif
{
    u_long64 *pkt;
    P4Sprite *verts;
    P4Sprite *s;
    u_long64 *tail;
    int i;
    int j;
    int k;
    float y;
    float r;
    float dy;

    k = 0;
    pkt = op_spr_alloc(0x1000);
    y = 0.0f;
    verts = (P4Sprite *)(pkt + 14);
    for (i = 0; i < 26; i++) {
        pkt[0] = 0x700000A9;
        pkt[1] = 0;
#ifdef FFX_EFFECT_EARLY_SPRITES
        pkt[2] = 0x400B400000000001;
#else
        pkt[2] = 0x4000000000000001;
#endif
        pkt[3] = 0xEEEE;
        pkt[4] = *tex0;
        pkt[5] = GS_REG_TEX0_1;
        pkt[6] = 1;
        pkt[7] = GS_REG_TEX1_1;
        pkt[8] = 0;
        pkt[9] = GS_REG_CLAMP_1;
#ifdef FFX_EFFECT_EARLY_SPRITES
        ((s32 *)pkt)[20] = 0xC8;
#else
        ((s32 *)pkt)[20] = alpha;
#endif
        ((s32 *)pkt)[21] = 0x80;
        pkt[11] = GS_REG_ALPHA_1;
#ifdef FFX_EFFECT_EARLY_SPRITES
        pkt[12] = 0x500B400000000020;
#else
        pkt[12] = 0x502B400000000020;
#endif
        pkt[13] = 0x42412;
        s = verts;
        for (j = 0; j < 16; j++, k++, y += dy) {
            r = op_random(1.0f);
            dy = 1.0f / 256;
            s->st0[0] = r;
            s->st0[1] = y;
            s->st0[2] = 1.0f;
            s->rgba[0] = 0x60;
            s->rgba[1] = 0x60;
            s->rgba[2] = 0x60;
            s->rgba[3] = 0x80;
            s->xyz0[0] = 0x7000;
            s->xyz0[1] = k * 16 + 0x7300;
            s->xyz0[2] = -2;
            s->xyz0[3] = 0;
            s->st1[0] = r + 1.0f;
            s->st1[1] = y + dy;
            s->st1[2] = 1.0f;
            s->xyz1[0] = 0x8000;
            s->xyz1[1] = (k + 1) * 16 + 0x7300;
            s->xyz1[2] = -2;
            s->xyz1[3] = 0;
            s++;

            r = op_random(1.0f);
            s->st0[0] = r;
            s->st0[1] = y;
            s->st0[2] = 1.0f;
            s->rgba[0] = 0x60;
            s->rgba[1] = 0x60;
            s->rgba[2] = 0x60;
            s->rgba[3] = 0x80;
            s->xyz0[0] = 0x8000;
            s->xyz0[1] = k * 16 + 0x7300;
            s->xyz0[2] = -2;
            s->xyz0[3] = 0;
            s->st1[0] = r + 1.0f;
            s->st1[1] = y + dy;
            s->st1[2] = 1.0f;
            s->xyz1[0] = 0x9000;
            s->xyz1[1] = (k + 1) * 16 + 0x7300;
            s->xyz1[2] = -2;
            s->xyz1[3] = 0;
            s++;
        }
        tail = (u_long64 *)s;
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
#ifdef FFX_EFFECT_EARLY_SPRITES
    func_002B37A0();
#endif
}
