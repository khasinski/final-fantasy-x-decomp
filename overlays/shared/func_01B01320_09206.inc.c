/* One function shared by containers 09206, 09630: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
#include "ffx/types.h"

/* Texture coordinates for the textured and lit triangles of a model: its front view (x, y), fitted into a square. */
void SHARED_FN(OmdH *model, UvOut *out)
{
    float min[4];
    float max[4];
    float center[4];
    float unused[4];
    float width, height, scale;
    OmdPrimH *prim;
    T6_LtPt *vertices;
    s32 count;

    SHARED_S1(model, min, max, center, unused);
    width = max[0] - min[0];
    height = max[1] - min[1];
    if (height < width) {
        min[1] -= (width - height) * 0.5f;
        scale = width * (512.0f / 415.0f);
    } else {
        min[0] -= (height - width) * 0.5f;
        scale = height * (512.0f / 415.0f);
    }

    prim = omdPrimitives(model);
    vertices = omdVertices(model);
    count = model->pc;
    while (count > 0) {
        OmdGT3L *face = (OmdGT3L *)(prim + 1);
        if (prim->ptype == OMD_GT3L) {
            s32 i;
            for (i = 0; i < prim->pc; i++) {
                T6_LtPt *a = &vertices[face->vi[0]];
                T6_LtPt *b = &vertices[face->vi[1]];
                T6_LtPt *c = &vertices[face->vi[2]];
                s16 x, y;
                face++;
                x = a->x;
                y = a->y;
                out->u = ((float)x - min[0]) / scale;
                out->v = ((float)y - min[1]) / scale;
                out++;
                x = b->x;
                y = b->y;
                out->u = ((float)x - min[0]) / scale;
                out->v = ((float)y - min[1]) / scale;
                out++;
                x = c->x;
                y = c->y;
                out->u = ((float)x - min[0]) / scale;
                out->v = ((float)y - min[1]) / scale;
                out++;
            }
        }
        count -= prim->pc;
        prim = (OmdPrimH *)face;
    }
}
