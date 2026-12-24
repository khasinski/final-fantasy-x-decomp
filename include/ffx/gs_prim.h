#ifndef FFX_GS_PRIM_H
#define FFX_GS_PRIM_H

/* PRIM register, as in the prim field of SCE_GIF_SET_TAG: the primitive and its attributes */
#define GS_PRIM_POINT 0
#define GS_PRIM_LINE 1
#define GS_PRIM_LINE_STRIP 2
#define GS_PRIM_TRIANGLE 3
#define GS_PRIM_TRIANGLE_STRIP 4
#define GS_PRIM_TRIANGLE_FAN 5
#define GS_PRIM_SPRITE 6
#define GS_PRIM_GOURAUD 0x8
#define GS_PRIM_TEXTURED 0x10
#define GS_PRIM_FOG 0x20
#define GS_PRIM_BLEND 0x40
#define GS_PRIM_UV 0x100 /* texture coordinates in texels (UV), not ST */

/* The second word of a GIF tag lists its registers, one hexadecimal digit each, the first register in the lowest:
 * 0 PRIM, 1 RGBAQ, 2 ST, 3 UV, 4 XYZF2, 5 XYZ2, 6 TEX0_1, 0xE A+D (value and register number), 0xF NOP. */

#endif
