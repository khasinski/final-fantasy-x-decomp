#include "common.h"

typedef float Vec[4];
typedef Vec Matrix[4];
typedef struct { u8 unused; s8 type; s16 count; u32 pad04, texture[2]; u8 alpha[2], pad12[14]; } Packet;
typedef struct { u8 colors[3][4]; u16 vertex[3], unused, uv[3][2]; } Triangle;
typedef struct {
    u32 unused, packets;
    u8 pad08[8]; s16 triangles; u8 pad12[14];
    Packet skip, draw;
    Triangle list[47];
    Packet second;
    Triangle second_list[21];
} Mesh;
extern void original(Mesh *, Matrix *, Vec *, int), trial(Mesh *, Matrix *, Vec *, int);
static Mesh mesh;
static Matrix world __attribute__((aligned(16)));
static Vec vertices[9] __attribute__((aligned(16)));
static int fixture, syncs, acquired, pending_sync, errors;
static unsigned size;
static int submitted, batches, materials;
static u32 vertex_alpha;
#define SCRATCH ((u8 *)0x70000000)
#define SNAP ((u8 *)0xc00000)
#define REPORT ((volatile u32 *)0xb00000)
static u8 *trace;

static void append(u32 n)
{
    if (size + 4 > 0x4000) { errors++; return; }
    *(u32 *)(trace + size) = n;
    size += 4;
}

int hook_func_002DA610(int a, int b)
{
    syncs++;
    pending_sync = 1;
    errors += a != 0 || b != 0;
    append(0x2da610);
    return 0;
}

u32 *hook_func_002DB6D8(int channel)
{
    int bank, slot, vertex;
    for (bank = 0; bank < 2; bank++) {
        const u32 *words = (const u32 *)(SCRATCH + 0x100 + bank * 0x2000);
        for (slot = 0; slot < 20; slot++)
            for (vertex = 0; vertex < 3; vertex++)
                errors += words[15 + 40 * slot + 12 * vertex] != vertex_alpha;
    }
    errors += channel != 2;
    acquired++;
    append(0x2db6d8);
    return &mesh.unused;
}

static int triangle_count(void)
{
    return mesh.draw.count + mesh.second.count;
}

static int unclipped_fixture(void)
{
    return fixture % 3 == 0 || fixture >= 384;
}

static void verify_unclipped(const u32 *words, int triangles)
{
    int i, j;
    for (i = 0; i < triangles; i++) {
        int index = submitted + i;
        const Triangle *tri = index < mesh.draw.count ? &mesh.list[index] :
                              &mesh.second_list[index - mesh.draw.count];
        const float *a = vertices[tri->vertex[0]];
        const float *b = vertices[tri->vertex[1]];
        const float *c = vertices[tri->vertex[2]];
        float ax = a[0]/a[3], ay = a[1]/a[3];
        float bx = b[0]/b[3], by = b[1]/b[3];
        float cx = c[0]/c[3], cy = c[1]/c[3];
        int back = (bx-ax)*(cy-ay) > (by-ay)*(cx-ax);
        const u32 *tag = words + 4 + 40*i;
        errors += tag[0] != 0x8001 || tag[1] != 0x903dc000 ||
                  tag[2] != 0x12412412 || tag[3] != 4;
        for (j = 0; j < 3; j++) {
            const float *stq = (const float *)(tag + 4 + 12*j);
            const u32 *rgba = tag + 8 + 12*j;
            const s32 *xyz = (const s32 *)(rgba + 4);
            const float *v = vertices[tri->vertex[j]];
            float fog_delta = v[3];
            int lane;
            if (fixture >= 448) {
                float range = (fixture & 2) ? 16.0f : 3.0f;
                fog_delta *= (fixture & 1) ? 2.0f : 4.0f;
                if (fog_delta > range) fog_delta = range;
            }
            for (lane = 0; lane < 3; lane++)
                errors += rgba[lane] != (back ? 32 : tri->colors[j][lane]);
            errors += stq[0] != (float)tri->uv[j][0] / (4096 * v[3]) ||
                      stq[1] != (float)tri->uv[j][1] / (4096 * v[3]) || stq[2] != 1.0f / v[3];
            errors += rgba[3] != vertex_alpha;
            errors += xyz[3] != (int)((255.0f - fog_delta) * 16);
            errors += xyz[0] != (int)((v[0]/v[3] + fixture % 3) * (fixture < 512 ? 16 : 32));
            errors += xyz[1] != (int)((v[1]/v[3] + fixture % 7) * (fixture < 512 ? 16 : 32));
            errors += xyz[2] != (int)(v[2]/v[3] * 16) - (back ? 4096 : 0);
        }
    }
}

void hook_func_002DBA28(void *channel, int chain)
{
    u32 offset = (u32)chain - 0xf0000000;
    unsigned i, length;
    u32 *words;
    errors += !pending_sync || channel != &mesh;
    pending_sync = 0;
    if (offset != 0 && offset != 0x100 && offset != 0x2100) { errors++; return; }
    words = (u32 *)(SCRATCH + offset);
    length = (words[0] & 0xffff) + 1;
    if ((words[0] >> 28) != 7 || length > 201) { errors++; return; }
    if (!offset) {
        const Packet *material = materials == 0 ? &mesh.skip :
                                 materials == 1 ? &mesh.draw : &mesh.second;
        errors += materials > 2 || length != 4 || words[10] != 6 || words[14] != 0x42;
        errors += words[8] != material->texture[0] || words[9] != material->texture[1];
        errors += words[12] != material->alpha[0] || words[13] != material->alpha[1];
        materials++;
    } else {
        int triangles = (length - 1) / 10;
        errors += length < 11 || (length - 1) % 10 != 0;
        errors += offset != (batches % 2 ? 0x2100 : 0x100);
        if (unclipped_fixture() && submitted + triangles <= triangle_count())
            verify_unclipped(words, triangles);
        submitted += triangles;
        batches++;
    }
    append(offset);
    for (i = 0; i < length * 4; i++) append(words[i]);
}

static void identity(Matrix *m)
{
    int i, j;
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            (*m)[i][j] = i == j ? 1.0f : 0.0f;
}

void hook_PROJECTION_MATRICES(Matrix *projection, Matrix *view)
{
    append(0x101);
    identity(projection);
    identity(view);
    (*view)[3][0] = (float)(fixture % 3);
    if (fixture >= 512) {
        (*view)[1][1] = 2.0f;
        (*projection)[0][0] = 2.0f;
    }
}
void hook_DEPTH_PARAMS(float *depth, void *color_out)
{
    int *color = color_out;
    float near = 0.0f, far = 255.0f, range = 255.0f;
    int i;
    if (fixture >= 448) {
        near = 4.0f;
        far = near + ((fixture & 1) ? 127.5f : 63.75f);
        range = (fixture & 2) ? 16.0f : 3.0f;
    }
    append(0x102);
    depth[0] = -(255.0f / (far - near));
    depth[1] = 255.0f - range;
    depth[2] = -near;
    depth[3] = 0.0f;
    for (i = 0; i < 4; i++) color[i] = (fixture + 37*i) & 255;
}
extern void retail_matrix_product(void *dst, void *left, void *right);

void hook_func_002DCE38(void *dst, void *left, void *right)
{
    append(0x2dce38);
    retail_matrix_product(dst, left, right);
}

static void prepare(int k, int pass)
{
    int i, j;
    static int counts[] = {0, 1, 2, 19, 20, 21, 39, 40, 41, 47};
    static u32 wide_alpha[] = {0, 0x100, 0x80000080U, 0xffffffffU};
    static u16 uv_edges[] = {0, 0x7fff, 0x8000, 0xffff};
    fixture = k;
    vertex_alpha = k < 128 ? (u32)(32 + k) : wide_alpha[k % 4];
    submitted = batches = materials = 0;
    acquired = syncs = pending_sync = errors = size = 0;
    trace = SNAP + pass * 0x10000;
    for (i = 0; i < 0x4000; i++) SCRATCH[i] = (u8)(i + k);
    identity(&world);
    world[3][1] = (float)(k % 7);
    mesh.packets = (u8 *)&mesh.skip - (u8 *)&mesh;
    mesh.skip.type = k >= 128 && (k & 1) ? 16 : 7;
    mesh.skip.count = k < 128 ? 1 : 0;
    mesh.draw.type = 16; mesh.draw.count = counts[k % 10];
    mesh.second.type = 16;
    mesh.second.count = mesh.draw.count == 47 ? ((k / 10) % 2 ? 21 : 16) : 0;
    mesh.triangles = mesh.draw.count ? triangle_count() + mesh.skip.count : 0;
    if (k >= 128 && !mesh.draw.count && (k / 10) % 2)
        mesh.triangles = -1;
    mesh.skip.texture[0] = 17 + k; mesh.skip.texture[1] = 13;
    mesh.draw.texture[0] = 23; mesh.draw.texture[1] = 7 + k;
    mesh.skip.alpha[0] = mesh.draw.alpha[0] = 0x48;
    mesh.skip.alpha[1] = mesh.draw.alpha[1] = (u8)k;
    for (i = 0; i < 9; i++) {
        vertices[i][0] = (float)((i % 3) * 11 + 50);
        vertices[i][1] = (float)((i / 3) * 11 + 50);
        vertices[i][2] = (float)(k + i);
        vertices[i][3] = 1;
    }
    if (k >= 384) {
        for (i = 0; i < 9; i++) vertices[i][3] = (float)(1 << ((k + i) % 4));
    } else if (k % 3 == 1) {
        vertices[0][0] = -250.0f;
        vertices[1][3] = 2.0f;
        vertices[2][3] = -1.0f;
        vertices[3][3] = 0.0f;
    }
    if (k < 384 && k % 3 == 2) vertices[3][1] = 8192.0f;
    mesh.second.texture[0] = 0x79;
    mesh.second.texture[1] = k;
    mesh.second.alpha[0] = 0x48;
    mesh.second.alpha[1] = 7;
    for (i = 0; i < triangle_count(); i++)
        for (j = 0; j < 3; j++) {
            Triangle *tri = i < mesh.draw.count ? &mesh.list[i] : &mesh.second_list[i - mesh.draw.count];
            int v = (i + k) % 4;
            tri->vertex[j] = j == 0 ? v : v + (((i & 1) == (j == 1)) ? 1 : 3);
            tri->uv[j][0] = i * 19;
            tri->uv[j][1] = j * 1024;
            if (k >= 256) {
                tri->uv[j][0] = uv_edges[(i + j + k) % 4];
                tri->uv[j][1] = uv_edges[(i + 2*j + k + 1) % 4];
                if (i % 5 == 0)
                    tri->vertex[j] = v;
            }
            tri->colors[j][0] = i + k;
            tri->colors[j][1] = j + 1;
            tri->colors[j][2] = 0xc1;
        }
}

void runTests(void)
{
    int k, p, i, valid, changes;
    REPORT[3] = 0x1111;
    while (!REPORT[2000]) {}
    for (k = 0; k < 576; k++) {
        valid = 1;
        for (p = 0; p < 2; p++) {
            REPORT[1] = k; REPORT[2] = p;
            prepare(k, p);
            (p ? trial : original)(&mesh, &world, vertices, (int)vertex_alpha);
            valid &= !errors && acquired == 1 && syncs >= 2 && pending_sync;
            valid &= materials == (mesh.triangles > 0 ? 2 + (mesh.second.count != 0) : 0);
            if (unclipped_fixture())
                valid &= submitted == triangle_count() &&
                         batches == (mesh.draw.count + 19) / 20 + (mesh.second.count + 19) / 20;
            if (!unclipped_fixture() && k % 3 == 2 && mesh.draw.count >= 19)
                valid &= submitted < triangle_count();
            while (size < 0x4000) trace[size++] = 0;
            for (i = 0; i < 0x4000; i++) trace[0x4000+i] = SCRATCH[i];
        }
        if (REPORT[2001] && k == 575) SNAP[0x10010] ^= 1;
        changes = 0;
        for (i = 0; i < 0x8000; i++)
            if (SNAP[i] != SNAP[0x10000+i]) {
                if (!changes) REPORT[8 + 2*k] = i;
                changes++;
            }
        REPORT[9 + 2*k] = valid ? changes : 0xffffffff;
    }
    REPORT[0] = 0x600d;
}
