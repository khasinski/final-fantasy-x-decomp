#include "common.h"

typedef float Vec[4];
typedef Vec Matrix[4];
typedef struct { u32 unused; u16 count; u8 pad06[10]; } ModelHeader;
typedef struct { u32 unused, packets, positions, normals; s16 triangles, vertices; } Mesh;
typedef struct { Mesh *mesh; Matrix *matrix; u32 reserved[2]; } Part;
typedef struct { u16 position[3]; u8 pad06[14]; u16 normal[3], pad1A; } Triangle;
typedef struct { u8 unused; s8 type; s16 count; u8 pad04[28]; } Packet;
typedef struct {
    Mesh header;
    u8 pad14[12];
    Vec positions[6], normals[4];
    Packet skip, draw;
    Triangle triangles[3];
    u8 tail[12];
} FixtureMesh;
typedef struct { ModelHeader header; Part parts[3]; } Model;
typedef struct {
    u32 guard[4];
    Vec min, max, points[18];
    u8 colors[3 * 3 * 3 * 4];
    u16 indices[3][3][3];
    s32 total, calls;
} __attribute__((aligned(16))) Output;
extern int trial(Model *, Matrix *, Vec *, float *, float *, Matrix *, u8 *);
extern int original(Model *, Matrix *, Vec *, float *, float *, Matrix *, u8 *);
static Model model;
static FixtureMesh meshes[3] __attribute__((aligned(16)));
static Matrix world, parts[3], light_world, light, color __attribute__((aligned(16)));
static Output outputs[2] __attribute__((aligned(16)));
static int calls;
#define REPORT ((volatile u32 *)0xb00000)

static void copy_matrix(Matrix *dst, Matrix *src)
{
    int i, j;
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            (*dst)[i][j] = (*src)[i][j];
}

void hook_COLOR_MATRIX(Matrix *dst) { copy_matrix(dst, &color); calls = calls * 3 + 1; }
void hook_LIGHT_MATRIX(Matrix *dst) { copy_matrix(dst, &light); calls = calls * 3 + 2; }

static void identity(Matrix *m)
{
    int i, j;
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            (*m)[i][j] = i == j ? 1.0f : 0.0f;
}

static void prepare(int k, Output *output)
{
    int p, i, j;
    for (i = 0; i < sizeof(*output); i++)
        ((u8 *)output)[i] = (u8)(i + k);
    calls = 0;
    identity(&world);
    identity(&light_world);
    identity(&light);
    identity(&color);
    world[3][0] = (float)(k % 9);
    world[0][1] = 0.5f;
    world[1][0] = -0.25f;
    world[2][2] = k % 2 ? -1.0f : 2.0f;
    color[3][1] = 0.25f;
    light_world[1][1] = k % 2 ? -1.0f : 1.0f;
    light[0][1] = 0.5f;
    model.header.count = k % 4;
    for (p = 0; p < 3; p++) {
        FixtureMesh *m = &meshes[p];
        identity(&parts[p]);
        parts[p][3][2] = p * 4;
        parts[p][0][2] = (p - 1) * 0.5f;
        model.parts[p].mesh = &m->header;
        model.parts[p].matrix = &parts[p];
        m->header.vertices = (k + p) % 7;
        if ((k + p) % 11 == 3) m->header.vertices = -1;
        m->skip.type = 7;
        m->skip.count = 1;
        m->draw.type = 16;
        m->draw.count = (k + p) % 3 + 1;
        m->header.triangles = k % 5 == 0 ? 0 : m->skip.count + m->draw.count;
        m->header.packets = (u8 *)&m->skip - (u8 *)m;
        m->header.positions = (u8 *)m->positions - (u8 *)m;
        m->header.normals = (u8 *)m->normals - (u8 *)m;
        for (i = 0; i < 6; i++)
            for (j = 0; j < 4; j++)
                m->positions[i][j] = j == 3 ? (float)((k + i) % 3) : (float)(i * 3 + p * 5 + j - k);
        for (i = 0; i < 4; i++)
            for (j = 0; j < 4; j++)
                m->normals[i][j] = (float)((i + j + k) % 7 - 3);
        for (i = 0; i < 3; i++)
            for (j = 0; j < 3; j++) {
                m->triangles[i].normal[j] = (k + i + j) % 4;
                m->triangles[i].position[j] = k % 5 == 1 ? 65534 : (i + j) % 6;
            }
    }
}

static int verify(Output *out, int k)
{
    int p, i, j, total = 0, written = 0, colors = 0;
    float low[3], high[3];
    for (j = 0; j < 3; j++) { low[j] = 20000; high[j] = -20000; }
    for (p = 0; p < 3; p++) {
        FixtureMesh *m = &meshes[p];
        for (i = 0; i < 3; i++) {
            int drawn = p < model.header.count && m->header.triangles && i < m->draw.count;
            for (j = 0; j < 3; j++) {
                int index = k % 5 == 1 ? 65534 : (i + j) % 6;
                out->indices[p][i][j] = m->triangles[i].position[j];
                if (out->indices[p][i][j] != (u16)(index + (drawn ? total : 0)))
                    return 0;
                if (drawn) {
                    const float *n = m->normals[m->triangles[i].normal[j]];
                    float channels[3];
                    int lane;
                    channels[0] = n[0];
                    channels[1] = n[0] * 0.5f + n[1] * light_world[1][1];
                    channels[2] = n[2] + n[0] * parts[p][0][2];
                    for (lane = 0; lane < 3; lane++) {
                        float v = channels[lane] < 0 ? 0 : channels[lane];
                        int intensity = (int)((v + color[3][lane]) * 128);
                        if (intensity > 255) intensity = 255;
                        if (out->colors[4 * colors + lane] != intensity) return 0;
                    }
                    if (out->colors[4 * colors++ + 3] != 128) return 0;
                }
            }
        }
        if (p < model.header.count) {
            for (i = 0; i < m->header.vertices; i++, written++) {
                Vec local;
                int axis;
                for (j = 0; j < 4; j++) {
                    local[j] = 0.0f;
                    for (axis = 0; axis < 4; axis++)
                        local[j] += parts[p][axis][j] * m->positions[i][axis];
                }
                for (j = 0; j < 4; j++) {
                    float v = 0.0f;
                    for (axis = 0; axis < 4; axis++)
                        v += world[axis][j] * local[axis];
                    if (out->points[written][j] != v) return 0;
                    if (j < 3) {
                        if (v < low[j]) low[j] = v;
                        if (v > high[j]) high[j] = v;
                    }
                }
            }
            total += m->header.vertices;
        }
    }
    for (j = 0; j < 3; j++)
        if (out->min[j] != low[j] || out->max[j] != high[j]) return 0;
    return out->total == total && out->calls == 5;
}

void runTests(void)
{
    int k, pass, i, changes, valid;
    REPORT[3] = 0x1111;
    while (!REPORT[2000]) {}
    for (k = 0; k < 128; k++) {
        valid = 1;
        for (pass = 0; pass < 2; pass++) {
            Output *out = &outputs[pass];
            REPORT[1] = k;
            REPORT[2] = pass;
            prepare(k, out);
            out->total = (pass ? trial : original)(&model, &world, out->points, out->min,
                                                  out->max, &light_world, out->colors);
            out->calls = calls;
            valid &= verify(out, k);
        }
        if (REPORT[2001] && k == 127)
            ((u8 *)&outputs[1])[16] ^= 1;
        changes = 0;
        for (i = 0; i < sizeof(Output); i++)
            if (((u8 *)&outputs[0])[i] != ((u8 *)&outputs[1])[i]) {
                if (!changes) REPORT[8 + 2*k] = i;
                changes++;
            }
        REPORT[9 + 2*k] = valid ? changes : 0xffffffff;
    }
    REPORT[0] = 0x600d;
}
