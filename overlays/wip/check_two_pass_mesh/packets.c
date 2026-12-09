#define _GNU_SOURCE
#include <stdint.h>
#include <assert.h>
#include <string.h>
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
static void capture(int vf, int off, void *ptr);
#define VU0_LQC2(v, o, p) ((void)0)
#define VU0_SQC2(v, o, p) capture(v, o, p)
#define VU0_OP(v) ((void)0)
#define VU0_QMTC2(v, w) ((void)0)
#define VU0_CTC2(v, w) ((void)0)
#define VU0_CFC2(w, v) ((w) = (face_id % 7 == 3 ? 192 : 0))
#define VU0_LOAD_MATRIX_ROWS(p) ((void)0)
#define multiply_matrix(a, b, c) ((void)0)
#define MMI_OP3(op, d, a, b) ((d) = 0)
#define MMI_OP3Z(op, d, b) ((d) = 0)
#include "../09206/ovl_09206_draw_two_pass_mesh.c"
char TEXTURE_TABLE[8];
static unsigned long texture = 0xabcdef0187654321UL;
static unsigned ids[200], next, packets;
void *Sg_PacketGetPtr(void) {
    static Vec p[3];
    return p;
}
void *func_002DB6D8(int c) {
    assert(c == 2);
    return (void *)2;
}
void func_002DA610(int a, int b) { assert(!a && !b); }
void GET_PROJECTION_MATRICES(Matrix a, Matrix b) {}
void LIGHT_MATRIX(Matrix m) {}
void PROJECT_VERTICES(Vec *a, Vec *b, int n) {}
unsigned long *op_oef2_a_get(void *t, int a, int b) {
    assert(t == TEXTURE_TABLE && a == 2 && b == 14);
    return &texture;
}
static void capture(int vf, int off, void *ptr) {
    void *d = (char *)ptr + off;
    if (vf == 30 && ((uintptr_t)d < 0x70000000 || (uintptr_t)d >= 0x70010000)) {
        ((float *)d)[2] = (int)(++face_id % 3) - 1;
        return;
    }
    ((u32 *)d)[0] = face_id;
}
void func_002DBA28(void *ch, void *bus) {
    uintptr_t address = (u32)(uintptr_t)bus & 0x7fffffff;
    assert(ch == (void *)2 && address == (packets % 2 ? 0x70002000 : 0x70000000));
    Qword *bank = (Qword *)address;
    unsigned n = (bank->w[0] & 65535) / 23;
    assert(n > 0 && n <= 20 && bank->w[0] == (0x70000000 | n * 23));
    for (int i = 0; i < n; i++) {
        Qword *q = bank + 1 + i * 23;
        unsigned id = ids[next++];
        assert(q->d[0] == 0xb02dc00000008002UL && q->d[1] == 0x04124124126eUL);
        assert(q[1].d[0] == 0x8000000044UL && q[1].d[1] == 66);
        assert(q[2].d[0] == 0x0123456789abcdefUL);
        assert(q[12].d[0] == 0x8000000048UL && q[12].d[1] == 66 && q[13].d[0] == texture);
        for (int j = 0; j < 3; j++) {
            Qword *a = q + 3 + 3 * j, *b = q + 14 + 3 * j;
            assert(a[0].w[0] == id && a[1].w[0] == id && a[1].w[3] == 61 && a[2].w[0] == id);
            assert(b[0].w[0] == id && b[1].w[0] == 128 && b[1].w[1] == 128 && b[1].w[2] == 128 &&
                   b[1].w[3] == 93 && b[2].w[0] == id);
        }
    }
    packets++;
}
int main(void) {
    assert(mmap((void *)0x70000000, 65536, 3, MAP_FIXED | MAP_PRIVATE | MAP_ANONYMOUS, -1, 0) ==
           (void *)0x70000000);
    struct {
        Mesh head;
        Entry e;
    } mesh = {0};
    struct {
        Submesh sub;
        Group group;
        Triangle faces[151];
    } sub = {0};
    Matrix m = {0};
    mesh.head.count = 1;
    mesh.e.submesh = &sub.sub;
    mesh.e.matrix = &m;
    sub.sub.group_offset = (char *)&sub.group - (char *)&sub;
    sub.group.kind = 16;
    sub.group.tex0[0] = 0x89abcdef;
    sub.group.tex0[1] = 0x01234567;
    for (int w = 0; w < 2; w++)
        for (int n = 0; n <= 150; n++) {
            unsigned count = 0;
            face_id = packets = next = 0;
            for (unsigned i = 1; i <= n; i++) {
                int z = (int)(i % 3) - 1;
                if ((w ? z <= 0 : z >= 0) && i % 7 != 3)
                    ids[count++] = i;
            }
            sub.group.count = sub.sub.faces = n;
            DRAW_TWO_PASS_MESH(0, &mesh.head, m, m, m, m, 61, 93, w);
            assert(next == count && packets == (count + 19) / 20);
        }
    puts("302 two-pass packet and winding cases passed");
}
