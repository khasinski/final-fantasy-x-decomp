#include "ffx/dma_channel.h"
#include "ffx/funcs.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_values.h"
#include "ffx/gs_prim.h"

typedef union {
    u_long128 q;
    u64 d[2];
    u32 w[4];
} StripQword;

extern u64 g_GsEnvInitPacket[];

static __inline__ void setWords(StripQword *p, u32 x, u32 y, u32 z, u32 w)
{
    p->w[0] = x;
    p->w[1] = y;
    p->w[2] = z;
    p->w[3] = w;
}

/* Copy the front buffer to VRAM, draw jittered horizontal distortion strips, then tint the screen. */
void effect_draw_jittered_screen_strips(int horizontalJitter, int verticalJitter, int maxHeight,
                    int stripCount, u8 red, u8 green, u8 blue, u8 alpha)
{
    int left;
    int right;
    int top;
    int bottomEdge;
    int textureWidth;
    u64 restoredTest;
    s32 info;
    s32 field;
    DmaChannel *ch;
    StripQword *p;
    StripQword *packet;
    int i;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    p = (StripQword *)0x70000000;
    Sg_GetDBuffDC(&info);
    field = info;
    p->q = 0;
    p->w[0] = 0x70000013;
    p++;

    {
        s32 tbp;

        p->q = 0;
        p->d[0] = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_SPRITE | GS_PRIM_TEXTURED | GS_PRIM_UV, 0, 11);
        p->d[1] = 0x0EEE535136EEULL;
        p++;

        p->d[0] = SCE_GS_SET_FRAME(0xD0, 8, SCE_GS_PSMCT16S, 0);
        p->d[1] = GS_REG_FRAME_1;
        p++;

        p->d[0] = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1);
        p->d[1] = GS_REG_TEST_1;
        p++;

        if (field & 1) {
            tbp = 0;
        } else {
            tbp = 0xD00;
        }
        p->d[0] = (u64)(tbp | (8 << 14) | (9 << 26)) | ((u64)9 << 30);
        p++;
    }

    p->w[0] = 0;
    p->w[1] = 0;
    p++;

    p->w[0] = 0x80;
    p->w[1] = 0x80;
    p->w[2] = 0x80;
    p->w[3] = 0x80;
    p++;

    p->w[0] = 0x6FF8;
    p->w[1] = 0x72F8;
    p->w[2] = 0;
    p->w[3] = 0;
    p++;

    p->w[0] = 0x2000;
    p->w[1] = 0x1A00;
    p++;

    p->w[0] = 0x8FF8;
    p->w[1] = 0x8CF8;
    p->w[2] = 0;
    p->w[3] = 0;
    p++;

    p->d[0] = 0;
    p->d[1] = GS_REG_TEXFLUSH;
    p++;

    p->d[0] = g_GsEnvInitPacket[GS_ENV_FRAME];
    p->d[1] = GS_REG_FRAME_1;
    p++;

    restoredTest = g_GsEnvInitPacket[GS_ENV_TEST];
    p->d[0] = restoredTest;
    p->d[1] = GS_REG_TEST_1;

    p++;
    p->q = 0;
    p->d[0] = SCE_GIF_SET_TAG(6, 1, 0, 0, 0, 1);
    p->d[1] = GIF_REG_AD;
    p++;
    p->d[0] = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1);
    p->d[1] = GS_REG_TEST_1;
    p++;
    p->d[0] = SCE_GS_SET_ALPHA(0, 1, 2, 1, alpha);
    p->d[1] = GS_REG_ALPHA_1;
    p++;
    p->d[0] = SCE_GS_SET_TEX0(0x1A00, 8, SCE_GS_PSMCT16S, 9, 9, 1, 0, 0, 0, 0, 0, 0);
    p->d[1] = GS_REG_TEX0_1;
    p++;
    p->d[0] = SCE_GS_SET_CLAMP(2, 2, 0, 511, 0, 415);
    p->d[1] = GS_REG_CLAMP_1;
    p++;
    p->d[0] = SCE_GS_SET_TEXA(0x80, 1, 0x80);
    p->d[1] = GS_REG_TEXA;
    p++;
    p->d[0] = 1;
    p->d[1] = 0x45; /* DTHE */
    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);

    for (i = 0; i < 2; i++) {
        p = (i & 1) == 0 ? (StripQword *)0x70000000 : (StripQword *)0x70002000;
        p->q = 0;
        p->w[0] = 0x70000000 | 26;
        p++;
        p->q = 0;
        p->d[0] = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_GOURAUD | GS_PRIM_TEXTURED | GS_PRIM_BLEND | GS_PRIM_UV, 0, 12);
        p->d[1] = 0x513513513513ULL;
        p += 2;
        setWords(p, 128, 128, 128, 0);
        p += 3;
        setWords(p, 128, 128, 128, 0);
        p += 3;
        setWords(p, 128, 128, 128, alpha);
        p += 3;
        setWords(p, 128, 128, 128, alpha);
        p += 2;
        p->q = 0;
        p->d[0] = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_GOURAUD | GS_PRIM_TEXTURED | GS_PRIM_BLEND | GS_PRIM_UV, 0, 12);
        p->d[1] = 0x513513513513ULL;
        p += 2;
        setWords(p, 128, 128, 128, alpha);
        p += 3;
        setWords(p, 128, 128, 128, alpha);
        p += 3;
        setWords(p, 128, 128, 128, 0);
        p += 3;
        setWords(p, 128, 128, 128, 0);
    }
    i = 0;
    verticalJitter++;
    horizontalJitter++;
    textureWidth = 0x2000;
    maxHeight++;
    for (; i < stripCount; i++) {
        int v1;
        int bottom;
        int rawHeight;
        int spread;
        int row, height;
        int v0;
        int v2;
        int halfHeight;
        int upperDisplacement, lowerBase, middleBase;

        p = (i & 1) == 0 ? (StripQword *)0x70000000 : (StripQword *)0x70002000;
        packet = p;
        p += 2;
        row = rand() % 417;
        rawHeight = rand() % maxHeight;
        height = rawHeight + 1;
        left = ((0x700 - (rand() % horizontalJitter)) << 4) - 8;
        right = ((0x900 + (rand() % horizontalJitter)) << 4) - 8;
        spread = rand() % verticalJitter;
        v0 = row << 4;
        v2 = (row + height) << 4;
        lowerBase = rawHeight + 0x731;
        bottom = (((row + spread) + lowerBase) << 4) - 8;
        upperDisplacement = spread - 0x730;
        halfHeight = height / 2;
        top = ((row - upperDisplacement) << 4) - 8;
        middleBase = halfHeight + 0x730;
        bottomEdge = ((row + middleBase) << 4) - 8;
        v1 = (row + halfHeight) << 4;
        p->w[0] = 0;
        p->w[1] = v0;
        p += 2;
        setWords(p, left, top, 0, 0);
        p++;
        p->w[0] = textureWidth;
        p->w[1] = v0;
        p += 2;
        setWords(p, right, top, 0, 0);
        p++;
        p->w[0] = 0;
        p->w[1] = v1;
        p += 2;
        setWords(p, left, bottomEdge, 0, 0);
        p++;
        p->w[0] = textureWidth;
        p->w[1] = v1;
        p += 2;
        setWords(p, right, bottomEdge, 0, 0);
        p += 2;
        p->w[0] = 0;
        p->w[1] = v1;
        p += 2;
        setWords(p, left, bottomEdge, 0, 0);
        p++;
        p->w[0] = textureWidth;
        p->w[1] = v1;
        p += 2;
        setWords(p, right, bottomEdge, 0, 0);
        p++;
        p->w[0] = 0;
        p->w[1] = v2;
        p += 2;
        setWords(p, left, bottom, 0, 0);
        p++;
        p->w[0] = textureWidth;
        p->w[1] = v2;
        p += 2;
        setWords(p, right, bottom, 0, 0);
        sceGsSyncPath(0, 0);
        sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(packet));
    }
    sceGsSyncPath(0, 0);

    p = (StripQword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000000 | 8;
    p++;
    p->q = 0;
    p->d[0] = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_SPRITE | GS_PRIM_TEXTURED | GS_PRIM_BLEND | GS_PRIM_UV, 0, 7);
    p->d[1] = GIF_REGS4(GIF_REG_RGBAQ, GIF_REG_UV, GIF_REG_XYZ2, GIF_REG_UV) |
              (GIF_REGS3(GIF_REG_XYZ2, GIF_REG_AD, GIF_REG_AD) << 16);
    p++;
    setWords(p, red, green, blue, alpha);
    p++;
    p->w[0] = 0;
    p->w[1] = 0;
    p++;
    left = 0x6FF8;
    top = 0x72F8;
    setWords(p, left, top, 0, 0);
    p++;
    p->w[0] = 512 << 4;
    p->w[1] = 416 << 4;
    p++;
    right = 0x8FF8;
    bottomEdge = 0x8CF8;
    setWords(p, right, bottomEdge, 0, 0);
    p++;
    p->d[0] = g_GsEnvInitPacket[GS_ENV_TEST];
    p->d[1] = GS_REG_TEST_1;
    p++;
    p->d[0] = 0;
    p->d[1] = 0x45; /* DTHE */
    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
}
