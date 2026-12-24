#ifndef FFX_GS_PRIMITIVE_H
#define FFX_GS_PRIMITIVE_H

/* Primitives in screen coordinates, built in the scratchpad and sent to the GIF. */
#include "gs_packet.h"

/* A picture of 512 x 416 around the centre of the GS plane (2048, 2048). GS_SUBPIXEL gives sixteenths of a coordinate in the plane,
 * half a point to the left and up, and GS_SCREEN_X and GS_SCREEN_Y the same for a point of the picture. */
#define GS_PLANE_X(x) ((x) + (2048 - 256))
#define GS_PLANE_Y(y) ((y) + (2048 - 208))
#define GS_SUBPIXEL(plane) (((plane) << 4) - 8)
#define GS_SCREEN_X(x) (((x) << 4) + (((2048 - 256) << 4) - 8))
#define GS_SCREEN_Y(y) (((y) << 4) + (((2048 - 208) << 4) - 8))

/* The PRIM register: the kind and its bits */
#define GS_PRIM_LINE 1
#define GS_PRIM_LINE_STRIP 2
#define GS_PRIM_TRIANGLE_STRIP 4
#define GS_PRIM_SPRITE 6
#define GS_PRIM_SMOOTH 0x08                     /* a colour for each vertex */
#define GS_PRIM_TEXTURE 0x10
#define GS_PRIM_BLEND 0x40

/* Plain blocks as in gs_packet.h. The DMA tag for `size` quadwords after it, the GIF tag and its register list. */
#define GS_PRIMITIVE_BEGIN(p, size, tag, registers) \
    { \
        (p) = GS_PACKET; \
        (p)->q = 0; \
        (p)->w[0] = 0x70000000 | (size); \
        (p)++; \
        GS_PRIMITIVE_TAG(p, tag, registers); \
    }

#define GS_PRIMITIVE_TAG(p, tag, registers) \
    { \
        (p)->q = 0; \
        (p)->d[0] = (tag); \
        (p)->d[1] = (registers); \
        (p)++; \
    }

#define GS_PRIMITIVE_COLOR(p, red, green, blue, alpha) \
    { \
        (p)->w[0] = (red); \
        (p)->w[1] = (green); \
        (p)->w[2] = (blue); \
        (p)->w[3] = (alpha); \
        (p)++; \
    }

#define GS_PRIMITIVE_TEXCOORD(p, s, t) \
    { \
        (p)->f[0] = (s); \
        (p)->f[1] = (t); \
        (p)->f[2] = 1.0f; \
        (p)++; \
    }

#define GS_PRIMITIVE_POINT(p, x, y) \
    { \
        (p)->w[0] = (x); \
        (p)->w[1] = (y); \
        (p)->w[2] = 0; \
        (p)->w[3] = 0; \
        (p)++; \
    }

#endif
