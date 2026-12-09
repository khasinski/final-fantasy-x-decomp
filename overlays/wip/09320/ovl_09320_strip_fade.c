#include "ffx/funcs.h"

typedef union {
    u_long128 q;
    u64 d[2];
    u32 w[4];
} StripQword;

extern u64 D_006F2CE0[];

static __inline__ void setWords(StripQword *p, u32 x, u32 y, u32 z, u32 w)
{
    p->w[0] = x;
    p->w[1] = y;
    p->w[2] = z;
    p->w[3] = w;
}

void func_01B00E58(int horizontalJitter, int verticalJitter, int maxHeight,
                    int stripCount, u8 red, u8 green, u8 blue, u8 alpha)
{
    /* DEBT(REG): Keep the strip’s left edge in $20 during fade calculation. */
    register int left __asm__("$20");
    /* DEBT(REG): Keep the strip’s right edge in $21 during fade calculation. */
    register int right __asm__("$21");
    /* DEBT(REG): Hold the upper screen bound in $16 for strip clipping. */
    register int screenTop __asm__("$16");
    /* DEBT(REG): Keep the final blit’s lower Y in $9 when writing the bottom-right vertex. */
    register int bottomEdge __asm__("$9");
    int textureWidth;
    /* DEBT(REG): Use $25 for the restored TEST_1 value as the frame selector leaves the register. */
    register u64 restoredTest __asm__("$25");
    s32 info;
    s32 field;
    void *ch;
    StripQword *p;
    StripQword *packet;
    /* DEBT(REG): Keep i in $22 for the test (i = 0; i < 2; i++). */
    register int i __asm__("$22");

    func_002DA610(0, 0);
    ch = func_002DB6D8(2);

    p = (StripQword *)0x70000000;
    Sg_GetDBuffDC(&info);
    field = info;
    p->q = 0;
    p->w[0] = 0x70000013;
    p++;

    {
        s32 tbp;

        p->q = 0;
        p->d[0] = 0xB08B400000008001ULL;
        p->d[1] = 0x0EEE535136EEULL;
        p++;

        p->d[0] = 0x0A0800D0ULL;
        p->d[1] = 0x4CULL;
        p++;

        p->d[0] = 0x0003000DULL;
        p->d[1] = 0x47ULL;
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
    p->d[1] = 0x3FULL;
    p++;

    p->d[0] = D_006F2CE0[4];
    p->d[1] = 0x4CULL;
    p++;

    restoredTest = D_006F2CE0[12];
    p->d[0] = restoredTest;
    p->d[1] = 0x47ULL;

    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008006ULL;
    p->d[1] = 0xE;
    p++;
    p->d[0] = 0x3000D;
    p->d[1] = 0x47;
    p++;
    p->d[0] = ((u64)alpha << 32) | 0x64;
    p->d[1] = 0x42;
    p++;
    p->d[0] = 0x664A21A00ULL;
    p->d[1] = 6;
    p++;
    p->d[0] = 0x067C007FC00AULL;
    p->d[1] = 8;
    p++;
    p->d[0] = 0x8000008080ULL;
    p->d[1] = 0x3B;
    p++;
    p->d[0] = 1;
    p->d[1] = 0x45;
    func_002DBA28(ch, 0xF0000000);
    func_002DA610(0, 0);

    for (i = 0; i < 2; i++) {
        p = (StripQword *)((i & 1) == 0 ? 0x70000000 : 0x70002000);
        p->q = 0;
        p->w[0] = 0x7000001A;
        p++;
        p->q = 0;
        p->d[0] = 0xC0AE400000008001ULL;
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
        p->d[0] = 0xC0AE400000008001ULL;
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
        int leftOffset;
        /* DEBT(REG): Keep the pixel coordinate in $3 while applying the random horizontal offset. */
        register int pixel __asm__("$3");
        int v1;
        int bottom;
        int rawHeight;
        int spread;
        int row, height, top;
        /* DEBT(REG): Keep the middle screen Y in $9 until both center vertices are written. */
        register int mid __asm__("$9");
        int v0;
        int v2;
        /* DEBT(REG): Keep halfHeight in $2 while computing the middle screen and texture coordinates. */
        register int halfHeight __asm__("$2");
        int upperDisplacement, lowerBase, middleBase;

        p = (StripQword *)((i & 1) == 0 ? 0x70000000 : 0x70002000);
        packet = p;
        p += 2;
        row = func_002EFD78() % 417;
        rawHeight = func_002EFD78() % maxHeight;
        height = rawHeight + 1;
        leftOffset = func_002EFD78() % horizontalJitter;
        pixel = 0x700;
        pixel -= leftOffset;
        left = (pixel << 4) - 8;
        pixel = func_002EFD78() % horizontalJitter;
        pixel = 0x900 + pixel;
        right = (pixel << 4) - 8;
        spread = func_002EFD78() % verticalJitter;
        v0 = row << 4;
        v2 = (row + height) << 4;
        lowerBase = rawHeight + 0x731;
        bottom = (((row + spread) + lowerBase) << 4) - 8;
        upperDisplacement = spread - 0x730;
        halfHeight = height / 2;
        top = ((row - upperDisplacement) << 4) - 8;
        middleBase = halfHeight + 0x730;
        mid = ((row + middleBase) << 4) - 8;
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
        setWords(p, left, mid, 0, 0);
        p++;
        p->w[0] = textureWidth;
        p->w[1] = v1;
        p += 2;
        setWords(p, right, mid, 0, 0);
        p += 2;
        p->w[0] = 0;
        p->w[1] = v1;
        p += 2;
        setWords(p, left, mid, 0, 0);
        p++;
        p->w[0] = textureWidth;
        p->w[1] = v1;
        p += 2;
        setWords(p, right, mid, 0, 0);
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
        func_002DA610(0, 0);
        func_002DBA28(ch, (u32)packet | 0x80000000);
    }
    func_002DA610(0, 0);

    p = (StripQword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000008;
    p++;
    p->q = 0;
    p->d[0] = 0x70AB400000008001ULL;
    p->d[1] = 0x0EE53531;
    p++;
    setWords(p, red, green, blue, alpha);
    p++;
    p->w[0] = 0;
    p->w[1] = 0;
    p++;
    left = 0x6FF8;
    screenTop = 0x72F8;
    setWords(p, left, screenTop, 0, 0);
    p++;
    p->w[0] = 0x2000;
    p->w[1] = 0x1A00;
    p++;
    right = 0x8FF8;
    bottomEdge = 0x8CF8;
    {
        /* DEBT(ORDER): Keep the lower-right X and Y stores ordered in the final blit packet. */
        volatile StripQword *corner = p;
        corner->w[0] = right;
        corner->w[1] = bottomEdge;
        p->w[2] = 0;
        p->w[3] = 0;
    }
    p++;
    p->d[0] = D_006F2CE0[12];
    p->d[1] = 0x47;
    p++;
    p->d[0] = 0;
    p->d[1] = 0x45;
    func_002DBA28(ch, 0xF0000000);
    func_002DA610(0, 0);
}
