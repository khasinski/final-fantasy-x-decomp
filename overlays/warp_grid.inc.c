#include "ffx/dma_channel.h"
#include "ffx/funcs.h"

typedef union {
    u_long128 q;
    u64 d[2];
    u32 w[4];
    float f[4];
} WarpQword;

extern u64 g_GsEnvInitPacket[];

typedef float WarpUV[2];

extern void UPDATE_WARP_UV(float *, float);

static inline void set_uv(WarpQword *p, const float uv[2])
{
    float v;
    p->f[0] = uv[0];
    v = uv[1];
    p->f[2] = 1.0f;
    p->f[1] = v;
}

static inline void set_xy(WarpQword *p, int x, int y)
{
    p->w[1] = y;
    p->w[0] = x;
    p->w[2] = 0;
    p->w[3] = 0;
}

void DRAW_WARP_GRID(float phase, int intensity)
{
    s32 info;
    DmaChannel *ch;
    WarpQword *p;
    WarpQword *packet;
    WarpUV *uv;
    int x;
    register int y __asm__("$16"); /* DEBT(REG): pin to match ee-gcc allocation */
    int bottom;
    int right;
    int top;
    int left;
    int next_x;

    func_002DA610(0, 0);
    ch = sceDmaGetChan(2);

    p = (WarpQword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000011;
    p++;

    Sg_GetDBuffDC(&info);
    {
        s32 field = info;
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

    p->d[0] = g_GsEnvInitPacket[4];
    p->d[1] = 0x4CULL;
    p++;

    p->d[0] = g_GsEnvInitPacket[12];
    p->d[1] = 0x47ULL;

    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008004ULL;
    p->d[1] = 0xE;
    p++;
    p->d[0] = 0x3000D;
    p->d[1] = 0x47;
    p++;
    p->d[0] = 0x067C007FC00AULL;
    p->d[1] = 8;
    p++;
    p->d[0] = 0x664A21A00ULL;
    p->d[1] = 6;
    p++;
    p->d[0] = 0x8000008080ULL;
    p->d[1] = 0x3B;
    sceDmaSend(ch, (void *)0xF0000000U);
    func_002DA610(0, 0);

    uv = Sg_PacketGetPtr();
    UPDATE_WARP_UV(uv[0], phase);
    for (x = 0; x < 2; x = next_x) {
        next_x = x + 1;
        p = (x & 1) == 0 ? (WarpQword *)0x70000000 : (WarpQword *)0x70002000;
        p->q = 0;
        p->w[0] = 0x7000000D;
        p++;
        p->q = 0;
        p->d[0] = 0x300E400000008004ULL;
        p->d[1] = 0x512;
        {
            WarpQword *colors = p + 2;
            for (y = 3; y >= 0; y--) {
                colors->w[0] = intensity;
                colors->w[1] = intensity;
                colors->w[2] = intensity;
                colors->w[3] = 0x80;
                colors += 3;
            }
        }
    }

    left = 0x700;
    for (x = 0; x < 32; x = next_x) {
        int left_x;
        int right_x;
        int next_col_offset;
        WarpUV *column;

        register int right_pixel __asm__("$4"); /* DEBT(REG): pin to match ee-gcc allocation */
        register int left_pixel __asm__("$3") = left; /* DEBT(REG): pin to match ee-gcc allocation */
        int col_offset;
        y = 0;
        next_x = x + 1;
        bottom = 0x73c8;
        right_pixel = left_pixel + 16;
        right = right_pixel;
        col_offset = x * sizeof(WarpUV);
        left_x = (left_pixel << 4) - 8;
        top = 0x72f8;
        column = (WarpUV *)((u8 *)uv + col_offset);
        right_pixel <<= 4;
        right_x = right_pixel - 8;
        next_col_offset = col_offset + sizeof(WarpUV);
        __asm__("" : "+r"(column), "+r"(left_x), "+r"(right_x) : "r"(next_col_offset)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        for (; y < 32;) {
            int row_offset;
            int next_row_offset;
            int stride = 33 * sizeof(WarpUV);
            WarpUV *row, *next_row, *corner;
            float component;
            float u;
            float v;
            p = (y & 1) == 0 ? (WarpQword *)0x70000000 : (WarpQword *)0x70002000;
            packet = p;
            row_offset = y * stride;
            y++;
            corner = (WarpUV *)((u8 *)column + row_offset);
            p += 2;
            u = (*corner)[0];
            row = (WarpUV *)((u8 *)uv + row_offset);
            next_row_offset = y * stride;
            p->f[0] = u;
            v = (*corner)[1];
            p->f[2] = 1.0f;
            corner = (WarpUV *)((u8 *)row + next_col_offset);
            p->f[1] = v;
            next_row = (WarpUV *)((u8 *)uv + next_row_offset);
            p += 2;
            set_xy(p, left_x, top);
            p++;
            set_uv(p, *corner);
            corner = (WarpUV *)((u8 *)column + next_row_offset);
            p += 2;
            p->w[1] = top;
            p->w[0] = right_x;
            top += 0xd0;
            p->w[2] = 0;
            p->w[3] = 0;
            p++;
            set_uv(p, *corner);
            corner = (WarpUV *)((u8 *)next_row + next_col_offset);
            p += 2;
            p->w[1] = bottom;
            p->w[0] = left_x;
            p->w[2] = 0;
            p->w[3] = 0;
            p++;
            p->f[0] = (*corner)[0];
            component = (*corner)[1];
            p->f[2] = 1.0f;
            p->f[1] = component;
            p += 2;
            p->w[0] = right_x;
            p->w[1] = bottom;
            bottom += 0xd0;
            p->w[2] = 0;
            p->w[3] = 0;
            p++;
            func_002DA610(0, 0);
            sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(packet));
        }
        left = right;
    }
    func_002DA610(0, 0);
    p = (WarpQword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000002;
    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008001ULL;
    p->d[1] = 0xE;
    p++;
    p->d[0] = g_GsEnvInitPacket[12];
    p->d[1] = 0x47;
    sceDmaSend(ch, (void *)0xF0000000U);
    func_002DA610(0, 0);
}
