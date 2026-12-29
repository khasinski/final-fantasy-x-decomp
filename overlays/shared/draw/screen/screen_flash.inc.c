/* One function shared by containers 09559, 09711, 09748, 09749, 09752: the includer defines SHARED_FN and declares the types and externs. */
#include "shared/draw/packet/screen_sprite_packet.h"

/* Covers the screen with a color that fades in from frame start on and then out again. blend is the value of the GS register ALPHA_1. */
void SHARED_FN(int cur, int start, int fadeIn, int fadeOut, u8 r, u8 g, u8 b, int blend)
{
    int frame = cur - start;
    int total;
    u8 alpha;
    u64 color;
    ScreenSpritePacket *packet;

    if (frame > 0) {
        total = fadeIn + fadeOut;
        if (frame < total) {
            packet = (ScreenSpritePacket *)g_pppPacketPtr;
            g_pppPacketPtr = (u8 *)(packet + 1);
            if (frame <= fadeIn) {
                alpha = (frame << 7) / fadeIn;
            } else {
                frame = total - frame;
                alpha = (frame << 7) / fadeOut;
            }
            color = (((u64)alpha << 24) | (((u64)b << 16) | ((u64)g << 8))) | (u64)r;
            packet->giftag[0] = SCE_GIF_SET_TAG(1, 1, 1, 0x46, 0, 4); /* blended sprite */
            packet->giftag[1] = 0x55EE; /* A+D, A+D, XYZ2, XYZ2 */
            packet->alpha.data = blend;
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
}
