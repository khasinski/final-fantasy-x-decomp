#include "ffx/funcs.h"

typedef union {
    u_long128 q;
    u64 d[2];
    u32 w[4];
    float f[4];
} WarpQword;

extern u64 D_006F2CE0[];

typedef float WarpUV[2];

extern void UPDATE_WARP_UV(float *, float);

#define EMIT_VERTEX(cursor, coords, xpos, ypos) do { \
    (cursor)->f[0] = (coords)[0]; \
    (cursor)->f[1] = (coords)[1]; \
    (cursor)->f[2] = 1.0f; \
    (cursor) += 2; \
    (cursor)->w[0] = (xpos); \
    (cursor)->w[1] = (ypos); \
    (cursor)->w[2] = 0; \
    (cursor)->w[3] = 0; \
    (cursor)++; \
} while (0)

void DRAW_WARP_GRID(float phase, int intensity)
{
    s32 info;
    void *ch;
    WarpQword *p;
    WarpQword *packet;
    WarpUV *uv;
    /* DEBT(REG): Keep x in $5 for the test (x = 0; x < 2; x = next_x). */
    register int x __asm__("$5");
    /* DEBT(REG): Carry the vertical warp-grid index in $16 across rows. */
    register int y __asm__("$16");
    int bottom, right, top, left;
    int next_x;

    func_002DA610(0, 0);
    ch = func_002DB6D8(2);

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

    p->d[0] = D_006F2CE0[4];
    p->d[1] = 0x4CULL;
    p++;

    p->d[0] = D_006F2CE0[12];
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
    func_002DBA28(ch, 0xF0000000);
    func_002DA610(0, 0);

    uv = (WarpUV *)Sg_PacketGetPtr();
    UPDATE_WARP_UV(uv[0], phase);
    for (x = 0; x < 2; x = next_x) {
        next_x = x + 1;
        p = (WarpQword *)((x & 1) == 0 ? 0x70000000 : 0x70002000);
        p->q = 0;
        p->w[0] = 0x7000000D;
        p++;
        p->q = 0;
        p->d[0] = 0x300E400000008004ULL;
        p->d[1] = 0x512;
        {
            WarpQword *colors = p + 2;
            /* DEBT(REG): Keep count in $16 for the test (count = 3; count >= 0; count--). */
            register int count __asm__("$16");
            for (count = 3; count >= 0; count--) {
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
        /* DEBT(REG): Keep right_x in $19 for the assignment from (right << 4) - 8. */
        register int right_x __asm__("$19");
        int next_col_offset;
        WarpUV *column;

        next_x = x + 1;
        right = left + 16;
        right_x = (right << 4) - 8;
        column = uv + x;
        next_col_offset = x * sizeof(WarpUV) + sizeof(WarpUV);
        left_x = (left << 4) - 8;
        /* DEBT(ORDER): Keep column, next_col_offset live across this point. */
        __asm__("" : "+r"(column), "+r"(next_col_offset));
        /* DEBT(ORDER): Keep left_x, right_x live across this point. */
        __asm__("" : "+r"(left_x), "+r"(right_x));
        bottom = 0x73c8;
        top = 0x72f8;
        for (y = 0; y < 32;) {
            /* DEBT(REG): Keep row_offset in $6 for the assignment from y * stride. */
            /* DEBT(REG): Keep the next row byte offset in $7 while addressing the lower two corners. */
            register int row_offset __asm__("$6"), next_row_offset __asm__("$7");
            int stride = 33 * sizeof(WarpUV);
            WarpUV *row, *next_row, *corner;

            p = (WarpQword *)((y & 1) == 0 ? 0x70000000 : 0x70002000);
            /* DEBT(ORDER): Keep y live across this point. */
            __asm__("" : "+r"(y));
            packet = p;
            row_offset = y * stride;
            y++;
            next_row_offset = row_offset + stride;
            /* DEBT(ORDER): Keep row_offset, next_row_offset live across this point. */
            __asm__("" : "+r"(row_offset), "+r"(next_row_offset));
            row = (WarpUV *)((u8 *)uv + row_offset);
            next_row = (WarpUV *)((u8 *)uv + next_row_offset);
            p += 2;
            corner = (WarpUV *)((u8 *)column + row_offset);
            EMIT_VERTEX(p, *corner, left_x, top);
            corner = (WarpUV *)((u8 *)row + next_col_offset);
            EMIT_VERTEX(p, *corner, right_x, top);
            top += 0xd0;
            corner = (WarpUV *)((u8 *)column + next_row_offset);
            EMIT_VERTEX(p, *corner, left_x, bottom);
            corner = (WarpUV *)((u8 *)next_row + next_col_offset);
            EMIT_VERTEX(p, *corner, right_x, bottom);
            bottom += 0xd0;
            func_002DA610(0, 0);
            func_002DBA28(ch, (u32)packet | 0x80000000);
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
    p->d[0] = D_006F2CE0[12];
    p->d[1] = 0x47;
    func_002DBA28(ch, 0xF0000000);
    func_002DA610(0, 0);
}
