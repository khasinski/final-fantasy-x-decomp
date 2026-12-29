#include "common.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

typedef struct {
    u8 pad00[0x12];
    u16 vertexCount;
} FadeMesh;

typedef struct {
    u8 pad00[0x20];
    u32 source;
    u8 pad24[8];
    float *matrix;
    u8 pad30[8];
    float (*vertices)[4];
    u8 pad3C[8];
    u32 activeSource;
} FadePart;

typedef struct {
    u8 pad00[0x394];
    u32 field394;
    u8 pad398[0x68];
    float (*output)[4];
    u32 field404;
    u8 pad408[0x0C];
    float center;
    u8 pad418[8];
    float slope;
    u8 pad424[4];
    float field428;
} FadeState_09044_vertex_fade;

void opus_md_vertex_y_fade(FadeMesh *mesh, FadePart *part, FadeState_09044_vertex_fade *state)
{
    OVL_FADE_BY_HEIGHT(mesh, part, state);
}
