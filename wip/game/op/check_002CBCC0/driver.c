#include "common.h"

extern u32 original(u8 *, u8 *, int, u32),
    opPrimitiveDraw(u8 *, u8 *, int, u32);
/* DEBT(ORDER): Preserve the compiler-visible volatile access at this point. */
#define W(addr) (*(volatile u32 *)(addr))
/* DEBT(ORDER): Preserve the compiler-visible volatile access at this point. */
#define F(addr) (*(volatile float *)(addr))
#define MODEL ((u8 *)0xa00000)
#define REQ ((u8 *)0xa02000)
#define POS ((u8 *)0xa04000)
#define INPUT ((u8 *)0xa05000)
#define MAT ((u8 *)0xa06000)
#define WORK ((u8 *)0x70000000)
#define REPT ((volatile u32 *)0xb00000)
#define RECORD ((u8 *)0xc00000)
static void fill(volatile u8 *p, int n, u8 x) {
  while (n-- > 0)
    *p++ = x;
}
static void copy(volatile u8 *d, volatile u8 *s, int n) {
  while (n-- > 0)
    *d++ = *s++;
}
static unsigned seq[32], nevents;
u8 *returnRequest(u8 *m, u8 *r, u8 *w) {
  seq[nevents++] = 0xa1;
  return r;
}
void recordSync(void) { seq[nevents++] = 0xa2; }
void recordSend(unsigned ch, void *p) {
  seq[nevents++] = ch;
  seq[nevents++] = (u32)p;
}
void recordPrint(void *p) { seq[nevents++] = 0xa3; }
void recordExit(int x) { seq[nevents++] = 0xa4; }
void *memcpy(void *d, const void *s, unsigned n) {
  copy(d, (u8 *)s, n);
  return d;
}
void *memset(void *d, int c, unsigned n) {
  fill(d, n, c);
  return d;
}
static void init(unsigned t, unsigned n, unsigned fmt, unsigned cull,
                 unsigned second, unsigned mode) {
  unsigned i, j, nv = t & 4 ? 4 : 3,
                 stride = t & 4 ? (t & 2 ? 40 : 24) : (t & 2 ? 32 : 20);
  u8 *cmd = MODEL + 0x100, *r = cmd + 16;
  fill(MODEL, 0x8000, 0);
  fill(WORK, 0x1800, 0);
  fill((u8 *)0x6f2e60, 32, 0);
  fill((u8 *)0x4f43a0, 0x60, 0);
  fill((u8 *)0x6f2ce0, 128, 0);
  fill((u8 *)seq, sizeof(seq), 0);
  nevents = 0;
  W(0x703f20) = (u32)WORK;
  W(0x4f3f80) = 0;
  W(0x3f395c) = 7;
  for (i = 0; i < 16; i++)
    W(0x3f3900 + 4 * i) = 1 << i;
  W(MODEL + 4) = 0x100;
  *(u16 *)(MODEL + 0x12) = nv;
  W(REQ + 4) = (u32)POS;
  W(REQ + 0x20) = (u32)MAT;
  W(REQ + 0x38) = (u32)INPUT;
  W(REQ + 0x44) = second ? (u32)(MAT + 64) : 0;
  W(REQ + 0x18) = 0x90807060;
  W(REQ + 0x1c) = 0x01050309;
  W(REQ + 0x10) = 0x1010;
  W(REQ + 0x14) = -0x220;
  W(REQ) = fmt ? 0x400 : 0;
  W(WORK + 0x300) = cull ? 0x10 : 0;
  W(WORK + 0x334) = 0xADA41234;
  W(WORK + 0x100) = 0x70000000;
  for (i = 0; i < 4; i++) {
    F(MAT + i * 20) = 1;
    F(MAT + 64 + i * 20) = 1;
  }
  F(0x4f43a0 + 0x3c) = 100;
  F(0x4f43a0 + 0x4c) = 100;
  F(0x4f43a0 + 0x5c) = 100;
  for (i = 0; i < nv; i++)
    for (j = 0; j < 3; j++) {
      int value = j == 0 ? (i & 1) * 10 : j == 1 ? (i >> 1) * 10 : 3;
      if (fmt)
        F(INPUT + 16 * i + j * 4) = value;
      else
        ((s16 *)INPUT)[3 * i + j] = value;
    }
  if (mode == 1)
    F(MAT + 48) = 500.0f;
  if (mode == 2)
    F(MAT + 52) = -500.0f;
  if (mode == 3)
    F(MAT + 60) = 3.7f;
  if (mode == 4)
    F(MAT + 60) = 0.0f;
  if (mode == 5) {
    F(MAT + 60) = -8.0f;
    F(MAT + 12) = 0.25f;
    F(MAT + 28) = -0.125f;
  }
  if (mode == 6)
    F(MAT + 20) = -1;
  cmd[1] = t;
  *(u16 *)(cmd + 2) = n;
  for (i = 0; i < n; i++, r += stride)
    for (j = 0; j < nv; j++) {
      W(r + j * 4) = 0xEC103201 + j * 0x10304;
      ((u16 *)(r + 4 * nv))[j] = j;
      if (t & 2)
        W(r + (nv == 4 ? 24 : 20) + 4 * j) = 0xFFF01020 + j;
    }
  if (mode == 7) {
    r[1] = 1 + (t & 6);
  } else if (mode == 8) {
    unsigned other = t ^ 4, on = other & 4 ? 4 : 3,
             os = other & 4 ? (other & 2 ? 40 : 24) : (other & 2 ? 32 : 20);
    r[1] = other;
    *(u16 *)(r + 2) = 1;
    r += 16;
    for (i = 0; i < on; i++) {
      W(r + i * 4) = 0x80808080;
      ((u16 *)(r + on * 4))[i] = i % nv;
    }
    r[os + 1] = 0xff;
  } else
    r[1] = 0xff;
}
void runTests(void) {
  unsigned k, pass, i, n, ret, ndiff;
  u8 *snap;
  REPT[0] = 0x1234;
  for (k = 0; k < 576; k++) {
    unsigned type = (k & 3) * 2;
    n = (k >> 2) & 3;
    n = n == 3 ? 9 : n;
    /* Both implementations start from the same emulated memory image. */
    for (pass = 0; pass < 2; pass++) {
      init(type, n, k & 16, k & 32, k & 8, k >> 6);
      REPT[1] = k;
      REPT[2] = pass;
      REPT[3] = 0x1111;
      while (REPT[2000] != 1) {
      }
      ret = (pass ? opPrimitiveDraw : original)(MODEL, REQ, 7, 0x12345678);
      if (pass && k == 575 && REPT[2001] == 1)
        WORK[0x4ab] ^= 0x40;
      REPT[3] = 0x2222;
      snap = RECORD + pass * 0x3000;
      copy(snap, WORK, 0x1800);
      /* The handwritten routine spills s0..s2 to these three quadwords. */
      fill(snap + 0x3d0, 48, 0);
      copy(snap + 0x1800, REQ, 128);
      copy(snap + 0x1880, POS, 64);
      copy(snap + 0x18c0, (u8 *)seq, 128);
      copy(snap + 0x1940, (u8 *)0x6f2e60, 32);
      W(snap + 0x1960) = ret;
      W(snap + 0x1964) = nevents;
      W(snap + 0x1968) = W(0x4f3f80);
      W(snap + 0x196c) = W(0x703f24);
      while (W(0x1000a000) & 0x100) {
      }
      W(snap + 0x1970) = W(0x1000a000);
      W(snap + 0x1974) = W(0x1000a020);
      W(snap + 0x1978) = W(0x1000a030);
      W(snap + 0x197c) = W(0x1000e000);
    }
    ndiff = 0;
    for (i = 0; i < 0x1980; i++)
      if (RECORD[i] != RECORD[0x3000 + i]) {
        if (ndiff == 0)
          REPT[8 + k * 2] = i;
        ndiff++;
      }
    REPT[9 + k * 2] = ndiff;
  }
  REPT[0] = 0x600d;
}
