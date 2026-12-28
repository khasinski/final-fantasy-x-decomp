/* tu_126 0x1787e8-0x17a1b8: low; ~yi (config/tu_map.tsv) */
/* Debug output that writes straight into the displayed frame buffer. The assert function prints file and message to
 * the console, shows them in a box on the screen, and then either ends the program or waits for a pad button; the CD,
 * HDD, memory, character, menu and image code call it. Its text uses the 8x16 font of yi_184EA0.c. An 8x8 text
 * printer, a three-part meter and a matrix dump have no caller. */
#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_psm.h"
#include "ffx/dma_channel.h"
#include "ffx/yi_map.h"
#include "ffx/atel_movie.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"

void yiSetGsPrintDbuff(SgDBuffDc *a, int b) {
    g_YiGsPrintDbuff = a;
    D_0030E9E4 = b;
}

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} YiColor;

typedef struct {
    u64 FBP : 9;
    u64 FBW : 6;
    u64 PSM : 5;
    u64 p0 : 12;
    u64 DBX : 11;
    u64 DBY : 11;
    u64 p1 : 10;
} YiDispfb;

typedef struct {
    unsigned int DX : 12;
    unsigned int DY : 11;
    unsigned int MAGH : 4;
    unsigned int MAGV : 2;
    unsigned int pad0 : 3;
    unsigned int DW : 12;
    unsigned int DH : 11;
    unsigned int pad1 : 9;
} YiDisplay;

static inline void yi_set_gs_reg(R2Qw *p, u64 val, int reg)
{
    p->w[0] = (u32)(val & 0xFFFFFFFFULL);
    p->w[1] = (u32)(val >> 32);
    p->w[2] = reg;
    p->w[3] = 0;
}

extern const u8 g_YiAsciiFont8x8[];
extern R2Qw g_YiPrintGlyphPixels[16][2];
extern R2Qw g_YiGsPacketBuf[];

int yiPrintGs8(const u8 *str, int x0, int y0, int center, const u8 *rgba)
{
    s32 dbuf_idx;
    u32 bg_color;
    int x;
    int y;

    g_YiGsPrintDbuff = Sg_GetDBuffDC(&dbuf_idx);
    x = x0;
    y = y0;
    bg_color = rgba[0] | ((rgba[3] << 24) | ((rgba[2] << 16) | (rgba[1] << 8)));
    if (center != 0) {
        x -= strlen(str) * 4;
    }

    while (*str != 0) {
        if (*str == '\n') {
            x = x0;
            y += 8;
            str++;
        } else {
            const u8 *glyph = g_YiAsciiFont8x8;
            int i;
            R2Qw *pkt;
            R2Qw *p;

            glyph += (*str - 0x20) * 8;

            for (i = 0; i < 8; i++) {
                u8 bits = *glyph++;
                int j;
                for (j = 0; j < 8; j++) {
                    if (bits & 0x80) {
                        g_YiPrintGlyphPixels[i][j / 4].w[j % 4] = 0xFFFFFFFF;
                    } else {
                        g_YiPrintGlyphPixels[i][j / 4].w[j % 4] = bg_color;
                    }
                    bits <<= 1;
                }
            }

            pkt = g_YiGsPacketBuf;
            pkt->w[0] = 0;
            pkt->w[1] = 0x10030000;
            pkt->w[2] = 0x0E;
            pkt->w[3] = 0;
            p = pkt + 1;

            {
                u32 fbp;
                u32 fbw;
                u32 psm;

                if (dbuf_idx & 1) {
                    u64 d = g_YiGsPrintDbuff->disp[1].dispfb.value;
                    fbp = g_YiGsPrintDbuff->disp[1].dispfb.words[0] & 0x1FF;
                    fbw = (int)(d >> 9) & 0x3F;
                    psm = (int)(d >> 15) & 0x1F;
                } else {
                    u64 d = g_YiGsPrintDbuff->disp[0].dispfb.value;
                    fbp = g_YiGsPrintDbuff->disp[0].dispfb.words[0] & 0x1FF;
                    fbw = (int)(d >> 9) & 0x3F;
                    psm = (int)(d >> 15) & 0x1F;
                }
                if (psm == SCE_GS_PSMCT24) {
                    psm = SCE_GS_PSMCT32;
                }

                yi_set_gs_reg(p++, ((u64)fbp << 37) | ((u64)fbw << 48) | ((u64)psm << 56), 0x50);
                yi_set_gs_reg(p++, 0x20000, 0x47);
                yi_set_gs_reg(p++, ((u64)x << 32) | ((u64)y << 48), 0x51);
                yi_set_gs_reg(p++, 8 | ((u64)8 << 32), 0x52);
                yi_set_gs_reg(p++, 0, 0x53);
            }

            pkt->w[0] |= (p - pkt) - 1;

            p->w[1] = 0x08000000;
            p->w[0] = 0x8010;
            p->w[2] = 0;
            p->w[3] = 0;
            p++;

            for (i = 0; i < 16; i++, p++) {
                int j;
                for (j = 0; j < 4; j++) {
                    p->w[j] = g_YiPrintGlyphPixels[i / 2][i % 2].w[j];
                }
            }

            FlushCache(0);
            sceDmaSync(sceDmaGetChan(2), 0, 0x100);
            sceGsSyncPath(0, 0);
            sceDmaSendN(sceDmaGetChan(2), pkt, p - pkt);
            sceGsSyncPath(0, 0);
            sceDmaSync(sceDmaGetChan(2), 0, 0x1000);
            str++;
            x += 8;
        }
    }
    NO_RESULT;
}

extern const u8 g_YiAsciiFont8x16[];

void yiPrintGs(const u8 *str, int x0, int y0, u32 max_cols, u32 max_rows, int center, const u8 *rgba)
{
    s32 dbuf_idx;
    u32 bg_color;
    int x;
    int y;
    u32 cur_col;
    u32 cur_row;

    g_YiGsPrintDbuff = Sg_GetDBuffDC(&dbuf_idx);
    x = x0;
    y = y0;
    cur_col = 0;
    cur_row = 0;
    bg_color = rgba[0] | ((rgba[3] << 24) | ((rgba[2] << 16) | (rgba[1] << 8)));
    if (center != 0) {
        x -= strlen(str) * 4;
    }

    while (*str != 0) {
        if (*str == '\n' || cur_col >= max_cols) {
            if (*str == '\n') {
                str++;
            }
            x = x0;
            y += 16;
            cur_row++;
            cur_col = 0;
            if (cur_row >= max_rows) {
                return;
            }
        } else {
            const u8 *glyph = g_YiAsciiFont8x16;
            int i;
            R2Qw *pkt;
            R2Qw *p;

            if (*str >= 0x20 && *str < 0x7E) {
                glyph += (*str - 0x20) * 16;
            }

            for (i = 0; i < 16; i++) {
                u8 bits = *glyph++;
                int j;
                for (j = 0; j < 8; j++) {
                    if (bits & 0x80) {
                        g_YiPrintGlyphPixels[i][j / 4].w[j % 4] = 0xFFFFFFFF;
                    } else {
                        g_YiPrintGlyphPixels[i][j / 4].w[j % 4] = bg_color;
                    }
                    bits <<= 1;
                }
            }

            pkt = g_YiGsPacketBuf;
            pkt->w[0] = 0;
            pkt->w[1] = 0x10030000;
            pkt->w[2] = 0x0E;
            pkt->w[3] = 0;
            p = pkt + 1;

            {
                u32 fbp;
                u32 fbw;
                u32 psm;

                if (dbuf_idx & 1) {
                    u64 d = g_YiGsPrintDbuff->disp[1].dispfb.value;
                    fbp = g_YiGsPrintDbuff->disp[1].dispfb.words[0] & 0x1FF;
                    fbw = (int)(d >> 9) & 0x3F;
                    psm = (int)(d >> 15) & 0x1F;
                } else {
                    u64 d = g_YiGsPrintDbuff->disp[0].dispfb.value;
                    fbp = g_YiGsPrintDbuff->disp[0].dispfb.words[0] & 0x1FF;
                    fbw = (int)(d >> 9) & 0x3F;
                    psm = (int)(d >> 15) & 0x1F;
                }
                if (psm == SCE_GS_PSMCT24) {
                    psm = SCE_GS_PSMCT32;
                }

                yi_set_gs_reg(p++, ((u64)fbp << 37) | ((u64)fbw << 48) | ((u64)psm << 56), 0x50);
                yi_set_gs_reg(p++, 0x20000, 0x47);
                yi_set_gs_reg(p++, ((u64)x << 32) | ((u64)y << 48), 0x51);
                yi_set_gs_reg(p++, 8 | ((u64)16 << 32), 0x52);
                yi_set_gs_reg(p++, 0, 0x53);
            }

            pkt->w[0] |= (p - pkt) - 1;

            p->w[1] = 0x08000000;
            p->w[0] = 0x8020;
            p->w[2] = 0;
            p->w[3] = 0;
            p++;

            for (i = 0; i < 32; i++, p++) {
                int j;
                for (j = 0; j < 4; j++) {
                    p->w[j] = g_YiPrintGlyphPixels[i / 2][i % 2].w[j];
                }
            }

            FlushCache(0);
            sceDmaSync(sceDmaGetChan(2), 0, 0x100);
            sceGsSyncPath(0, 0);
            sceDmaSendN(sceDmaGetChan(2), pkt, p - pkt);
            sceGsSyncPath(0, 0);
            sceDmaSync(sceDmaGetChan(2), 0, 0x1000);
            str++;
            x += 8;
            cur_col++;
        }
    }
}

extern const YiColor g_YiAssertTextColor;
extern const YiColor g_YiAssertFrameColor;
extern char g_YiAssertBannerStr[];
extern char g_YiAssertFileFmt[];
extern char g_YiAssertMsgBeginStr[];
extern char g_YiAssertMsgEndStr[];
extern char g_YiAssertAbortMsg[];
extern char g_YiAssertTitleStr[];

extern const YiColor g_YiColorTransGray;
extern const YiColor g_YiColorTransDarkGray;
extern const YiColor g_YiColorTransGreen;
extern const YiColor g_YiColorTransRed;
extern const YiColor g_YiColorTransBlue;

extern int vsprintf(char *buf, const char *fmt, va_list ap);
extern void sceGsResetPath(void);
extern int scePadRead(int port, int slot, u8 *buf);
extern void func_002EA328(int status) __attribute__((noreturn));

#define YI_VA_START(ap, last) VA_START_SLOTS(ap, last, 5)

#define YI_GS_RGBAQ(r, g, b, a, q) \
    ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))

static inline void yi_set_gs_xyz(R2Qw *p, u32 x, u32 y, u32 z, int reg)
{
    u64 val = (u64)x | ((u64)y << 16);
    val |= (u64)z << 32;
    p->w[0] = (u32)(val & 0xFFFFFFFFULL);
    p->w[1] = (u32)(val >> 32);
    p->w[2] = reg;
    p->w[3] = 0;
}

static inline void yi_set_gs_xyz_s(R2Qw *p, u32 x, s64 y, u32 z, int reg)
{
    u64 val = (u64)x | ((u64)y << 16);
    val |= (u64)z << 32;
    p->w[0] = (u32)(val & 0xFFFFFFFFULL);
    p->w[1] = (u32)(val >> 32);
    p->w[2] = reg;
    p->w[3] = 0;
}

static inline void yi_set_gs_reg32(R2Qw *p, u32 lo, u32 hi, int reg)
{
    p->w[0] = lo;
    p->w[1] = hi;
    p->w[2] = reg;
    p->w[3] = 0;
}

static inline void yi_set_gs_rgbaq(R2Qw *p, YiColor *c, u32 q)
{
    yi_set_gs_reg(p, YI_GS_RGBAQ(c->r, c->g, c->b, c->a, q), 1);
}

#define YI_GS_XYZ(x, y, z) \
    ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32))

void yiAssert(int cont, char *file, char *fmt, ...)
{
  va_list ap;
  char buf[0x1000];
  SgSmode2 smode2;
  u8 pad[0x20];
  YiColor clear;
  YiColor black = {0, 0, 0, 0xFF};
  YiColor fg;
  YiColor frame;
  struct
  {
    YiDispfb dispfb;
    YiDisplay display;
  } fbd;
  s32 dbuf;
  int x0;
  int y0;
  int i;
  int cx;
  int cy;
  int n;
  u32 fbp;
  u32 fbw;
  u32 psm;
  int key;
  R2Qw *pkt;
  R2Qw *p;
  fg = g_YiAssertTextColor;
  frame = g_YiAssertFrameColor;
#if !defined(FFX_TARGET_JP) && !defined(FFX_TARGET_JP_INTL) && !defined(FFX_TARGET_USA) && \
    !defined(FFX_TARGET_OCT26) && !defined(FFX_TARGET_SEP28) && !defined(FFX_TARGET_OPM) && \
    !defined(FFX_TARGET_EUDEMO) && !defined(FFX_TARGET_EUBETA)
  /* PAL and Korean International print once and wait 120 fields before the first break. */
  printf(g_YiAssertBannerStr);
  printf(g_YiAssertFileFmt, file);
  printf(g_YiAssertMsgBeginStr);
  HOST_ONLY(va_start(ap, fmt);)
  vprintf(fmt, ap); /* original bug: ap is used before va_start */
  HOST_ONLY(va_end(ap);)
  printf(g_YiAssertMsgEndStr);
  for (i = 0x77; i >= 0; i--)
  {
    sceGsSyncV(0);
  }
#endif

  BREAK();
  g_YiGsPrintDbuff = Sg_GetDBuffDC(&dbuf);
  YI_VA_START(ap, fmt);
  printf(g_YiAssertBannerStr);
  printf(g_YiAssertFileFmt, file);
  printf(g_YiAssertMsgBeginStr);
  vprintf(fmt, ap);
  printf(g_YiAssertMsgEndStr);
  if (g_YiGsPrintDbuff == 0)
  {
    if (cont == 0)
    {
      return;
    }
    printf(g_YiAssertAbortMsg);
    func_002EA328(1);
  }
  sceGsSyncPath(0, 0);
  sceGsResetPath();
  pkt = g_YiGsPacketBuf;
  pkt->w[0] = 0x8000;
  pkt->w[1] = 0x10030000;
  pkt->w[2] = 0xE;
  pkt->w[3] = 0;
  p = pkt + 1;
  if (dbuf & 1)
  {
    fbd.dispfb.FBP = g_YiGsPrintDbuff->disp[1].dispfb.words[0] & 0x1FF;
    fbd.dispfb.FBW = ((int) (g_YiGsPrintDbuff->disp[1].dispfb.value >> 9)) & 0x3F;
    fbd.dispfb.PSM = ((int) (g_YiGsPrintDbuff->disp[1].dispfb.value >> 15)) & 0x1F;
    smode2 = g_YiGsPrintDbuff->disp[1].smode2.raw;
  }
  else
  {
    fbd.dispfb.FBP = g_YiGsPrintDbuff->disp[0].dispfb.words[0] & 0x1FF;
    fbd.dispfb.FBW = ((int) (g_YiGsPrintDbuff->disp[0].dispfb.value >> 9)) & 0x3F;
    fbd.dispfb.PSM = ((int) (g_YiGsPrintDbuff->disp[0].dispfb.value >> 15)) & 0x1F;
    smode2 = g_YiGsPrintDbuff->disp[0].smode2.raw;
  }
  {
    u64 d = *((u64 *) (&fbd.dispfb));
    fbp = (*((u32 *) (&fbd.dispfb))) & 0x1FF;
    fbw = ((int) (d >> 9)) & 0x3F;
    psm = ((int) (d >> 15)) & 0x1F;
  }
  cx = fbw * 32;
  cy = (((int) (g_YiGsPrintDbuff->disp[0].display >> 44)) & 0x7FF) >> 1;
  y0 = cy - 0xC0;
  x0 = cx - 0xC0;
  yi_set_gs_reg(p++, (((u64) fbp) | (((u64) fbw) << 16)) | (((u64) psm) << 24), GS_REG_FRAME_1);
  yi_set_gs_reg(p++, 0, GS_REG_XYOFFSET_1);
  yi_set_gs_reg(p++, 0x20000, 0x47);
  yi_set_gs_reg(p++, 6, 0);
  yi_set_gs_rgbaq(p++, &frame, 1);
  yi_set_gs_reg(p++, YI_GS_XYZ((u32)((cx - 0xC1) << 4), (u32)((cy - 0xC1) << 4), 0x800000), 0xD);
  yi_set_gs_reg(p++, YI_GS_XYZ((u32)((cx + 0xC1) << 4), (u32)((cy + 0xC1) << 4), 0x800000), 5);
  yi_set_gs_rgbaq(p++, &fg, 1);
  yi_set_gs_reg(p++, YI_GS_XYZ((u32)((x0) << 4), (u32)((y0) << 4), 0x800000), 0xD);
  yi_set_gs_reg(p++, YI_GS_XYZ((u32)((cx + 0xC0) << 4), (u32)((cy + 0xC0) << 4), 0x800000), 5);
  yi_set_gs_rgbaq(p++, &black, 1);
  yi_set_gs_reg(p++, YI_GS_XYZ((u32)((cx - 0xB8) << 4), (u32)((cy - 0xA0) << 4), 0x800000), 0xD);
  yi_set_gs_reg(p++, YI_GS_XYZ((u32)((cx + 0xB8) << 4), (u32)((cy - 0x90) << 4), 0x800000), 5);
  yi_set_gs_rgbaq(p++, &black, 1);
  yi_set_gs_reg(p++, YI_GS_XYZ((u32)((cx - 0xB8) << 4), (u32)((cy - 0x80) << 4), 0x800000), 0xD);
  yi_set_gs_reg(p++, YI_GS_XYZ((u32)((cx + 0xB8) << 4), (u32)((cy + 0xB0) << 4), 0x800000), 5);
  n = p - pkt;
  pkt->w[0] |= n - 1;
  FlushCache(0);
  sceDmaSync(sceDmaGetChan(2), 0, 0x100);
  sceGsSyncPath(0, 0);
  sceDmaSendN(sceDmaGetChan(2), pkt, n);
  sceGsSyncPath(0, 0);
  sceDmaSync(sceDmaGetChan(2), 0, 0x100);
  yiPrintGs(g_YiAssertTitleStr, cx, cy - 0xB8, 0x2E, 1, 1, (u8 *) (&fg));
  clear.r = 0;
  clear.g = 0;
  clear.b = 0;
  clear.a = 0;
  if (file != 0)
  {
    if (((u32) strlen(file)) >= 0x2F)
    {
      file[0x2E] = 0;
    }
    yiPrintGs(file, cx - 0xB8, cy - 0xA0, 0x2E, 1, 0, (u8 *) &black);
  }
  if (fmt != 0)
  {
    vsprintf(buf, fmt, ap);
    yiPrintGs(buf, x0 + 8, y0 + 0x40, 0x2E, 0x13, 0, (u8 *) &black);
  }
  if (cont != 0)
  {
    for (i = 0x77; i >= 0; i--)
    {
      sceGsSyncV(0);
    }

    while (1)
    {
      if (scePadRead(0, 0, pad) > 0)
      {
        key = ((pad[2] << 8) | pad[3]) ^ 0xFFFF;
      }
      else
      {
        key = 0;
      }
      if (key != 0)
      {
        break;
      }
      sceGsSyncV(0);
    }

    return;
  }
  for (i = 0x77; i >= 0; i--)
  {
    sceGsSyncV(0);
  }

  BREAK();
  func_002EA328(1);
}

void yiDrawThreeSegmentMeter(R2Qw *buf, u32 v1, u32 v2, u32 v3, int flag)
{
    YiColor back = {0, 0, 0, 0x60};
    YiColor gray = g_YiColorTransGray;
    YiColor dark = g_YiColorTransDarkGray;
    YiColor green = g_YiColorTransGreen;
    YiColor red = g_YiColorTransRed;
    YiColor blue = g_YiColorTransBlue;
    int x0 = 1808;
    int y = flag ? 2240 : 2144;
    int z = 0x800000;
    u32 w = 480;
    u32 h = 8;
    R2Qw *p;
    int shift;
    u32 i;
    int n;

    buf->w[0] = 0x8000;
    buf->w[1] = 0x11030000;
    buf->w[2] = 0xE;
    buf->w[3] = 0;
    p = buf + 1;
    yi_set_gs_reg(p++, 0x20000, 0x47);
    yi_set_gs_reg(p++, 0x44, 0x42);
    yi_set_gs_rgbaq(p++, &dark, 1);
    yi_set_gs_reg(p++, 0x46, 0);
    yi_set_gs_reg(p++, YI_GS_XYZ((x0 - 4) << 4, (y - 1) << 4, z), 0xD);
    yi_set_gs_reg(p++, YI_GS_XYZ((x0 + w + 4) << 4, (y + h + 1) << 4, z), 5);
    shift = 0;
    while ((v1 >> shift) >= w || (v2 >> shift) >= w || (v3 >> shift) >= w) {
        shift++;
    }

    for (i = 260; (i >> shift) < w; i += 260) {
        yi_set_gs_reg(p++, 1, 0);
        yi_set_gs_rgbaq(p++, &gray, 1);
        yi_set_gs_reg(p++, YI_GS_XYZ((x0 + (i >> shift)) << 4, y << 4, z), 0xD);
        yi_set_gs_reg(p++, YI_GS_XYZ((x0 + (i >> shift)) << 4, (y + h) << 4, z), 5);
    }
    yi_set_gs_reg(p++, 6, 0);
    yi_set_gs_rgbaq(p++, &blue, 1);
    yi_set_gs_reg(p++, YI_GS_XYZ(x0 << 4, (y + 2) << 4, z), 0xD);
    yi_set_gs_reg(p++, YI_GS_XYZ((x0 + (v1 >> shift)) << 4, (y + 4) << 4, z), 5);
    yi_set_gs_rgbaq(p++, &green, 1);
    yi_set_gs_reg(p++, YI_GS_XYZ((x0 + (v1 >> shift)) << 4, (y + 4) << 4, z), 0xD);
    yi_set_gs_reg(p++, YI_GS_XYZ((x0 + (v2 >> shift)) << 4, (y + 6) << 4, z), 5);
    yi_set_gs_rgbaq(p++, &red, 1);
    yi_set_gs_reg(p++, YI_GS_XYZ((x0 + (v2 >> shift)) << 4, (y + 6) << 4, z), 0xD);
    yi_set_gs_reg(p++, YI_GS_XYZ((x0 + (v3 >> shift)) << 4, (y + 8) << 4, z), 5);
    n = p - buf;
    buf->w[0] |= n - 1;
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceDmaSendN(sceDmaGetChan(2), buf, n);
}


void yiDumpMatrix(float (*m)[4])
{
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            printf(g_YiMatrixElemFmt, fptodp(m[i][j]));
        }
        printf(g_YiDumpMatrixNewlineStr);
    }
    printf(g_YiDumpMatrixNewlineStr);
}
