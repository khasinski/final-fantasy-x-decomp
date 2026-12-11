#define _GNU_SOURCE
#include <assert.h>
#include <stdint.h>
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
static float vf[32][4], q;
static void vu_op(const char *op);
#define VU0_OP(op) vu_op(op)
#define VU0_LQC2(n, o, p) memcpy(vf[n], (char *)(p) + o, 16)
#define VU0_SQC2(n, o, p) memcpy((char *)(p) + o, vf[n], 16)
#define VU0_QMTC2(n, b) memcpy(&vf[n][0], &(b), 4)
#ifdef TEST_09630
#include "../../group11/09630/ovl_09630_draw_three_pass_mesh.c"
#else
#include "../../group11/09206/ovl_09206_draw_three_pass_mesh.c"
#endif
static MESH_EFFECT_TYPE fx;
MESH_EFFECT_TYPE *EFFECT = &fx;
static int rotationCalls;
u8 TEXTURES[1];
unsigned long D_006F2CE0[16];
static unsigned long reftex = 0x0fedcba987654321UL;
static Matrix view;
static int faces, submitted, setup, groupSize, texCalls;
static unsigned meshFlags;
static void vu_op(const char *op) {
    if (!strncmp(op, "vmaddw", 6)) {
        for (int j = 0; j < 4; j++) {
            float dot = 0;
            for (int i = 0; i < 4; i++)
                if (vf[i + 1][j] != 0)
                    dot += vf[i + 1][j] * vf[5][i];
            vf[6][j] = dot;
        }
    } else if (!strncmp(op, "vdiv", 4))
        q = 1.f / (!strcmp(op, "vdiv Q,$vf0w,$vf6w") ? vf[6][3] : vf[2][0]);
    else if (!strncmp(op, "vmulq", 5)) {
        float *v = strstr(op, "$vf6") ? vf[6] : vf[1];
        for (int i = 0; i < 3; i++)
            v[i] *= q;
    } else if (!strncmp(op, "vftoi", 5)) {
        int xy = !strncmp(op, "vftoi4", 6);
        for (int i = xy ? 0 : 2; i < (xy ? 2 : 4); i++) {
            int val = (int)(vf[1][i] * (xy ? 16 : 1));
            memcpy(&vf[2][i], &val, 4);
        }
    }
}
void func_002DA610(int a, int b) { assert(!a && !b); }
void *func_002DB6D8(int id) {
    assert(id == 2);
    return (void *)2;
}
void func_002DD128(Matrix m) {
    memset(m, 0, sizeof(Matrix));
    for (int i = 0; i < 4; i++)
        m[i][i] = 1;
}
void func_002DD3C0(Matrix m, Matrix src, float *rot) {
    assert(m == src);
    unsigned offset = (u8 *)rot - (u8 *)&fx;
#ifdef TEST_09630
    assert(offset == (rotationCalls ? 0x9B0 : 0x9A0));
#else
    assert(offset == (rotationCalls ? 0xA10 : 0xA00));
#endif
    rotationCalls++;
}
void *GET_VIEW(int n) {
    assert(!n);
    return view;
}
void func_002DD0C0(Matrix m, void *src) {
    assert(src == view);
    memcpy(m, src, sizeof(Matrix));
}
void func_002DCE38(Matrix m, Matrix a, Matrix b) {
    assert(m == a && b[3][0] == 0 && b[3][1] == 0 && b[3][2] == 0);
}
unsigned long *op_oef2_a_get(void *t, int a, int b) {
    assert(t == TEXTURES && a == 2 && b == 14);
    texCalls++;
    return &reftex;
}
int func_002DD9F8(Vec a, Vec b, Vec c) {
    faces++;
    assert(a[0] == 1 && b[0] == 2 && c[0] == 3);
    return faces % 4 == 2;
}
static float lane(Qword *v, int i) {
    float f;
    memcpy(&f, &v->w[i], 4);
    return f;
}
void func_002DBA28(void *ch, int bus) {
    Qword *bank = (Qword *)(uintptr_t)((u32)bus & 0x7fffffff);
    assert(ch == (void *)2);
    if (!faces || bank->w[0] != 0x70000024) {
        assert((uintptr_t)bank == 0x70000000);
        setup++;
        if (setup == 1) {
            assert(bank->w[0] == 0x70000005 && bank[1].d[0] == 0x1000000000008004UL && bank[1].d[1] == 14);
            assert(bank[2].d[0] == 0x3000d && bank[2].d[1] == 71 && bank[3].d[0] == 0x31000108 &&
                   bank[3].d[1] == 78);
            assert(bank[4].d[0] == (meshFlags ? 0 : 5) && bank[4].d[1] == 8 &&
                   bank[5].d[0] == 0x8000008080UL && bank[5].d[1] == 59);
        } else {
            assert(bank->w[0] == 0x70000003 && bank[1].d[0] == 0x1000000000008002UL &&
                   bank[2].d[0] == D_006F2CE0[12] && bank[3].d[0] == D_006F2CE0[6]);
        }
        return;
    }
    assert((uintptr_t)bank == (((faces - 1) % groupSize) % 2 ? 0x70002000 : 0x70000000));
    submitted++;
    for (int p = 0; p < 3; p++) {
        Qword *tag = bank + 1 + p * 12;
        assert(tag->d[0] == 0xb02dc00000008001UL && tag->d[1] == 0x05125125126eUL && tag[1].d[1] == 66);
        assert(tag[1].d[0] == (p == 0 ? 0x8000000064UL : 0x8000000048UL));
        assert(tag[2].d[0] == (p == 0 ? 0x664a21a00UL : p == 1 ? 0x1234567887654321UL : reftex));
        for (int k = 0; k < 3; k++) {
            Qword *v = tag + 3 + 3 * k;
            float u = p == 0 ? (faces - 1) * 3 + k : p == 1 ? (float)(k + 1) / 4 : (float)(k + 1) / 8 + 0.5f;
            assert(lane(v, 0) == u && lane(v, 2) == 1);
            assert(v[1].w[0] == 10 + k && v[1].w[1] == 20 + k && v[1].w[2] == 30 + k &&
                   v[1].w[3] == (p == 0   ? 128
                                 : p == 1 ? 40
                                          : 32));
            assert(v[2].w[0] == (k + 1) * 16 && v[2].w[2] == 7 && v[2].w[3] == 1);
        }
    }
}
struct GroupData {
    Group header;
    Face faces[8];
};
int main(void) {
    assert(mmap((void *)0x70000000, 65536, 3, MAP_FIXED | MAP_PRIVATE | MAP_ANONYMOUS, -1, 0) ==
           (void *)0x70000000);
    struct {
        Mesh m;
        ShortVec pos[3], norm[3];
        u8 storage[2 * sizeof(struct GroupData)];
    } payload = {0};
    Matrix m;
    Vec uv[50] = {{0}};
    func_002DD128(m);
    func_002DD128(view);
    for (int i = 0; i < 50; i++)
        uv[i][0] = i;
    for (int k = 0; k < 3; k++) {
        payload.pos[k][0] = k + 1;
        payload.pos[k][2] = 7;
        payload.norm[k][0] = 1024 * (k + 1);
    }
    payload.m.groups = (char *)payload.storage - (char *)&payload;
    payload.m.positions = (char *)payload.pos - (char *)&payload;
    payload.m.normals = (char *)payload.norm - (char *)&payload;
    D_006F2CE0[12] = 0x1234567;
    D_006F2CE0[6] = 0xfeed;
    int cases = 0;
    for (int n = 0; n < 9; n++)
        for (int groups = 1; groups <= 2; groups++)
            for (meshFlags = 0; meshFlags <= 4; meshFlags += 4) {
                groupSize = n;
                Group *g = (Group *)payload.storage;
                payload.m.faceCount = n * groups;
                payload.m.flags = meshFlags;
                for (int j = 0; j < groups; j++) {
                    g->kind = 3;
                    g->count = n;
                    g->tex0[0] = 0x87654321;
                    g->tex0[1] = 0x12345678;
                    Face *f = (Face *)(g + 1);
                    for (int i = 0; i < n; i++, f++) {
                        for (int k = 0; k < 3; k++) {
                            f->pos[k] = f->normal[k] = k;
                            f->uv[k][0] = (k + 1) * 1024;
                            for (int c = 0; c < 3; c++)
                                f->color[k][c] = (c + 1) * 10 + k;
                            f->color[k][3] = 64;
                        }
                    }
                    g = (Group *)f;
                }
                faces = setup = submitted = texCalls = rotationCalls = 0;
                DRAW_THREE_PASS_MESH(&payload.m, m, uv, 80, 128, 32);
                assert(rotationCalls == 2 && faces == n * groups && setup == 2 && submitted == faces - (faces + 2) / 4 &&
                       texCalls == faces);
                cases++;
            }
    printf("%d triple-pass geometry, packet bank, culling and material cases passed\n", cases);
}
