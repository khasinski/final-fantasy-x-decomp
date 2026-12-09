/* Native GIF packet and culling fixture. VU outputs carry distinctive face IDs. */

#define _GNU_SOURCE
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint8_t u8;
typedef int8_t s8;
typedef uint16_t u16;
typedef int16_t s16;
typedef uint32_t u32;
typedef int32_t s32;
typedef unsigned __int128 u_long128;
#define COMMON_H
#define VU0_H
#define FFX_P1_OVERLAY_H
#define FFX_TEXTURED_MESH_MATRIX_H
typedef struct P1Chr P1Chr;
int Ch_TextureLoadImage(P1Chr *, int);
void func_0010D4D8(P1Chr *, int);
int Ch_TextureSetImageBase(P1Chr *, int, int);
int Ch_TextureSetClutBase(P1Chr *, int, int);
static int ri, stage, alpha_value;
static void capture(int vf, void *dst);
static void load(int vf, const void *src);
#define VU0_OP(op) ((void)0)
#define VU0_QMTC2(vf, v) ((void)0)
#define VU0_CTC2(vf, v) ((void)0)
#define VU0_CFC2(v, vf) ((v) = (ri % 5 == 1 ? 192 : 0))
#define VU0_LQC2(vf, off, p) load(vf, (const char *)(p) + off)
#define VU0_SQC2(vf, off, p) capture(vf, (char *)(p) + off)
#define multiply_matrix(a, b, c) ((void)0)
#include "../ovl_09478_draw_lit_entry.c"
static unsigned idx, expected, materials, packets, slots[256], syncs;
static u32 stamp;
static Vec *normal_base;
static void load(int vf, const void *src) {
    if (vf == 18) {
        stamp = ((const Vec *)src - normal_base);
        return;
    }
    if (vf == 31 && (uintptr_t)src > 0x80000000) {
        const float *st = src;
        assert(st[2] == 1.f && st[3] == 0.f);
        stamp = st[0] * 4096;
    }
}
static void capture(int vf, void *dst) {
    uintptr_t ptr = (uintptr_t)dst;
    if (ptr < 0x70000000 || ptr >= 0x70004000) {
        if (vf == 30) {
            int n = ri++;
            ((float *)dst)[2] = n % 7 == 2 ? 1.f : n % 3 == 0 ? 0.f : -1.f;
        }
        return;
    }
    u32 *w = dst;
    w[0] = ri;
    w[1] = vf;
    w[2] = stamp;
    w[3] = 0x1234;
}
int Ch_TextureSetImageBase(P1Chr *p, int n, int value) {
    assert(!stage++ && n == -1 && value == 15360);
    return 0;
}
int Ch_TextureSetClutBase(P1Chr *p, int n, int value) {
    assert(stage++ == 1 && n == -1 && value == 12000);
    return 0;
}
int Ch_TextureLoadImage(P1Chr *p, int n) {
    assert(stage++ == 2 && n == -1);
    return 0;
}
void func_0010D4D8(P1Chr *p, int n) { assert(stage++ == 3 && n == -1); }
int Sg_PacketGetPtr(void) { return 0x30000000; }
u32 *func_002DB6D8(int n) {
    assert(n == 2);
    return (void *)11;
}
void func_01B0A440(Matrix a, Matrix b) {}
void func_01B0A5F0(Matrix a) {}
void func_01B050F8(Vec *v, Vec *p, int n) {}
int func_002DA610(int a, int b) {
    assert(!a && !b);
    syncs++;
    return 0;
}
void func_002DBA28(void *ch, int bus) {
    assert(ch == (void *)11 && stage == 4);
    uintptr_t ptr = (u32)bus & 0x7fffffff;
    Word *b = (Word *)ptr;
    if (ptr == 0x70000000) {
        assert(b[0].d[0] == 0x70000003 && b[1].d[0] == 0x1000000000008002UL && b[1].d[1] == 14);
        assert(b[2].d[0] == 0x1234567887654321UL && b[2].d[1] == 6);
        assert(b[3].d[0] == 0x0000007700000033UL && b[3].d[1] == 66);
        materials++;
        return;
    }
    assert(ptr == (packets % 2 ? 0x70002100 : 0x70000100));
    int n = (b->w[0] & 65535) / 10;
    assert(b->w[0] == (0x70000000 | n * 10) && n > 0 && n <= 20);
    packets++;
    for (int f = 0; f < n; f++, idx++) {
        Word *tag = b + 1 + 10 * f;
        assert(tag->d[0] == 0x300dc00000008003UL && tag->d[1] == 0x512);
        for (unsigned k = 0; k < 3; k++) {
            Word *v = tag + 1 + 3 * k;
            unsigned id = slots[idx], j = id - 1;
            assert(v->w[0] == id && v->w[1] == 31 && v->w[2] == j * 10 + k);
            assert(v[1].w[0] == id && v[1].w[1] == 30 && v[1].w[2] == (j + k) % 8 &&
                   v[1].w[3] == (u32)((int32_t)((u32)alpha_value << 7) / 128));
            assert(v[2].w[0] == id && v[2].w[1] == 31);
        }
    }
}
int main(void) {
    assert(mmap((void *)0x70000000, 65536, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == (void *)0x70000000);
    assert(mmap((void *)0x30000000, 65536, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == (void *)0x30000000);
    for (int n = 0; n < 151; n++) {
        struct {
            Submesh s;
            Group g;
            Triangle faces[160];
            Vec normals[8];
        } sub = {0};
        Matrix m = {0};
        Entry e = {0};
        e.submesh = &sub.s;
        e.matrix = &m;
        sub.s.faces = n;
        sub.s.group_offset = (char *)&sub.g - (char *)&sub;
        sub.s.normal_offset = (char *)&sub.normals - (char *)&sub;
        normal_base = sub.normals;
        sub.g.kind = 16;
        sub.g.count = n;
        sub.g.tex0[0] = 0x87654321;
        sub.g.tex0[1] = 0x12345678;
        sub.g.alpha[0] = 0x33;
        sub.g.alpha[1] = 0x77;
        ri = idx = expected = materials = packets = syncs = stage = 0;
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < 3; k++) {
                sub.faces[j].uv[k][0] = j * 10 + k;
                sub.faces[j].normal[k] = (j + k) % 8;
            }
            if (j % 7 != 2 && (j + 1) % 5 != 1)
                slots[expected++] = j + 1;
        }
        alpha_value = (int[]){128, -1, 0, 0x1000001, 255}[n % 5];
        func_01B05138(0, &e, m, m, m, alpha_value);
        assert(idx == expected && materials == (n > 0) && packets == (expected + 19) / 20 &&
               syncs == packets + materials + 1);
    }
    puts("151 native material, culling, ST, normal/alpha and DMA rollover cases passed");
}
