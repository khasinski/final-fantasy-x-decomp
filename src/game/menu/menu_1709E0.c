/* tu_119 0x1709e0-0x170bc4: low; unk_1709E0 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/dma_channel.h"

#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/tex_anim.h"

void GsPkt_TexturedSprite(u8 *pkt, s32 tbp, s32 cbp, int x, int y, int w, int h);

void KernelPostRequest1(int a) {
    if (g_SaMenuRequest == 0) {
        g_KernelPostRequestKind = 1;
        g_SaMenuRequest = 1;
        g_KernelPostRequestArg = a;
    }
}

void KernelPostRequest0(int a) {
    if (g_SaMenuRequest == 0) {
        g_KernelPostRequestKind = 0;
        g_KernelPostRequestArg = a;
        g_SaMenuRequest = 1;
    }
}

void KernelPostRequest3(int a) {
    if (g_SaMenuRequest == 0) {
        g_KernelPostRequestKind = 3;
        g_KernelPostRequestArg = a;
        g_SaMenuRequest = 1;
    }
}

void KernelPlaySfx(int h) {
    SndSepPlaySimple(h | 0x80000000);
}

void SaMenuSetFuncNop(void) {
}

void hdd_DrawBarSprite(void)
{
    u8 *packet;
    DmaChannel *channel;

    packet = Sg_PacketGetPtr();
    channel = sceDmaGetChan(2);
    GsPkt_TexturedSprite(packet, g_HddMenuTexVramBase + 4, g_HddMenuTexVramBase, 0x170, 0xF6, 0x80, 0x80);
    FlushCache(0);
    sceDmaSend(channel, packet);
    func_002DA610(0, 0);
}

void hdd_DrawWallSprite(void)
{
    u8 *packet;
    DmaChannel *channel;

    packet = Sg_PacketGetPtr();
    channel = sceDmaGetChan(2);
    GsPkt_TexturedSprite(packet, g_HddMenuTexVramBase + 0x48, g_HddMenuTexVramBase + 0x44, 0, 0, 0x200, 0x200);
    FlushCache(0);
    sceDmaSend(channel, packet);
    func_002DA610(0, 0);
}

void hdd_SetMode(int a) {
    if (a == 0) {
        D_005661F4 = 0;
    } else {
        D_005661F4 = 1;
        hdd_mount_dev();
    }
    TkRefreshHDDMode();
}
