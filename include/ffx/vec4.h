#ifndef FFX_VEC4_H
#define FFX_VEC4_H

/* 4 floats (x y z w); used by the 0x18F000 vector helpers and the 0x2DD000 matrix code */
typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

/* OP embeds the array directly in four-byte aligned command records.
 * The map renderer copies the same rows with doubleword moves. */
typedef float MatrixRows[4][4];

typedef union Matrix4 {
    MatrixRows m;
    float flat[16];
    Vec4 rows[4];
} __attribute__((aligned(8))) Matrix4;

#endif
