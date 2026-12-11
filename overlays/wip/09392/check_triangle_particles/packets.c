#define _GNU_SOURCE
#include <stdint.h>
#include <assert.h>
#include <string.h>
#include <math.h>
#include <stdio.h>
#include <sys/mman.h>
typedef uint8_t u8;
typedef int8_t s8;
typedef uint32_t u32;
typedef uint16_t u16;
typedef int16_t s16;
typedef unsigned __int128 u_long128;
#define COMMON_H
#define VU0_H
#define FFX_TEXTURED_MESH_MATRIX_H
static unsigned face_id;
static float vectors[32][4];
static void capture(int vf, void *dst);
static void op(const char *s) {
    if (!strcmp(s, "vadd.xyz $vf1,$vf1,$vf2"))
        for (int i = 0; i < 3; i++)
            vectors[1][i] += vectors[2][i];
}
#define VU0_LQC2(v, o, p) memcpy(vectors[v], (char *)(p) + o, 16)
#define VU0_SQC2(v, o, p) capture(v, (char *)(p) + o)
#define VU0_OP(v) op(v)
#define VU0_QMTC2(v, w) ((void)0)
#define VU0_CTC2(v, w) ((void)0)
#define VU0_CFC2(w, v) ((w) = (face_id % 5 == 1 ? 192 : 0))
#define multiply_matrix(a, b, c) ((void)0)
#define MMI_OP3(op, d, a, b) ((d) = 0)
#define MMI_OP3Z(op, d, b) ((d) = 0)
#include "../../../group11/09392/ovl_09392_draw_triangle_particles.c"
static int ids[160], alphas[160], next, packets, materials;
static void capture(int vf, void *dst) {
    if (vf == 1)
        memcpy(dst, vectors[1], 16);
    else if (vf == 31)
        ((u32 *)dst)[0] = face_id;
}
void func_002DA610(int a, int b) { assert(!a && !b); }
void *func_002DB6D8(int id) {
    assert(id == 2);
    return (void *)2;
}
void func_01B04988(Matrix a, Matrix b) {
    memset(a, 0, sizeof(Matrix));
    memset(b, 0, sizeof(Matrix));
}
void func_002DD128(Matrix a) { memset(a, 0, sizeof(Matrix)); }
void func_002DD318(Matrix out, Matrix in, float angle) { memset(out, 0, sizeof(Matrix)); }
void func_002DD270(Matrix out, Matrix in, float angle) { face_id++; }
void func_002DBA28(void *ch, int bus) {
    Qword *bank = (Qword *)(uintptr_t)((unsigned)bus & 0x7fffffff);
    assert(ch == (void *)2);
    if ((uintptr_t)bank == 0x70000000) {
        materials++;
        assert(bank[0].w[0] == 0x70000002 && bank[1].d[0] == 0x1000000000008001UL && bank[1].d[1] == 14 &&
               bank[2].d[0] == 0x1234567887654321UL && bank[2].d[1] == 6);
        return;
    }
    assert((uintptr_t)bank == (packets % 2 ? 0x70002100 : 0x70000100));
    int n = (bank->w[0] & 65535) / 10;
    assert(n > 0 && n <= 20 && bank->w[0] == (0x70000000 | 10 * n));
    for (int i = 0; i < n; i++, next++) {
        Qword *t = bank + 1 + 10 * i;
        assert(t->d[0] == 0x302dc00000008003UL && t->d[1] == 0x412);
        for (int j = 0; j < 3; j++) {
            Qword *v = t + 1 + j * 3;
            assert(v[0].w[0] == ids[next] && v[2].w[0] == ids[next]);
            assert(v[1].w[0] == 128 && v[1].w[1] == 128 && v[1].w[2] == 128 && v[1].w[3] == alphas[next]);
        }
    }
    packets++;
}
int main(void) {
    assert(mmap((void *)0x70000000, 65536, 3, MAP_FIXED | MAP_PRIVATE | MAP_ANONYMOUS, -1, 0) ==
           (void *)0x70000000);
    struct {
        Mesh m;
        Group g;
        Triangle tri[150];
        Vertex v[3];
    } mesh = {0};
    Matrix model = {0};
    Particle p[150];
    mesh.g.type = 2;
    mesh.g.tex0[0] = 0x87654321;
    mesh.g.tex0[1] = 0x12345678;
    mesh.m.groups = (char *)&mesh.g - (char *)&mesh;
    mesh.m.vertices = (char *)&mesh.v - (char *)&mesh;
    for (int n = 0; n <= 150; n++) {
        memset(p, 0, sizeof(p));
        int cnt = 0, live = 0;
        face_id = packets = materials = next = 0;
        for (int i = 0; i < n; i++) {
            p[i].lifetime = 10;
            p[i].remaining = i % 11;
            p[i].angles[0] = 3;
            p[i].angles[1] = -3;
            p[i].spin[0] = 0.5f;
            p[i].spin[1] = -0.5f;
            p[i].velocity[2] = 1;
            p[i].acceleration[2] = 2;
            if (p[i].remaining && ++live % 5 != 1) {
                ids[cnt] = live;
                alphas[cnt++] = 128 * (p[i].remaining - 1) / 10;
            }
        }
        mesh.g.count = mesh.m.count = n;
        assert(func_01B01AD0(&mesh.m, p, model, 128) == cnt);
        assert(next == cnt && packets == (cnt + 19) / 20 && materials == (n != 0));
        for (int i = 0; i < n; i++) {
            int active = i % 11 != 0;
            assert(p[i].remaining == i % 11 - active);
            assert(p[i].offset[2] == (active ? 3 : 0));
            assert(p[i].angles[0] == (active ? 4.f - 6.2831855f : 3.f));
            assert(p[i].angles[1] == (active ? -4.f + 6.2831855f : -3.f));
        }
    }
    puts("151 native particle motion, clipping, alpha, packet and return-count cases passed");
}
