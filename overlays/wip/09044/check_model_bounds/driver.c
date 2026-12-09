#include "common.h"

typedef float Vec[4];
typedef Vec Matrix[4];
typedef struct {
    u32 pad[2], offset;
    u16 pad0c[3];
    s16 count;
    u8 pad14[12];
    Vec vertices[8];
} Mesh;
typedef struct { Mesh *mesh; Matrix *matrix; u32 pad[2]; } Part;
typedef struct { u32 pad; u16 count; u8 pad06[10]; Part parts[4]; } Model;
typedef struct { Vec guard0, minimum, maximum, guard1; } Bounds;

extern void original(Model *, Matrix *, float *, float *);
extern void func_01B02F68(Model *, Matrix *, float *, float *);
static Mesh meshes[4] __attribute__((aligned(16)));
static Matrix world, matrices[4] __attribute__((aligned(16)));
static Model model;
static Bounds outputs[2] __attribute__((aligned(16)));
#define REPORT ((volatile u32 *)0xb00000)

static void prepare(int k)
{
    int p, i, j;
    model.count = k % 5;
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            world[i][j] = i == j ? 1 : (float)((i + j + k) % 4) * 0.125f;
    for (p = 0; p < 4; p++) {
        model.parts[p].mesh = &meshes[p];
        model.parts[p].matrix = &matrices[p];
        meshes[p].offset = (u8 *)meshes[p].vertices - (u8 *)&meshes[p];
        meshes[p].count = (k + p * 3) % 11 - 2;
        for (i = 0; i < 4; i++)
            for (j = 0; j < 4; j++)
                matrices[p][i][j] = i == j ? 1 : (float)((k + p + i * 5 + j) % 7 - 3);
        for (i = 0; i < 8; i++)
            for (j = 0; j < 4; j++)
                meshes[p].vertices[i][j] = (float)((k + p * 31 + i * 17 + j * 13) % 103 - 51);
    }
}

static int valid_bounds(const Bounds *b, int k)
{
    int i, p, populated = 0;
    const u8 *bytes = (const u8 *)b;
    for (p = 0; p < model.count; p++)
        if (meshes[p].count > 0)
            populated = 1;
    for (i = 0; i < sizeof(*b); i++)
        if ((i < 16 || (i >= 28 && i < 32) || i >= 44) &&
            bytes[i] != (u8)(i + k))
            return 0;
    for (i = 0; i < 3; i++) {
        if (populated && b->minimum[i] > b->maximum[i])
            return 0;
        if (!populated && (b->minimum[i] != 16777216.0f ||
                           b->maximum[i] != -16777216.0f))
            return 0;
    }
    return 1;
}

void runTests(void)
{
    int k, pass, i, changes;
    REPORT[3] = 0x1111;
    while (!REPORT[2000]) {}
    for (k = 0; k < 128; k++) {
        prepare(k);
        for (pass = 0; pass < 2; pass++) {
            Bounds *b = &outputs[pass];
            REPORT[1] = k;
            REPORT[2] = pass;
            for (i = 0; i < sizeof(*b); i++)
                ((u8 *)b)[i] = (u8)(i + k);
            if (pass)
                func_01B02F68(&model, &world, b->minimum, b->maximum);
            else
                original(&model, &world, b->minimum, b->maximum);
        }
        if (REPORT[2001] && k == 127)
            ((u8 *)outputs[1].minimum)[0] ^= 1;
        changes = 0;
        for (i = 0; i < sizeof(Bounds); i++)
            if (((u8 *)&outputs[0])[i] != ((u8 *)&outputs[1])[i]) {
                if (!changes)
                    REPORT[8 + 2*k] = i;
                changes++;
            }
        REPORT[9 + 2*k] = valid_bounds(&outputs[0], k) ? changes : 0xffffffff;
    }
    REPORT[0] = 0x600d;
}
