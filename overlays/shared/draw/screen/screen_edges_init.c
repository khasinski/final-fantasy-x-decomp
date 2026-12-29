#include "shared/script/opus/mesh_draw.h"

void opus_screen_edge_init(OpusEdgeLines *lines, float *center)
{
    OpusEdgeLine *line = lines->lines;
    float x = center[0] + 2048.0f;
    float y = center[1] + 2048.0f;
    int i;

    lines->unused00 = 0;
    for (i = 0; i < 0x200; i++) {
        line->borderX = (x - 256.0f) + i;
        line->borderY = y - 208.0f;
        line->borderZ = 0;
        line->borderU = i * (1.0f / 512);
        line->borderV = 0;
        line++;
    }
    for (i = 0; i < 0x1A0; i++) {
        line->borderX = x + 256.0f;
        line->borderY = (y - 208.0f) + i;
        line->borderZ = 0;
        line->borderU = 1.0f;
        line->borderV = i * (1.0f / 512);
        line++;
    }
    for (i = 0x1FF; i >= 0; i--) {
        line->borderX = (x - 256.0f) + i;
        line->borderY = y + 208.0f;
        line->borderZ = 0;
        line->borderU = i * (1.0f / 512);
        line->borderV = 0.8125f;
        line++;
    }
    for (i = 0x19F; i >= 0; i--) {
        line->borderX = x - 256.0f;
        line->borderZ = 0;
        line->borderY = (y - 208.0f) + i;
        line++;
        line->borderV = i * (1.0f / 512);
        line->borderU = 0;
    }
    line = lines->lines;
    for (i = 0; i < OPUS_EDGE_LINES; i++) {
        line->centerX = x;
        line->centerY = y;
        line->centerZ = 0;
        line->centerU = (x - 1792.0f) * (1.0f / 512);
        line->centerV = (y - 1840.0f) * (1.0f / 512);
        line->centerColor = 0x80808080;
        line->borderColor = 0x80808080;
        line->unused40 = 0;
        line->unused44 = 0;
        line->progress = 0;
        op_random_p(0.001f);
        line->progressStep = 0.01f;
        line->borderProgress = 0;
        line->borderProgressStep = 0;
        line++;
    }
}
