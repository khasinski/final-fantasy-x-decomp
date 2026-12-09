#include "common.h"
#define STATE ((u8 *)0x1b06108)
#define WORD(p, n) (*(u32 *)((u8 *)(p) + (n)))
#define REPORT ((volatile u32 *)0xb00000)
#define SNAP ((u8 *)0xc00000)
extern void original(void), ovl_09215_sequence(void);
static unsigned trace[512], pos, fixture;
static void entry(unsigned id) { trace[pos++] = id; }
static void arg(unsigned v) { trace[pos++] = v; }
static void fl(float f) {
  union {
    u32 u;
    float f;
  } x;
  x.f = f;
  arg(x.u);
}
void hook_01B02938(int a, int b, int c) {
  entry(0x2938);
  arg(a);
  arg(b);
  arg(c);
}
void hook_01B03010(int a, void *b, void *c) {
  entry(0x3010);
  arg(a);
  arg((u32)b);
  arg((u32)c);
}
void hook_01B03F48(void *a, void *b, int c, int d, int e, void *f, float g) {
  entry(0x3f48);
  arg((u32)a);
  arg((u32)b);
  arg(c);
  arg(d);
  arg(e);
  arg((u32)f);
  fl(g);
}
void hook_01B01628(int a, float *b, int c) {
  int i;
  entry(0x1628);
  arg(a);
  arg((u32)b);
  arg(c);
  for (i = 0; i < 4; i++)
    b[i] = (float)(a * 4 + i + c * 8);
}
float hook_01B01500(int a) {
  entry(0x1500);
  arg(a);
  return (float)(a + 2) * 0.125f;
}
int hook_01B013D8(int a) {
  entry(0x13d8);
  arg(a);
  return a + 15;
}
void hook_01B036D0(void *a, void *b, void *c) {
  entry(0x36d0);
  arg((u32)a);
  arg((u32)b);
  arg((u32)c);
}
void hook_01B04C78(float *a, float *b, float *c) {
  entry(0x4c78);
  arg((u32)a);
  arg((u32)b);
  arg((u32)c);
  *a = b[0] - c[0];
}
void hook_01B04D80(float *a, float *b, float *c) {
  entry(0x4d80);
  arg((u32)a);
  arg((u32)b);
  fl(c[0]);
  fl(c[1]);
  fl(c[2]);
}
void **hook_01B044D8(void *a, int b) {
  entry(0x44d8);
  arg((u32)a);
  arg(b);
  return (void **)0x1b09340;
}
void hook_01B054F0(void *a, void *b, float *c) {
  entry(0x54f0);
  arg((u32)a);
  arg((u32)b);
  arg((u32)c);
}
void hook_01B05980(void *a, int b, float f) {
  entry(0x5980);
  arg((u32)a);
  arg(b);
  fl(f);
}
void hook_002DD038(float *r, float *a, float *b) {
  int i;
  entry(0x2dd038);
  arg((u32)a);
  arg((u32)b);
  for (i = 0; i < 4; i++)
    r[i] = i == 0 ? (float)(fixture % 25) - 0.25f : 0;
}
void runTests(void) {
  int k, pass, i, phase, delay, count, index;
  u8 *s, *dest;
  unsigned n;
  REPORT[0] = 0x1234;
  REPORT[3] = 0x1111;
  while (!REPORT[2000]) {
  }
  for (k = 0; k < 480; k++) {
    phase = k % 6 - 1;
    delay = (k / 6) % 5 - 2;
    index = 1 + (k / 30) % 8;
    count = (k / 240) ? index : index + 1;
    for (pass = 0; pass < 2; pass++) {
      REPORT[1] = k;
      REPORT[2] = pass;
      for (i = 0; i < 0x3300; i++)
        STATE[i] = (u8)(i * 13 + k);
      *(s16 *)(STATE + 0x2c) = phase;
      WORD(STATE, 0x24) = delay;
      WORD(STATE, 0x20) = index;
      WORD(0x1b005dc, 0) = count;
      WORD(0x1b09340, 0) = 0x1b06666;
      for (i = 0; i < 512; i++)
        trace[i] = 0;
      pos = 0;
      fixture = k;
      if (pass)
        ovl_09215_sequence();
      else
        original();
      if (pass && k == 479 && REPORT[2001])
        STATE[0x219] ^= 1;
      dest = SNAP + 0x5000 * pass;
      for (i = 0; i < 0x3300; i++)
        dest[i] = STATE[i];
      s = (u8 *)trace;
      for (i = 0; i < sizeof(trace); i++)
        dest[0x3300 + i] = s[i];
      WORD(dest, 0x3b00) = pos;
    }
    n = 0;
    for (i = 0; i < 0x3b04; i++)
      if (SNAP[i] != SNAP[i + 0x5000]) {
        if (!n)
          REPORT[8 + k * 2] = i;
        n++;
      }
    REPORT[9 + k * 2] = n;
  }
  REPORT[0] = 0x600d;
}
