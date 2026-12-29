/* The dark frame behind a limit window, one function of 09438 and 09609: the whole screen gets a little darker, and 80 lines
 * at the top and at the bottom fade to a darker colour. The includer defines LIMIT_WINDOW_DRAW; with LIMIT_WINDOW_EXTRA (09609)
 * the window of Wakka is drawn on top. */
#include "shared/draw/packet/gs_packet.h"

extern s32 g_limit_fade_timer;
extern s32 g_framebuffer_captured;
extern Qword g_GsEnvTestEntry;
extern void effect_framebuffer_capture(void);
extern void effect_framebuffer_restore(void);

/* A picture of 512 x 416 around the centre of the GS plane (2048, 2048), in sixteenths, half a point to the left and up. */
#define LIMIT_WINDOW_X(x) ((2048 - 256 + (x)) * 16 - 8)
#define LIMIT_WINDOW_Y(y) ((2048 - 208 + (y)) * 16 - 8)

#define LIMIT_WINDOW_SPRITE (6 | 0x40)       /* sprite, with blending */
#define LIMIT_WINDOW_STRIP (4 | 8 | 0x40)    /* triangle strip, smooth colours, with blending */

/* Plain blocks as in gs_packet.h. The DMA tag and the GIF tag of a primitive; then black with an alpha, and a corner. */
#define LIMIT_WINDOW_PRIMITIVE(p, size, tag, registers) \
    { \
        (p) = GS_PACKET; \
        (p)->q = 0; \
        (p)->w[0] = 0x70000000 | ((size) + 1); \
        (p)++; \
        (p)->q = 0; \
        (p)->d[0] = (tag); \
        (p)->d[1] = (registers); \
        (p)++; \
    }

#define LIMIT_WINDOW_COLOR(p, alpha) \
    { \
        (p)->w[0] = 0; \
        (p)->w[1] = 0; \
        (p)->w[2] = 0; \
        (p)->w[3] = (alpha); \
        (p)++; \
    }

#define LIMIT_WINDOW_CORNER(p, x, y) \
    { \
        (p)->w[0] = (x); \
        (p)->w[1] = (y); \
        (p)->w[2] = 0; \
        (p)->w[3] = 0; \
        (p)++; \
    }

/* From 0 (g_limit_fade_timer is `frames`) to `full` (it is 0). */
static inline s32 limit_window_alpha(s32 full, s32 frames) {
    return ((frames - g_limit_fade_timer) * full) / frames;
}

void LIMIT_WINDOW_DRAW(void *unused1, void *unused2) {
    DmaChannel *ch;
    Qword *p;
    s32 alpha;
    s32 left, right, top, bottom;

    if (g_framebuffer_captured == 0) {
        effect_framebuffer_capture();
        Sg_SetPause(1);
        g_framebuffer_captured = 1;
    }

    effect_framebuffer_restore();
    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    GS_PACKET_BEGIN(p, 2);
    GS_PACKET_ADD(p, SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1), GS_REG_TEST_1);
    GS_PACKET_ADD(p, SCE_GS_SET_ALPHA(0, 1, 0, 1, 128), GS_REG_ALPHA_1);
    GS_PACKET_SEND(ch);

    alpha = limit_window_alpha(64, 10);
    LIMIT_WINDOW_PRIMITIVE(p, 3, SCE_GIF_SET_TAG(1, 1, 1, LIMIT_WINDOW_SPRITE, 0, 3), 0x551); /* colour, corner, corner */
    LIMIT_WINDOW_COLOR(p, alpha);
    left = LIMIT_WINDOW_X(0);
    top = LIMIT_WINDOW_Y(0);
    right = LIMIT_WINDOW_X(512);
    LIMIT_WINDOW_CORNER(p, left, top);
    bottom = LIMIT_WINDOW_Y(416);
    LIMIT_WINDOW_CORNER(p, right, bottom);
    GS_PACKET_SEND(ch);

    alpha = limit_window_alpha(128, 10);
    LIMIT_WINDOW_PRIMITIVE(p, 16, SCE_GIF_SET_TAG(2, 1, 1, LIMIT_WINDOW_STRIP, 0, 8), 0x51515151); /* four times colour, corner */
    LIMIT_WINDOW_COLOR(p, alpha);
    LIMIT_WINDOW_CORNER(p, left, top);
    LIMIT_WINDOW_COLOR(p, alpha);
    LIMIT_WINDOW_CORNER(p, right, top);
    LIMIT_WINDOW_COLOR(p, 0);
    bottom = LIMIT_WINDOW_Y(80);
    LIMIT_WINDOW_CORNER(p, left, bottom);
    LIMIT_WINDOW_COLOR(p, 0);
    LIMIT_WINDOW_CORNER(p, right, bottom);

    bottom = LIMIT_WINDOW_Y(416);
    LIMIT_WINDOW_COLOR(p, 0);
    top = LIMIT_WINDOW_Y(336);
    LIMIT_WINDOW_CORNER(p, left, top);
    LIMIT_WINDOW_COLOR(p, 0);
    LIMIT_WINDOW_CORNER(p, right, top);
    LIMIT_WINDOW_COLOR(p, alpha);
    LIMIT_WINDOW_CORNER(p, left, bottom);
    LIMIT_WINDOW_COLOR(p, alpha);
    LIMIT_WINDOW_CORNER(p, right, bottom);
    GS_PACKET_SEND(ch);

    GS_PACKET_BEGIN(p, 1);
    GS_PACKET_ADD(p, g_GsEnvTestEntry.d[0], GS_REG_TEST_1);
    GS_PACKET_SEND(ch);
#ifdef LIMIT_WINDOW_EXTRA

    if (g_limit_window_visible == 1) {
        TOBtlDrawWakkaLimitWindow();
        sceGsSyncPath(0, 0);
    }
#endif
}
