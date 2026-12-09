#include "common.h"
typedef float Vec[4];
typedef Vec Matrix[4];
extern void original(void *, void *, Matrix, Matrix, unsigned long, int);
extern void ovl_09475_textured_mesh(void *, void *, Matrix, Matrix,
                                    unsigned long, int);
#define WORK ((u8 *)0x70000000)
#define MESH ((u8 *)0xa00000)
#define PROJECTED ((u8 *)0xa30000)
#define MODEL ((Matrix *)0xa40000)
#define TEXTURE ((Matrix *)0xa40100)
#define REPORT ((volatile u32 *)0xb00000)
#define SNAP ((u8 *)0xc00000)
#define PACKETS ((u8 *)0xe00000)
#define WORD(p, n) (*(u32 *)((u8 *)(p) + (n)))
#define HALF(p, n) (*(u16 *)((u8 *)(p) + (n)))
static unsigned fixture, sendCount, logSize, logWords[128];
static void logWord(u32 x) { logWords[logSize++] = x; }
static void bytes(volatile u8 *d, volatile u8 *s, unsigned n) {
  while (n--)
    *d++ = *s++;
}
static void clear(volatile u8 *d, unsigned n, unsigned value) {
  while (n--)
    *d++ = value;
}
static void identity(Matrix m) {
  int i, j;
  for (i = 0; i < 4; i++)
    for (j = 0; j < 4; j++)
      m[i][j] = (i == j);
}
void *hook_001038F8(void) {
  logWord(0x1038f8);
  return PROJECTED;
}
void *hook_002DB6D8(int id) {
  logWord(0x2db6d8);
  logWord(id);
  return (void *)0x1000a000;
}
void hook_002DA610(int a, int b) {
  logWord(0x2da610);
  logWord(a);
  logWord(b);
}
void hook_002DBA28(void *ch, void *packet) {
  u8 *bank = (u8 *)((u32)packet & 0x7fffffff);
  unsigned n = 1 + (WORD(bank, 0) & 0xffff);
  logWord(0x2dba28);
  logWord((u32)ch);
  logWord((u32)packet);
  logWord(n);
  if (n > 201 || sendCount >= 16) {
    REPORT[3] = 0xdead;
    for (;;) {
    }
  }
  bytes(PACKETS + sendCount * 0x1000, bank, n * 16);
  sendCount++;
}
void hook_01B05078(Matrix screen, Matrix camera) {
  logWord(0x5078);
  identity(screen);
  identity(camera);
  if (fixture & 0x40)
    camera[3][2] = 0.5f;
}
static int triangle_count(unsigned k) {
  static int counts[] = {0, 1, 18, 19, 20, 21, 39, 40, 41, 60};
  return counts[k % 10];
}
static void init(unsigned k) {
  unsigned i, j, e, group, n = triangle_count(k), mode = (k / 10) % 8;
  unsigned entries = ((k / 80) % 3) + 1;
  fixture = k;
  sendCount = logSize = 0;
  clear((u8 *)logWords, sizeof(logWords), 0);
  clear(MESH, 0x31000, 0);
  clear(WORK, 0x4000, 0x59 ^ k);
  clear(PACKETS, 0x10000, 0x33);
  identity(*MODEL);
  identity(*TEXTURE);
  (*TEXTURE)[3][1] = -0.5f;
  (*TEXTURE)[1][1] = 1.25f;
  if (entries == 3)
    entries = 0;
  HALF(MESH, 4) = entries;
  for (e = 0; e < entries; e++) {
    u8 *sub = MESH + 0x1000 + e * 0x8000, *g = sub + 32;
    Vec *vert = (Vec *)(sub + 0x3000), *norm = (Vec *)(sub + 0x4000);
    Matrix *m = (Matrix *)(sub + 0x5000);
    WORD(MESH, 0x10 + e * 16) = (u32)sub;
    WORD(MESH, 0x14 + e * 16) = (u32)m;
    identity(*m);
    (*m)[3][0] = e * 32;
    WORD(sub, 4) = 32;
    WORD(sub, 8) = 0x3000;
    WORD(sub, 12) = 0x4000;
    HALF(sub, 16) = n;
    HALF(sub, 18) = 12;
    for (i = 0; i < 12; i++) {
      unsigned lane = i % 3, shape = i / 3;
      vert[i][0] = 100 + 8 * (lane == 1);
      vert[i][1] = 100 + 8 * (lane == 0);
      vert[i][2] = 2 + lane;
      vert[i][3] = 1;
      if (shape == 1)
        vert[i][0] = vert[i][0] - 200;
      if (shape == 2)
        vert[i][1] = 4097 + vert[i][1];
      if (shape == 3)
        vert[i][3] = -1;
      for (j = 0; j < 4; j++)
        norm[i][j] = (float)((int)(i % 5) - (int)j) / 4.0f;
    }
    for (group = 0; group < ((k >= 240) ? 2 : 1); group++) {
      unsigned gcount = (k >= 240) ? (group ? n - n / 2 : n / 2) : n;
      int skip = mode == 7 && group == 0;
      HALF(g, 2) = gcount;
      g[1] = skip ? 7 : 16;
      g += 32;
      if (!skip) {
        for (i = 0; i < gcount; i++, g += 28) {
          unsigned shape = mode == 2   ? 1
                           : mode == 3 ? 2
                           : mode == 4 ? 3
                           : mode == 5 ? i % 4
                                       : 0;
          unsigned flip = mode == 1 || (mode == 6 && i % 3 == 0);
          for (j = 0; j < 3; j++) {
            HALF(g, j * 2) = shape * 3 + (flip ? (2 - j) : j);
            HALF(g, 20 + j * 2) = (i + j + e) % 12;
          }
        }
      }
    }
  }
}
/* Independently check the bank flush sizes and accepted triangle count. */
static int valid_packets(unsigned k) {
  unsigned n = triangle_count(k), entries = ((k / 80) % 3) + 1,
           mode = (k / 10) % 8;
  unsigned groups = k >= 240 ? 2 : 1, packet = 1, e, g, i;
  if (entries == 3)
    entries = 0;
  if ((WORD(PACKETS, 0) & 0xFFFF) != 3)
    return 0;
  for (e = 0; e < entries; e++)
    for (g = 0; g < groups; g++) {
      unsigned consumed = 0,
               groupSize = groups == 1 ? n : (g ? n - n / 2 : n / 2);
      for (i = 0; i < groupSize; i++) {
        if (mode == 0 || (mode == 5 && i % 4 == 0) ||
            (mode == 6 && i % 3 != 0) || (mode == 7 && g != 0))
          consumed++;
      }
      while (consumed) {
        unsigned batch = consumed < 20 ? consumed : 20;
        if (packet >= sendCount ||
            WORD(PACKETS + packet * 0x1000, 0) != (0x70000000 | batch * 10))
          return 0;
        consumed -= batch;
        packet++;
      }
    }
  return packet == sendCount;
}
void runTests(void) {
  unsigned k, p, i, n, maxBytes;
  u8 *out;
  REPORT[0] = 0x1234;
  REPORT[3] = 0x1111;
  while (!REPORT[2000]) {
  }
  for (k = 0; k < 480; k++) {
    for (p = 0; p < 2; p++) {
      REPORT[1] = k;
      REPORT[2] = p;
      init(k);
      (p ? ovl_09475_textured_mesh : original)(0, MESH, *MODEL, *TEXTURE,
                                               0x7a54feca89abcdefULL,
                                               (int)(k * 0x7143a7U));
      if (p && k == 479 && REPORT[2001])
        WORK[0x38] ^= 1;
      out = SNAP + p * 0x20000;
      bytes(out, WORK, 0x4000);
      bytes(out + 0x4000, PROJECTED, 12 * 16);
      bytes(out + 0x4100, (u8 *)logWords, sizeof(logWords));
      WORD(out, 0x4300) = logSize;
      WORD(out, 0x4304) = sendCount;
      bytes(out + 0x4400, PACKETS, sendCount * 0x1000);
      maxBytes = 0x4400 + sendCount * 0x1000;
    }
    n = 0;
    for (i = 0; i < maxBytes; i++)
      if (SNAP[i] != SNAP[i + 0x20000]) {
        if (!n)
          REPORT[8 + k * 2] = i;
        n++;
      }
    REPORT[9 + k * 2] = valid_packets(k) ? n : 0xffffffff;
  }
  REPORT[0] = 0x600d;
}
