#include "ffx/gs_prim.h"
#include "shared/draw/packet/gs_packet.h"

extern u64 g_GsEnvInitPacket[];

typedef float WarpUV[2];

/* The picture is copied into a frame buffer of its own, which is then the texture of the grid. */
#define PICTURE_WIDTH 512
#define PICTURE_HEIGHT 416
#define COPY_FRAME 0xD0                     /* in pages */
#define COPY_TEXTURE (COPY_FRAME * 0x20)    /* the same place in blocks */
#define COPY_TEST SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1)

/* GS coordinates of the picture in pixels, and a place in the 1/16 pixels of XYZ2, half a pixel before the pixel. */
#define PICTURE_LEFT 0x700
#define PICTURE_TOP 0x730
#define GS_PIXEL(pixel) (((pixel) << 4) - 8)

#define GRID_CELLS 32
#define CELL_WIDTH (PICTURE_WIDTH / GRID_CELLS)
#define CELL_HEIGHT (PICTURE_HEIGHT / GRID_CELLS)

extern void UPDATE_WARP_UV(float *, float);

static inline void set_uv(Qword *p, const float uv[2])
{
    float v;
    p->f[0] = uv[0];
    v = uv[1];
    p->f[2] = 1.0f;
    p->f[1] = v;
}

static inline void set_xy(Qword *p, int x, int y)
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
    Qword *p;
    Qword *packet;
    WarpUV *uv;
    int x;
    int y;
    int bottom;
    int right;
    int top;
    int left;
    int next_x;
    int next_y;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    /* The copy: one sprite whose texture is one of the two frame buffers of the picture. */
    p = GS_PACKET;
    p->q = 0;
    p->w[0] = DMA_TAG_END(17);
    p++;

    Sg_GetDBuffDC(&info);
    {
        s32 field = info;
        s32 tbp;

        p->q = 0;
        p->d[0] = SCE_GIF_SET_TAG(1, 1, 1, SCE_GS_SET_PRIM(GS_PRIM_SPRITE, 0, 1, 0, 0, 0, 1, 0, 0), 0, 11);
        p->d[1] = GIF_REGS4(GIF_REG_AD, GIF_REG_AD, GIF_REG_TEX0_1, GIF_REG_UV) |
                  (GIF_REGS4(GIF_REG_RGBAQ, GIF_REG_XYZ2, GIF_REG_UV, GIF_REG_XYZ2) << 16) |
                  (GIF_REGS3(GIF_REG_AD, GIF_REG_AD, GIF_REG_AD) << 32);
        p++;

        p->d[0] = SCE_GS_SET_FRAME(COPY_FRAME, 8, SCE_GS_PSMCT16S, 0);
        p->d[1] = GS_REG_FRAME_1;
        p++;

        p->d[0] = COPY_TEST;
        p->d[1] = GS_REG_TEST_1;
        p++;

        if (field & 1) {
            tbp = 0;
        } else {
            tbp = 0xD00;
        }
        p->d[0] = SCE_GS_SET_TEX0(tbp, 8, 0, 9, 9, 0, 0, 0, 0, 0, 0, 0);
        p++;
    }

    p->w[0] = 0;
    p->w[1] = 0;
    p++;

    p->w[0] = 128;
    p->w[1] = 128;
    p->w[2] = 128;
    p->w[3] = 128;
    p++;

    p->w[0] = GS_PIXEL(PICTURE_LEFT);
    p->w[1] = GS_PIXEL(PICTURE_TOP);
    p->w[2] = 0;
    p->w[3] = 0;
    p++;

    p->w[0] = PICTURE_WIDTH << 4;
    p->w[1] = PICTURE_HEIGHT << 4;
    p++;

    p->w[0] = GS_PIXEL(PICTURE_LEFT + PICTURE_WIDTH);
    p->w[1] = GS_PIXEL(PICTURE_TOP + PICTURE_HEIGHT);
    p->w[2] = 0;
    p->w[3] = 0;
    p++;

    p->d[0] = 0;
    p->d[1] = GS_REG_TEXFLUSH;
    p++;

    p->d[0] = g_GsEnvInitPacket[GS_ENV_FRAME];
    p->d[1] = GS_REG_FRAME_1;
    p++;

    p->d[0] = g_GsEnvInitPacket[GS_ENV_TEST];
    p->d[1] = GS_REG_TEST_1;
    p++;

    /* The registers for the grid. */
    p->q = 0;
    p->d[0] = SCE_GIF_SET_TAG(4, 1, 0, 0, 0, 1);
    p->d[1] = GIF_REG_AD;
    p++;
    GS_PACKET_ADD(p, COPY_TEST, GS_REG_TEST_1);
    GS_PACKET_ADD(p, SCE_GS_SET_CLAMP(2, 2, 0, PICTURE_WIDTH - 1, 0, PICTURE_HEIGHT - 1), GS_REG_CLAMP_1);
    GS_PACKET_ADD(p, SCE_GS_SET_TEX0(COPY_TEXTURE, 8, SCE_GS_PSMCT16S, 9, 9, 1, 0, 0, 0, 0, 0, 0), GS_REG_TEX0_1);
    GS_PACKET_ADD(p, SCE_GS_SET_TEXA(128, 1, 128), GS_REG_TEXA);
    GS_PACKET_SEND(ch);

    uv = Sg_PacketGetPtr();
    UPDATE_WARP_UV(uv[0], phase);

    /* A cell is a strip of four corners. The colours stay in both banks, the loop below writes the rest. */
    for (x = 0; x < 2; x = next_x) {
        next_x = x + 1;
        p = SCRATCHPAD_BANK(x & 1);
        p->q = 0;
        p->w[0] = DMA_TAG_END(13);
        p++;
        p->q = 0;
        p->d[0] = SCE_GIF_SET_TAG(4, 1, 1, SCE_GS_SET_PRIM(GS_PRIM_TRIANGLE_STRIP, 1, 1, 0, 0, 0, 0, 0, 0), 0, 3);
        p->d[1] = GIF_REGS3(GIF_REG_ST, GIF_REG_RGBAQ, GIF_REG_XYZ2);
        {
            Qword *colors = p + 2;
            for (y = 3; y >= 0; y--) {
                colors->w[0] = intensity;
                colors->w[1] = intensity;
                colors->w[2] = intensity;
                colors->w[3] = 128;
                colors += 3;
            }
        }
    }

    left = PICTURE_LEFT;
    for (x = 0; x < GRID_CELLS; x = next_x) {
        int left_x;
        int right_x;
        int next_col_offset;
        WarpUV *column;

        int col_offset;
        y = 0;
        next_x = x + 1;
        left_x = GS_PIXEL(left);
        right = left + CELL_WIDTH;
        bottom = GS_PIXEL(PICTURE_TOP + CELL_HEIGHT);
        col_offset = x * sizeof(WarpUV);
        column = (WarpUV *)((u8 *)uv + col_offset);
        top = GS_PIXEL(PICTURE_TOP);
        right_x = GS_PIXEL(right);
        next_col_offset = col_offset + sizeof(WarpUV);
        for (; y < GRID_CELLS; y = next_y) {
            int row_offset;
            int next_row_offset;
            int stride = (GRID_CELLS + 1) * sizeof(WarpUV);
            WarpUV *row, *next_row, *corner;
            float component;
            float u;
            float v;
            p = SCRATCHPAD_BANK(y & 1);
            packet = p;
            row_offset = y * stride;
            next_y = y + 1;
            corner = (WarpUV *)((u8 *)column + row_offset);
            p += 2;
            u = (*corner)[0];
            row = (WarpUV *)((u8 *)uv + row_offset);
            next_row_offset = next_y * stride;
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
            top += CELL_HEIGHT << 4;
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
            bottom += CELL_HEIGHT << 4;
            p->w[2] = 0;
            p->w[3] = 0;
            p++;
            sceGsSyncPath(0, 0);
            sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(packet));
        }
        left = right;
    }
    sceGsSyncPath(0, 0);

    GS_PACKET_BEGIN(p, 1);
    GS_PACKET_ADD(p, g_GsEnvInitPacket[GS_ENV_TEST], GS_REG_TEST_1);
    GS_PACKET_SEND(ch);
}
