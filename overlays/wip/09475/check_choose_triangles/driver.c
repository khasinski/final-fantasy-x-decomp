#include "common.h"

typedef float Vec[4];
typedef float Matrix[4][4];
typedef struct {
  Matrix *matrix;
  Vec *vertices;
  u16 *indices;
} Hit;
extern void original(void), ovl_09475_choose_triangles(void);
#define WORK ((u8 *)0xa00000)
#define HITS ((Hit *)0xa20000)
#define MATRICES ((Matrix *)0xa22000)
#define VERTICES ((Vec *)0xa26000)
#define INDICES ((u16 *)0xa28000)
#define REPORT ((volatile u32 *)0xb00000)
#define SNAP ((u8 *)0xc00000)
static unsigned trace[2400], events, fixture, rngCount, floatCount;
static int hitCount;
static void entry(unsigned code) { trace[events++] = code; }
static void number(float v) {
  union {
    float f;
    u32 u;
  } t;
  t.f = v;
  entry(t.u);
}
static void vec(const float *p) {
  int i;
  for (i = 0; i < 4; i++)
    number(p[i]);
}
static void mat(Matrix *m) {
  int i;
  for (i = 0; i < 4; i++)
    vec((*m)[i]);
}
static void set_matrix(Matrix *m, float n) {
  int i, j;
  for (i = 0; i < 4; i++)
    for (j = 0; j < 4; j++)
      (*m)[i][j] = i == j ? n : 0.125f * (i + j);
}
void *hook_001038F8(void) {
  entry(0x1038f8);
  return (u8 *)HITS - 0x80000;
}
float hook_002B3DB0(float x) {
  entry(0x2b3db0);
  number(x);
  return x * (float)((fixture + floatCount++) % 17) / 32.0f;
}
int hook_002EFD78(void) {
  unsigned choice;
  entry(0x2efd78);
  choice = fixture & 1 ? 0 : (rngCount * 29 + fixture) % 127;
  rngCount++;
  return choice;
}
void hook_002DD128(Matrix *m) {
  entry(0x2dd128);
  set_matrix(m, 1);
}
void hook_002DD318(Matrix *out, Matrix *in, float angle) {
  entry(0x2dd318);
  mat(in);
  number(angle);
  (*out)[0][0] += angle;
}
void hook_002DCE08(float *out, Matrix *m, float *in) {
  int i;
  entry(0x2dce08);
  mat(m);
  vec(in);
  for (i = 0; i < 4; i++)
    out[i] = in[i] + (*m)[i][i];
}
void hook_002DCE38(Matrix *out, Matrix *a, Matrix *b) {
  int i, j;
  entry(0x2dce38);
  mat(a);
  mat(b);
  for (i = 0; i < 4; i++)
    for (j = 0; j < 4; j++)
      (*out)[i][j] = (*a)[i][j] + (*b)[i][j];
}
void hook_01B03EF8(int x, Matrix *m) {
  entry(0x3ef8);
  entry(x);
  set_matrix(m, 3.0f);
}
void hook_01B039A8(int x, float *p, int y) {
  int i;
  entry(0x39a8);
  entry(x);
  entry(y);
  for (i = 0; i < 4; i++)
    p[i] = (float)(x * 17 + i + y);
}
void hook_01B06FF8(float *out, float *a, float *b) {
  int i;
  entry(0x6ff8);
  vec(a);
  vec(b);
  for (i = 0; i < 4; i++)
    out[i] = b[i] + a[i];
  out[1] = (int)(fixture % 14) - 4;
}
void hook_01B07100(float *out, float *a, float *b) {
  int i;
  entry(0x7100);
  vec(a);
  vec(b);
  for (i = 0; i < 4; i++)
    out[i] = b[i] - a[i];
}
int hook_01B02138(Hit *h, Matrix *m, float *p) {
  entry(0x2138);
  entry((u32)h);
  mat(m);
  vec(p);
  return hitCount;
}
void hook_01B01938(float *out, float *a, float *b, float *c) {
  int i;
  entry(0x1938);
  vec(a);
  vec(b);
  vec(c);
  for (i = 0; i < 4; i++)
    out[i] = a[i] - b[i] + c[i];
}
void hook_01B046E0(int x, int y) {
  entry(0x46e0);
  entry(x);
  entry(y);
}
static void init(unsigned k) {
  int i, j;
  unsigned mask = k / 25;
  fixture = k;
  hitCount = k % 25;
  events = 0;
  rngCount = 0;
  floatCount = 0;
  for (i = 0; i < 2400; i++)
    trace[i] = 0;
  for (i = 0; i < 0x1000; i++)
    WORK[i] = (u8)(i + k);
  *(u8 **)0x1b0a068 = WORK;
  for (i = 0; i < 24; i++) {
    int live = 1;
    Hit *h = &HITS[i];
    set_matrix(&MATRICES[i], i + 1);
    if (hitCount >= 3 && mask % 4 == 1)
      live = i < 3;
    if (hitCount >= 3 && mask % 4 == 2)
      live = i >= hitCount - 3;
    if (hitCount >= 3 && mask % 4 == 3)
      live = (i % 2 == 0) || i < 3;
    h->matrix = &MATRICES[i];
    h->vertices = live ? VERTICES + i * 4 : 0;
    h->indices = INDICES + i * 3;
    for (j = 0; j < 3; j++)
      h->indices[j] = (j + i) % 4;
    for (j = 0; j < 16; j++)
      ((float *)(VERTICES + i * 4))[j] = i * 3 + j * 0.25f;
  }
}
/* Check the effect beyond equivalence. With three or more hits, exactly
 * three available entries must be consumed and every selection must point
 * to its own vertex triplet. Otherwise each part uses its fallback matrix. */
static int valid_selection(unsigned k) {
  unsigned i, j, count = 0, mode = (k / 25) % 4;
  for (i = 0; i < hitCount; i++) {
    int available = hitCount < 3 || mode == 0 || (mode == 1 && i < 3) ||
                    (mode == 2 && i >= hitCount - 3) ||
                    (mode == 3 && ((i & 1) == 0 || i < 3));
    if (available && !HITS[i].vertices)
      count++;
  }
  if (count != (hitCount < 3 ? 0 : 3))
    return 0;
  for (i = 0; i < 3; i++) {
    void **references = (void **)(WORK + 0xcd0 + i * 0x30 + 0x20);
    if (hitCount < 3) {
      if (references[0] != WORK + 0x760 + i * 64)
        return 0;
      for (j = 0; j < 3; j++)
        if (references[1 + j] != WORK + 0x830 + j * 48 + i * 16)
          return 0;
    } else {
      int index = (Matrix *)references[0] - MATRICES;
      if (index < 0 || index >= hitCount || HITS[index].vertices)
        return 0;
      for (j = 0; j < 3; j++)
        if (references[1 + j] != VERTICES + index * 4 + INDICES[index * 3 + j])
          return 0;
    }
  }
  return 1;
}

void runTests(void) {
  int k, pass, i;
  u32 n;
  u8 *out;
  REPORT[0] = 0x1234;
  REPORT[3] = 0x1111;
  while (!REPORT[2000]) {
  }
  for (k = 0; k < 400; k++) {
    for (pass = 0; pass < 2; pass++) {
      REPORT[1] = k;
      REPORT[2] = pass;
      init(k);
      if (pass)
        ovl_09475_choose_triangles();
      else
        original();
      if (pass && k == 399 && REPORT[2001])
        WORK[0xcd1] ^= 1;
      out = SNAP + 0x8000 * pass;
      for (i = 0; i < 0x1000; i++)
        out[i] = WORK[i];
      for (i = 0; i < sizeof(Hit) * 24; i++)
        out[0x1000 + i] = ((u8 *)HITS)[i];
      for (i = 0; i < sizeof(trace); i++)
        out[0x1200 + i] = ((u8 *)trace)[i];
      ((u32 *)(out + 0x3800))[0] = events;
      ((u32 *)(out + 0x3800))[1] = rngCount;
      ((u32 *)(out + 0x3800))[2] = floatCount;
    }
    n = 0;
    for (i = 0; i < 0x380c; i++)
      if (SNAP[i] != SNAP[i + 0x8000]) {
        if (!n)
          REPORT[8 + 2 * k] = i;
        n++;
      }
    REPORT[9 + 2 * k] = valid_selection(k) ? n : 0xffffffff;
  }
  REPORT[0] = 0x600d;
}
