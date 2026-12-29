#include "common.h"

extern float sinf(float);

static inline float lerp(float a, float b, float t)
{
    return (1.0f - t) * a + t * b;
}

void warp_grid_build_uvs(float *out, float phase)
{
    float y = 0.0f;
    float strength = sinf(phase);
    int row;

    for (row = 0; row < 33; row++) {
        float bendY = sinf((float)row / 32.0f * 3.1415927f);
        float x = 0.0f;
        float waveU = lerp(0.0f, 25.132742f, bendY);
        float waveV = lerp(1.5707964f, 0.7853982f, bendY);
        int column;

        for (column = 0; column < 33; column++) {
            float bendX = sinf(x * 3.1415927f);
            float u = lerp(0.0f, 0.7853982f, bendX);
            float v;

            u = u * sinf(u) * strength;
            v = waveU * sinf(u) * strength;
            u = sinf(sinf(u) * sinf(v)) * 0.4f * bendX + x;
            if (u < 0.0f) {
                u = 0.0f;
            } else if (u > 1.0f) {
                u = 1.0f;
            }
            out[0] = u;

            v = lerp(-12.566371f, 12.566371f, sinf(x));
            u = waveV * sinf(waveV) * strength;
            v = v * sinf(u) * strength;
            v = sinf(sinf(u) * sinf(v)) * 0.3f * bendY + y;
            if (v < 0.01f) {
                v = 0.01f;
            }
            if (v < 0.0f) {
                v = 0.0f;
            } else if (v > 0.8125f) {
                v = 0.8125f;
            }
            out[1] = v;

            x += 1.0f / 32.0f;
            out += 2;
        }
        y += 0.8125f / 32.0f;
    }
}
