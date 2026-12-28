/* tu_119 0x1709e0-0x170bc4: low; unk_1709E0 (config/tu_map.tsv) */
/* Small actions of the help menu and the hard disk menu in to_1691C8.c. Three functions post the request that closes
 * the menu and hands a mode and a value to the rest of the menu code. The others play a sound, switch the use of the
 * hard disk on or off, and draw the progress picture and the wall picture of the hard disk installation for
 * hddcopy.c. */
#include "common.h"
#include "ffx/dma_channel.h"

#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/tex_anim.h"

void GsPkt_TexturedSprite(u8 *pkt, s32 tbp, s32 cbp, int x, int y, int w, int h);

void KernelPostRequest1(int arg) {
    if (g_SaMenuRequest == 0) {
        g_KernelPostRequestKind = 1;
        g_SaMenuRequest = 1;
        g_KernelPostRequestArg = arg;
    }
}

void KernelPostRequest0(int arg) {
    if (g_SaMenuRequest == 0) {
        g_KernelPostRequestKind = 0;
        g_KernelPostRequestArg = arg;
        g_SaMenuRequest = 1;
    }
}

void KernelPostRequest3(int arg) {
    if (g_SaMenuRequest == 0) {
        g_KernelPostRequestKind = 3;
        g_KernelPostRequestArg = arg;
        g_SaMenuRequest = 1;
    }
}

void KernelPlaySfx(int sound) {
    SndSepPlaySimple(sound | 0x80000000);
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
    sceGsSyncPath(0, 0);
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
    sceGsSyncPath(0, 0);
}

void hdd_SetMode(int mode) {
    if (mode == 0) {
        g_HddMode = 0;
    } else {
        g_HddMode = 1;
        hdd_mount_dev();
    }
    TkRefreshHDDMode();
}
