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
typedef unsigned __int128 u_long128;
#define COMMON_H
#define VU0_H
#define FFX_P1_OVERLAY_H
#define FFX_TEXTURED_MESH_MATRIX_H
typedef struct P1Chr P1Chr;
int Ch_TextureLoadImage(P1Chr *, int);
void func_0010D4D8(P1Chr *, int);
static int ri;
static void capture(int vf, void *dst);
#define VU0_OP(op) ((void)0)
#define VU0_QMTC2(vf, v) ((void)0)
#define VU0_CTC2(vf, v) ((void)0)
#define VU0_CFC2(v, vf) ((v) = (ri % 5 == 1 ? 192 : 0))
#define VU0_LQC2(vf, off, p) ((void)0)
#define VU0_SQC2(vf, off, p) capture(vf, (char *)(p) + off)
#define multiply_matrix(a, b, c) ((void)0)

#ifdef TEST_PACKED_UV
static u_long128 captured;
static u_long128 interleave(u_long128 a, u_long128 b) {
    return (u32)b | ((u_long128)(u32)a << 32) | ((u_long128)(u32)(b >> 32) << 64)
         | ((u_long128)(u32)(a >> 32) << 96);
}
#define MMI_OP3(op,d,a,b) ((d) = interleave(a,b))
#define MMI_OP3Z(op,d,b) ((d) = interleave(0,b))
#undef VU0_QMTC2
#define VU0_QMTC2(vf,v) ((void)(captured = (v)))
#include "../09397/ovl_09397_draw_influence_mesh.c"
static void check_signed_uv(void) {
    const u16 edges[] = {0, 1, 4096, 32767, 32768, 65535};
    for (unsigned i = 0; i < 6; i++)
        for (unsigned j = 0; j < 6; j++) {
            u16 uv[] = {edges[i], edges[j]};
            load_uv(uv);
            assert((u32)captured == (u32)(s16)uv[0]);
            assert((u32)(captured >> 32) == (u32)(s16)uv[1]);
            assert((captured >> 64) == 4096);
        }
}
#define EXPECTED_CAPACITY 20
#else
#include "../09293/ovl_09293_draw_influence_mesh.c"
#define EXPECTED_CAPACITY 40
#endif

static unsigned submitted[128];
static unsigned packets, materials, idx, expected, slots[256];
static void capture(int vf, void *dst) {
    if (vf == 30) {
        ((float *)dst)[2] = (ri++ % 7 == 2) ? 1.f : -1.f;
    }
    if (vf == 31) {
        u32 *w = dst;
        w[0] = ri;
        w[1] = 0x1234;
        w[2] = 0x4356;
        w[3] = (uintptr_t)dst & 0xff;
    }
}
int func_002DA610(int a, int b) {
    assert(!a && !b);
    return 0;
}
int Ch_TextureLoadImage(P1Chr *p, int n) {
    assert(n == -1);
    return 0;
}
void func_0010D4D8(P1Chr *p, int n) { assert(n == -1); }
int Sg_PacketGetPtr(void) { return 0x30000000; }
u32 *func_002DB6D8(int n) {
    assert(n == 2);
    return (void *)11;
}
void DEPTH_PARAMS(Vec v, int *c) {
    c[0] = 5;
    c[1] = 6;
    c[2] = 7;
}
void PROJECT_MATRICES(Matrix a, Matrix b) {}
void LIGHT_MATRIX(Matrix a) {}
void PROJECT_POINTS(Matrix a, Vec *v, Vec *p, int n, Vec *world, Matrix b, float *z) {}
void COMPUTE_ALPHA(float *a, Vec *v, int n, Influence *f, int c) {}
void func_002DBA28(void *ch, int bus) {
    assert(ch == (void *)11);
    uintptr_t p = (u32)bus & 0x7fffffff;
    Word *b = (Word *)p;
    if (p == 0x70000000) {
        if (!materials) {
            assert(b->w[0] == 0x70000006 && b[1].d[0] == 0x1000000000008005UL && b[1].d[1] == 14);
            unsigned values[] = {0x7000d, 33, 0x31000108, 5, 0x070605}, regs[] = {71, 20, 78, 8, 61};
            for (int i = 0; i < 5; i++) {
                assert(b[2 + i].d[0] == values[i] && b[2 + i].d[1] == regs[i]);
            }
        } else {
            assert(b->w[0] == 0x70000003 && b[1].d[0] == 0x1000000000008002UL && b[1].d[1] == 14);
            assert(b[2].d[0] == 0x1234567887654321UL && b[2].d[1] == 6);
            assert(b[3].d[0] == 0x0000007700000033UL && b[3].d[1] == 66);
        }
        materials++;
    } else {
        assert(p == (packets % 2 ? 0x70002100 : 0x70000100));
        int n = (b->w[0] & 65535) / 10;
        assert(b->w[0] == (0x70000000 | n * 10) && n > 0 && n <= EXPECTED_CAPACITY);
        for (int f = 0; f < n; f++) {
            Word *tag = b + 1 + 10 * f;
            assert(tag->d[0] == 0x303dc00000008003UL && tag->d[1] == 0x412);
            for (int q = 1; q <= 9; q++)
                assert(tag[q].w[0] == slots[idx] && tag[q].w[1] == 0x1234 && tag[q].w[2] == 0x4356);
            idx++;
        }
        submitted[packets++] = n;
    }
}
int main(void) {
#ifdef TEST_PACKED_UV
    check_signed_uv();
#endif
    assert(mmap((void *)0x70000000, 65536, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == (void *)0x70000000);
    assert(mmap((void *)0x30000000, 2 << 20, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == (void *)0x30000000);
    unsigned cases = 0;
    for (int n = 0; n < 151; n++) {
        struct {
            Mesh header;
            Entry e[2];
        } mesh;
        memset(&mesh, 0, sizeof(mesh));
        struct {
            Submesh s;
            Group g;
            Triangle faces[160];
        } sub;
        memset(&sub, 0, sizeof(sub));
        Matrix m = {0};
        Influence inf = {0};
        sub.s.faces = n;
        sub.s.group_offset = (char *)&sub.g - (char *)&sub.s;
        sub.g.kind = 16;
        sub.g.count = n;
        sub.g.tex0[0] = 0x87654321;
        sub.g.tex0[1] = 0x12345678;
        sub.g.alpha[0] = 0x33;
        sub.g.alpha[1] = 0x77;
        mesh.header.count = 1;
        mesh.e[0].submesh = mesh.e[1].submesh = &sub.s;
        mesh.e[0].matrix = mesh.e[1].matrix = &m;
        ri = idx = expected = packets = materials = 0;
        for (int i = 0; i < n; i++)
            if (i % 7 != 2 && (i + 1) % 5 != 1)
                slots[expected++] = i + 1;
        DRAW_INFLUENCE_MESH(0, &mesh.header, m, m, m, &inf, 1);
        assert(idx == expected && materials == (n ? 2 : 1) && packets == (expected + EXPECTED_CAPACITY - 1) / EXPECTED_CAPACITY);
        cases++;
        if (n <= 100) {
            unsigned first, next;
            mesh.header.count = 2;
            ri = idx = expected = packets = materials = 0;
            for (int i = 0; i < 2 * n; i++)
                if (i % 7 != 2 && (i + 1) % 5 != 1)
                    slots[expected++] = i + 1;
            for (first = 0; first < expected && slots[first] <= (unsigned)n; first++) {
            }
            next = expected - first;
            DRAW_INFLUENCE_MESH(0, &mesh.header, m, m, m, &inf, 1);
            assert(idx == expected && materials == (n ? 3 : 1));
            assert(packets == (first + EXPECTED_CAPACITY - 1) / EXPECTED_CAPACITY + (next + EXPECTED_CAPACITY - 1) / EXPECTED_CAPACITY);
            for (unsigned i = 0, left = first; left; i++) {
                unsigned size = left < EXPECTED_CAPACITY ? left : EXPECTED_CAPACITY;
                assert(submitted[i] == size);
                left -= size;
            }
            cases++;
        }
    }
    printf("%u native material and DMA batch cases passed\n", cases);
}
