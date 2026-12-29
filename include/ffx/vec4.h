#ifndef FFX_VEC4_H
#define FFX_VEC4_H

/* 4 floats (x y z w); used by the 0x18F000 vector helpers and the 0x2DD000 matrix code */
typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

/* The VU matrix helpers use four consecutive vectors. The map renderer
 * copies these with doubleword moves. VU buffers add quadword alignment. */
typedef union Matrix4 {
    float m[4][4];
    float flat[16];
    Vec4 rows[4];
} __attribute__((aligned(8))) Matrix4;

#endif
