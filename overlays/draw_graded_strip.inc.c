/* Build a ten-vertex strip across the trail using three colour bands. */
#include "p6_overlay.h"
#include "vu0.h"
#include "trail_effect.h"

typedef float Matrix[4][4];
typedef struct {
    u32 flags, context;
    u16 material, unusedA;
    u32 zeroC;
    unsigned long offset;
    u32 rgba, zero1C;
    void *matrix[4], *light, *packet, *vertices, *data;
    u32 zero40;
    void *matrix44;
    u32 value48;
    u8 value4C, value4D, reserved4E[2];
} Draw;
typedef struct {
    u8 *backing;
    void *slots[2];
    Matrix *projection;
    void *unused10;
    EgoFloat4 *colors[3];
    float width, tip[3], last[3];
} Strip;

/* Both overlays reserve zero-filled storage before the next resource. */
extern u8 STRIP_HEADER[] __attribute__((aligned(16)));
extern void *D_01B00048;
extern Matrix D_01B00980, D_01B00A00, D_01B009C0, D_01B008D0;
extern u32 g_SgPacketPtr;
extern void QUERY_TRAIL(TrailQuery *);
extern float frnd(void);
extern void sceVu0AddVector(void *, void *, void *), sceVu0SubVector(void *, void *, void *),
    sceVu0Normalize(void *, void *);
extern void *op1_md_draw(TrailHeader *, Draw *);

static inline void build_strip(Strip *s) {
    EgoFloat4 start, delta, inner, outer, center, source, spare2;
    Matrix view;
    u32 channels[3][4];
    EgoFloat4 previous[5], next[5];
    u32 rowA[5], rowB[5];
    Strip *sv = s;
    u8 *p;
    /* DEBT(REG): Keep the first colour destination in a1 through the scale calculation. */
    register u32 *c0p __asm__("$5");
    u32 *c1p;
    /* DEBT(REG): Hold the final colour destination in v1 across the VU conversions. */
    register u32 *c2p __asm__("$3");
    TrailHeader *header;
    EgoFloat4 *vertices;
    TrailPrim *primitive;
    TrailQuad *quad;
    float t, step = 1.0f;
    int row, index;
    /* DEBT(REG): Load the 255.0f bit pattern in v0 for the transfer to vf31. */
    register u32 scale __asm__("$2");
    u32 c0, c1, c2;

    p = s->backing;
    header = (TrailHeader *)p;
    p = (u8 *)(((uptr)p + sizeof(TrailHeader) + 15) & ~(uptr)15);
    vertices = (EgoFloat4 *)p;
    p += 10 * sizeof(EgoFloat4);
    primitive = (TrailPrim *)p;
    quad = (TrailQuad *)(primitive + 1);
    /* DEBT(ORDER): Keep the strip pointer and quad cursor live before writing blend alpha. */
    __asm__("" : "+r"(sv) : "r"(quad));
    header->blend.b.alpha = 72;
    header->flag = 0;
    header->pa = p - (u8 *)header;
    /* DEBT(ORDER): Keep the packet pointer live through the primitive offset store. */
    __asm__("" : "+r"(p));
    header->na = 0;
    header->blend.b.alphafix = 0;
    header->va = (u8 *)vertices - (u8 *)header;
    header->nc = 0;
    header->vna = 0;
    header->pc = 1;
    header->vc = 10;
    sceVu0CopyMatrix(view, s->projection);
    source.x = s->tip[0];
    source.y = s->tip[1];
    source.z = s->tip[2];
    source.w = 1.0f;
    sceVu0ApplyMatrix(&start, view, &source);
    source.x = s->last[0];
    source.y = s->last[1];
    source.z = s->last[2];
    source.w = 1.0f;
    sceVu0ApplyMatrix(&delta, view, &source);
    sceVu0SubVector(&delta, &delta, &start);
    sceVu0Normalize(&inner, &delta);
    t = inner.x;
    inner.x = inner.y * s->width;
    c0p = channels[0];
    c2p = channels[2];
    inner.z = inner.w = 0;
    outer.x = inner.x * (s->width * 5.0f);
    inner.y = -t * s->width;
    outer.y = inner.y * (s->width * 5.0f);
    outer.z = outer.w = 0;
    c1p = channels[1];
    /* DEBT(ORDER): Finish the outer vector before using v0 for the colour scale. */
    __asm__("" : "+r"(c0p) : "m"(outer) : "$2");
    scale = 0x437f0000;
    __asm__ volatile("qmtc2 %0, $vf31" : : "r"(scale));
    __asm__ volatile("lqc2 $vf30, 0(%0)" : : "r"(sv->colors[2]) : "memory");
    __asm__ volatile("vmulx.xyzw $vf30, $vf30, $vf31x");
    __asm__ volatile("vftoi0.xyzw $vf30, $vf30");
    __asm__ volatile("sqc2 $vf30, 0(%0)" : : "r"(c0p) : "memory");
    __asm__ volatile("lqc2 $vf30, 0(%0)" : : "r"(sv->colors[1]) : "memory");
    __asm__ volatile("vmulx.xyzw $vf30, $vf30, $vf31x");
    __asm__ volatile("vftoi0.xyzw $vf30, $vf30");
    __asm__ volatile("sqc2 $vf30, 0(%0)" : : "r"(c1p) : "memory");
    __asm__ volatile("lqc2 $vf30, 0(%0)" : : "r"(sv->colors[0]) : "memory");
    __asm__ volatile("vmulx.xyzw $vf30, $vf30, $vf31x");
    __asm__ volatile("vftoi0.xyzw $vf30, $vf30");
    __asm__ volatile("sqc2 $vf30, 0(%0)" : : "r"(c2p) : "memory");
    t = 0.0f;
    sceVu0ScaleVector(&center, &delta, t);
    sceVu0AddVector(&center, &center, &start);
    primitive->flag = 0;
    primitive->ptype = 4;
    primitive->pc = 4;
    primitive->tex0 = 0;
    c0 = (channels[0][0] & 255) | ((channels[0][1] & 255) << 8) | ((channels[0][2] & 255) << 16) | ((channels[0][3] & 255) << 24);
    c1 = (channels[1][0] & 255) | ((channels[1][1] & 255) << 8) | ((channels[1][2] & 255) << 16) | ((channels[1][3] & 255) << 24);
    c2 = (channels[2][0] & 255) | ((channels[2][1] & 255) << 8) | ((channels[2][2] & 255) << 16) | ((channels[2][3] & 255) << 24);
    rowA[0] = c0;
    rowA[1] = c1;
    rowA[2] = c2;
    rowA[3] = c1;
    rowB[2] = c2;
    rowA[4] = c0;
    rowB[0] = c0;
    rowB[1] = c1;
    rowB[3] = c1;
    rowB[4] = c0;
    sceVu0AddVector(&previous[0], &center, &outer);
    previous[0].w = 1.0f;
    sceVu0AddVector(&previous[1], &center, &inner);
    previous[1].w = 1.0f;
    sceVu0CopyVector(&previous[2], &center);
    previous[2].w = 1.0f;
    sceVu0SubVector(&previous[3], &center, &inner);
    previous[3].w = 1.0f;
    sceVu0SubVector(&previous[4], &center, &outer);
    previous[4].w = 1.0f;
    ((u_long128 *)vertices)[0] = ((u_long128 *)previous)[0];
    ((u_long128 *)vertices)[1] = ((u_long128 *)previous)[1];
    ((u_long128 *)vertices)[2] = ((u_long128 *)previous)[2];
    ((u_long128 *)vertices)[3] = ((u_long128 *)previous)[3];
    ((u_long128 *)vertices)[4] = ((u_long128 *)previous)[4];
    vertices += 5;
    index = 5;
    row = 0;
    while (1) {
        t += step;
        sceVu0ScaleVector(&center, &delta, t);
        sceVu0AddVector(&center, &center, &start);
        sceVu0AddVector(&next[0], &center, &outer);
        next[0].w = 1.0f;
        sceVu0AddVector(&next[1], &center, &inner);
        next[1].w = 1.0f;
        sceVu0CopyVector(&next[2], &center);
        next[2].w = 1.0f;
        sceVu0SubVector(&next[3], &center, &inner);
        next[3].w = 1.0f;
        sceVu0SubVector(&next[4], &center, &outer);
        ((u_long128 *)vertices)[0] = ((u_long128 *)next)[0];
        quad[0].colors[0] = rowA[0];
        ((u_long128 *)vertices)[1] = ((u_long128 *)next)[1];
        ((u_long128 *)vertices)[2] = ((u_long128 *)next)[2];
        quad[0].colors[1] = rowA[1];
        quad[0].colors[2] = rowB[0];
        quad[0].colors[3] = rowB[1];
        quad[0].indices[1] = index - 4;
        quad[0].indices[2] = index;
        quad[0].indices[0] = index - 5;
        quad[1].colors[0] = rowA[1];
        quad[1].colors[1] = rowA[2];
        ((u_long128 *)vertices)[3] = ((u_long128 *)next)[3];
        quad[1].colors[2] = rowB[1];
        next[4].w = 1.0f;
        ((u_long128 *)vertices)[4] = ((u_long128 *)next)[4];
        quad[1].indices[0] = index - 4;
        quad[1].colors[3] = rowB[2];
        quad[0].indices[3] = index + 1;
        quad[1].indices[1] = index - 3;
        quad[1].indices[2] = index + 1;
        quad[2].indices[0] = index - 3;
        quad[2].colors[0] = rowA[2];
        quad[2].colors[1] = rowA[3];
        quad[2].colors[2] = rowB[2];
        quad[1].indices[3] = index + 2;
        quad[2].indices[1] = index - 2;
        quad[2].indices[3] = index + 3;
        quad[2].colors[3] = rowB[3];
        quad[3].colors[0] = rowA[3];
        quad[3].colors[1] = rowA[4];
        quad[3].colors[2] = rowB[3];
        quad[2].indices[2] = index + 2;
        quad[3].colors[3] = rowB[4];
        quad[3].indices[0] = index - 2;
        quad[3].indices[1] = index - 1;
        quad[3].indices[2] = index + 3;
        quad[3].indices[3] = index + 4;
        quad += 4;
        if (++row > 0)
            break;
        index += 5;
        vertices += 5;
        ((u_long128 *)previous)[0] = ((u_long128 *)next)[0];
        ((u_long128 *)previous)[1] = ((u_long128 *)next)[1];
        ((u_long128 *)previous)[2] = ((u_long128 *)next)[2];
        ((u_long128 *)previous)[3] = ((u_long128 *)next)[3];
        ((u_long128 *)previous)[4] = ((u_long128 *)next)[4];
    }
    {
        uptr tail = (uptr)quad + 3;
        p = (u8 *)(tail & ~(uptr)3);
    }
    ((TrailPrim *)p)->ptype = -1;
    s->backing = (u8 *)(((uptr)(p + sizeof(TrailPrim)) + 15) & ~(uptr)15);
}

void DRAW_GRADED_STRIP(void *node, void *unused) {
    TrailEffect *e = node;
    EgoFloat4 colors[3], last, tip;
    Matrix world;
    Strip strip;
    TrailQuery q;
    Draw draw;
    u32 spare[8];
    TrailHeader *header;
    float opacity, width;

    if (e->stripOpacity <= 0.0f) {
        op_func_after_ot3d_free(e->gradedCallbackId);
        return;
    }
    q.ring = &e->trail->ring;
    QUERY_TRAIL(&q);
    sceVu0CopyVector(&last, (EgoFloat4 *)q.points[1] + q.count[1] - 1);
    last.w = 1.0f;
    sceVu0CopyVector(&tip, e->tip->world[3]);
    sceVu0MulMatrix(world, D_01B00A00, trailWorldMatrix(e));
    opacity = e->stripOpacity;
    colors[1].w = opacity * 0.1875f;
    strip.colors[0] = &colors[0];
    colors[1].x = 0.5f;
    colors[0].x = 0.9375f;
    colors[1].y = 0.125f;
    colors[2].y = 0.125f;
    colors[1].z = 0;
    colors[0].y = 0.5f;
    colors[0].z = 0.5f;
    colors[0].w = opacity;
    colors[2].z = 0.5f;
    colors[2].w = opacity * 0.0f;
    strip.backing = STRIP_HEADER;
    strip.colors[1] = &colors[1];
    colors[2].x = 0;
    strip.colors[2] = &colors[2];
    strip.projection = &D_01B00980;
    width = (frnd() - 1.0f) * 0.3f + 0.1f;
    strip.width = width;
    strip.tip[0] = tip.x;
    strip.tip[1] = tip.y;
    strip.tip[2] = tip.z;
    strip.last[0] = last.x;
    strip.last[1] = last.y;
    strip.last[2] = last.z;

    build_strip(&strip);
    header = (TrailHeader *)STRIP_HEADER;
    draw.flags = 0x2404;
    draw.material = header->blend.material;
    draw.zero1C = 0;
    draw.vertices = (u8 *)header + header->va;
    draw.zeroC = 0;
    draw.offset = 0;
    draw.data = (u8 *)header + header->na;
    draw.zero40 = 0;
    draw.matrix[0] = D_01B009C0;
    draw.context = g_SgPacketPtr;
    draw.matrix44 = D_01B009C0;
    draw.matrix[1] = D_01B009C0;
    draw.rgba = 0x80808080;
    draw.light = D_01B008D0;
    draw.matrix[2] = D_01B009C0;
    draw.matrix[3] = D_01B009C0;
    draw.packet = D_01B00048;
    D_01B00048 = op1_md_draw(header, &draw);
}
