/* One function shared by containers 09559, 09711: the includer defines SHARED_FN and declares the types and externs. */
#include "shared/draw/packet/screen_sprite_packet.h"

/* Covers the screen with a color that fades in from frame start on and then stays. */
void SHARED_FN(int cur, int start, int fadeIn, u8 r, u8 g, u8 b)
{
    int frame = cur - start;
    u8 alpha;
    u64 color;
    ScreenSpritePacket *packet;

    if (frame > 0) {
        packet = (ScreenSpritePacket *)g_pppPacketPtr;
        g_pppPacketPtr = (u8 *)(packet + 1);
        if (frame >= fadeIn) {
            alpha = 128;
        } else {
            alpha = (frame << 7) / fadeIn;
        }
        color = (((u64)alpha << 24) | (((u64)b << 16) | ((u64)g << 8))) | (u64)r;
        packet->giftag[0] = SCE_GIF_SET_TAG(1, 1, 1, 0x46, 0, 4); /* blended sprite */
        packet->giftag[1] = 0x55EE; /* A+D, A+D, XYZ2, XYZ2 */
        packet->alpha.data = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
        packet->alpha.reg = GS_REG_ALPHA_1;
        packet->rgbaq.data = color;
        packet->rgbaq.reg = GS_REG_RGBAQ;
        packet->corners[0].x = 0x7000;
        packet->corners[0].y = 0x7300;
        packet->corners[1].x = 0x9000;
        packet->corners[1].y = 0x8D00;
        packet->corners[0].z = 0xFFFF00;
        packet->corners[1].z = 0xFFFF00;
        packet->corners[0].unused = 0;
        packet->corners[1].unused = 0;
        op_packet_add_ot_after_ppp(packet, sizeof(ScreenSpritePacket) / 16, 1, 0);
    }
}
