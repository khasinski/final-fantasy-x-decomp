#include "../p6_overlay.h"
#include "vu0.h"

typedef float Matrix[4][4];
typedef struct {
    u8 prefix[0x920];
    u8 *root, *trail, *tip;
    u8 pad92C[8];
    float opacity;
    u8 pad938[8];
    int channel;
} Effect;
typedef struct {
    void *node;
    u16 count[2];
    P6Vec *points[2];
} Query;
typedef struct {
    u32 flags, primitiveOffset, vertexOffset, dataOffset;
    u16 count, vertexCount, zero14;
    union {
        u16 material;
        struct {
            u8 format, mode;
        } bytes;
    } appearance;
    u32 unused18, zero1C;
} Header;
typedef struct {
    u8 mode, type;
    u16 count;
    u32 unused;
    unsigned long data;
} Prim;
typedef struct {
    u32 colors[4];
    u16 indices[4];
} Quad;
typedef struct {
    u32 flags, context;
    u16 material, unusedA;
    u32 zeroC;
    unsigned long offset;
    u32 rgba, zero1C;
    void *matrix[4], *light, *packet, *vertices, *data;
    u32 zero40;
    void *matrix44;
} Draw;

extern Header STRIP_HEADER;
extern void *D_01B00048;
extern Matrix D_01B00980, D_01B00A00, D_01B009C0, D_01B008D0;
extern u32 D_00303550;
extern void QUERY_TRAIL(Query *);
extern void func_002B2F18(int);
extern float func_001ACED8(void);
extern void func_002DD020(void *, void *, void *), func_002DD038(void *, void *, void *),
    func_002DCEC8(void *, void *);
extern void *op1_md_draw(Header *, Draw *);

static inline void convert_color(u32 lanes[4], P6Vec *v) {
    VU0_LQC2(30, 0, v);
    VU0_OP("vmulx.xyzw $vf30, $vf30, $vf31x");
    VU0_OP("vftoi0.xyzw $vf30, $vf30");
    VU0_SQC2(30, 0, lanes);
}

static inline u32 pack_color(const u32 lanes[4]) {
    return (lanes[0] & 255) | ((lanes[1] & 255) << 8) | ((lanes[2] & 255) << 16) | (lanes[3] << 24);
}

static inline void section(P6Vec *dst, P6Vec *center, P6Vec *inner, P6Vec *outer,
                           int finalizeOuter) {
    func_002DD020(dst, center, outer);
    dst[0].w = 1;
    func_002DD020(dst + 1, center, inner);
    dst[1].w = 1;
    func_002DD0B0(dst + 2, center);
    dst[2].w = 1;
    func_002DD038(dst + 3, center, inner);
    dst[3].w = 1;
    func_002DD038(dst + 4, center, outer);
    if (finalizeOuter)
        dst[4].w = 1;
}

void DRAW_GRADED_STRIP(Effect *e) {
    Query q;
    P6Vec last, tip, source, start, delta, inner, outer, center;
    P6Vec colors[3], previous[5], next[5], *vertices;
    Matrix world, view;
    Draw draw;
    u32 gradient[5], channels[3][4] __attribute__((aligned(16)));
    int row;
    float t;
    float width, opacity;
    Header *header = &STRIP_HEADER;
    Prim *primitive;
    Quad *quad;
    int i;
    if (e->opacity <= 0.0f) {
        func_002B2F18(e->channel);
        return;
    }
    q.node = e->trail;
    QUERY_TRAIL(&q);
    func_002DD0B0(&last, q.points[1] + q.count[1] - 1);
    last.w = 1.0f;
    func_002DD0B0(&tip, e->tip + 0xD0);
    func_002DCE38(world, D_01B00A00, e->root + 0xA0);
    opacity = e->opacity;
    colors[0].x = 0.9375f;
    colors[0].y = 0.5f;
    colors[0].z = 0.5f;
    colors[0].w = opacity;
    colors[1].x = 0.5f;
    colors[1].y = 0.125f;
    colors[1].z = 0;
    colors[1].w = opacity * 0.1875f;
    colors[2].x = 0;
    colors[2].y = 0.125f;
    colors[2].z = 0.5f;
    colors[2].w = opacity * 0.0f;
    width = (func_001ACED8() - 1.0f) * 0.3f + 0.1f;
    vertices = (P6Vec *)(((u32)header + 47) & ~15U);
    primitive = (Prim *)(vertices + 10);
    quad = (Quad *)(primitive + 1);
    header->appearance.bytes.format = 72;
    header->appearance.bytes.mode = 0;
    header->count = 1;
    header->vertexCount = 10;
    header->flags = 0;
    header->primitiveOffset = (u8 *)primitive - (u8 *)header;
    header->vertexOffset = (u8 *)vertices - (u8 *)header;
    header->dataOffset = 0;
    header->zero14 = 0;
    header->zero1C = 0;
    func_002DD0C0(view, D_01B00980);
    source.x = tip.x;
    source.y = tip.y;
    source.z = tip.z;
    source.w = 1;
    func_002DCE08(&start, view, &source);
    source.x = last.x;
    source.y = last.y;
    source.z = last.z;
    source.w = 1;
    func_002DCE08(&delta, view, &source);
    func_002DD038(&delta, &delta, &start);
    func_002DCEC8(&inner, &delta);
    {
        float x = inner.x;
        inner.x = inner.y * width;
        inner.y = -x * width;
    }
    inner.z = inner.w = 0;
    outer.x = inner.x * (width * 5.0f);
    outer.y = inner.y * (width * 5.0f);
    outer.z = outer.w = 0;
    VU0_QMTC2(31, 0x437f0000);
    convert_color(channels[2], &colors[2]);
    convert_color(channels[1], &colors[1]);
    convert_color(channels[0], &colors[0]);
    t = 0.0f;
    func_002DD068(&center, &delta, t);
    func_002DD020(&center, &center, &start);
    primitive->mode = 0;
    primitive->type = 4;
    primitive->count = 4;
    primitive->data = 0;
    gradient[0] = gradient[4] = pack_color(channels[2]);
    gradient[1] = gradient[3] = pack_color(channels[1]);
    gradient[2] = pack_color(channels[0]);
    section(previous, &center, &inner, &outer, 1);
    for (i = 0; i < 5; i++)
        ((u_long128 *)vertices)[i] = ((u_long128 *)previous)[i];
    /* The leading row is already in the vertex buffer. Each subsequent row
     * adds four quads connecting the five corresponding vertices. */
    for (row = 1; row < 2; ++row) {
        t += 1.0f;
        func_002DD068(&center, &delta, t);
        func_002DD020(&center, &center, &start);
        /* Retail copies the final vertex before setting its temporary w to one. */
        section(next, &center, &inner, &outer, 0);
        for (i = 0; i < 5; i++)
            ((u_long128 *)vertices)[5 * row + i] = ((u_long128 *)next)[i];
        for (i = 0; i < 4; i++) {
            quad[i].colors[0] = quad[i].colors[2] = gradient[i];
            quad[i].colors[1] = quad[i].colors[3] = gradient[i + 1];
            quad[i].indices[0] = 5 * (row - 1) + i;
            quad[i].indices[1] = 5 * (row - 1) + i + 1;
            quad[i].indices[2] = 5 * row + i;
            quad[i].indices[3] = 5 * row + i + 1;
        }
    }
    ((Prim *)(quad + 4))->type = 255;
    draw.flags = 0x2404;
    draw.context = D_00303550;
    draw.material = header->appearance.material;
    draw.zeroC = 0;
    draw.offset = 0;
    draw.rgba = 0x80808080;
    draw.zero1C = 0;
    draw.zero40 = 0;
    for (i = 0; i < 4; i++)
        draw.matrix[i] = D_01B009C0;
    draw.matrix44 = D_01B009C0;
    draw.light = D_01B008D0;
    draw.packet = D_01B00048;
    draw.vertices = (u8 *)header + header->vertexOffset;
    draw.data = (u8 *)header + header->dataOffset;
    D_01B00048 = op1_md_draw(header, &draw);
}
