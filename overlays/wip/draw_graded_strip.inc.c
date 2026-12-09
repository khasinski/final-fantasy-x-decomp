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
/* Binary prefix of OmdH, through vna. An OMD's pa, va and na fields
 * are byte offsets from the beginning of its backing storage. */
typedef struct {
    s32 flag, pa, va, na;
    s16 pc, vc, nc;
    u8 alpha, alphafix;
    s16 reserved[2];
    s32 vna;
} Header;
/* OmdPrimH and OmdG4 layouts used by the resident model renderer. */
typedef struct {
    s8 flag, ptype;
    s16 pc;
    u8 tno, timposx, res[2];
    union {
        u32 word[2];
        unsigned long packed;
    } tex0;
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
    /* func_002C19A0 copies the complete quadword at +0x40. */
    u32 value48;
    u8 value4C, value4D, reserved4E[34];
} Draw;

/* Both overlays reserve zero-filled storage before the next resource. */
extern u8 STRIP_HEADER[] __attribute__((aligned(16)));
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
    struct {
        P6Vec colors[3], last, tip;
        Matrix world;
        struct {
            u8 *backing;
            void *slots[2];
            Matrix *projection;
            void *unused10;
            P6Vec *colors[3];
            float width, tip[3], last[3];
        } strip;
        Query q;
        Draw draw;
        P6Vec start, delta, inner, outer, center, source;
        Matrix view;
        u32 channels[3][4];
        P6Vec previous[5], next[5];
    } work;
    P6Vec *vertices;
    u32 gradient[5];
    int row;
    float t;
    float width, opacity;
    Header *header;
    Prim *primitive;
    Quad *quad;
    int i;
    if (e->opacity <= 0.0f) {
        func_002B2F18(e->channel);
        return;
    }
    work.q.node = e->trail;
    QUERY_TRAIL(&work.q);
    func_002DD0B0(&work.last, work.q.points[1] + work.q.count[1] - 1);
    work.last.w = 1.0f;
    func_002DD0B0(&work.tip, e->tip + 0xD0);
    func_002DCE38(work.world, D_01B00A00, e->root + 0xA0);
    opacity = e->opacity;
    work.colors[0].x = 0.9375f;
    work.colors[0].y = 0.5f;
    work.colors[0].z = 0.5f;
    work.colors[0].w = opacity;
    work.colors[1].x = 0.5f;
    work.colors[1].y = 0.125f;
    work.colors[1].z = 0;
    work.colors[1].w = opacity * 0.1875f;
    work.colors[2].x = 0;
    work.colors[2].y = 0.125f;
    work.colors[2].z = 0.5f;
    work.colors[2].w = opacity * 0.0f;
    work.strip.backing = STRIP_HEADER;
    work.strip.projection = &D_01B00980;
    work.strip.colors[0] = &work.colors[0];
    work.strip.colors[1] = &work.colors[1];
    work.strip.colors[2] = &work.colors[2];
    width = (func_001ACED8() - 1.0f) * 0.3f + 0.1f;
    work.strip.width = width;
    work.strip.tip[0] = work.tip.x;
    work.strip.tip[1] = work.tip.y;
    work.strip.tip[2] = work.tip.z;
    work.strip.last[0] = work.last.x;
    work.strip.last[1] = work.last.y;
    work.strip.last[2] = work.last.z;
    header = (Header *)work.strip.backing;
    {
        u8 *base = work.strip.backing;
        u32 first = sizeof(Header) + (-(u32)(base + sizeof(Header)) & 15U);
        vertices = (P6Vec *)(base + first);
        primitive = (Prim *)(base + first + 10 * sizeof(P6Vec));
        quad = (Quad *)(base + first + 10 * sizeof(P6Vec) + sizeof(Prim));
    }
    header->alpha = 72;
    header->alphafix = 0;
    header->pc = 1;
    header->vc = 10;
    header->flag = 0;
    header->pa = (u8 *)primitive - work.strip.backing;
    header->va = (u8 *)vertices - work.strip.backing;
    header->na = 0;
    header->nc = 0;
    header->vna = 0;
    func_002DD0C0(work.view, work.strip.projection);
    work.source.x = work.strip.tip[0];
    work.source.y = work.strip.tip[1];
    work.source.z = work.strip.tip[2];
    work.source.w = 1;
    func_002DCE08(&work.start, work.view, &work.source);
    work.source.x = work.strip.last[0];
    work.source.y = work.strip.last[1];
    work.source.z = work.strip.last[2];
    work.source.w = 1;
    func_002DCE08(&work.delta, work.view, &work.source);
    func_002DD038(&work.delta, &work.delta, &work.start);
    func_002DCEC8(&work.inner, &work.delta);
    {
        float x = work.inner.x;
        work.inner.x = work.inner.y * work.strip.width;
        work.inner.y = -x * work.strip.width;
    }
    work.inner.z = work.inner.w = 0;
    work.outer.x = work.inner.x * (work.strip.width * 5.0f);
    work.outer.y = work.inner.y * (work.strip.width * 5.0f);
    work.outer.z = work.outer.w = 0;
    VU0_QMTC2(31, 0x437f0000);
    convert_color(work.channels[0], work.strip.colors[2]);
    convert_color(work.channels[1], work.strip.colors[1]);
    convert_color(work.channels[2], work.strip.colors[0]);
    t = 0.0f;
    func_002DD068(&work.center, &work.delta, t);
    func_002DD020(&work.center, &work.center, &work.start);
    primitive->flag = 0;
    primitive->ptype = 4;
    primitive->pc = 4;
    primitive->tex0.packed = 0;
    gradient[0] = gradient[4] = pack_color(work.channels[0]);
    gradient[1] = gradient[3] = pack_color(work.channels[1]);
    gradient[2] = pack_color(work.channels[2]);
    section(work.previous, &work.center, &work.inner, &work.outer, 1);
    for (i = 0; i < 5; i++)
        ((u_long128 *)vertices)[i] = ((u_long128 *)work.previous)[i];
    /* The leading row is already in the vertex buffer. Each subsequent row
     * adds four quads connecting the five corresponding vertices. */
    for (row = 1; row < 2; ++row) {
        t += 1.0f;
        func_002DD068(&work.center, &work.delta, t);
        func_002DD020(&work.center, &work.center, &work.start);
        /* Retail copies the final vertex before setting its temporary w to one. */
        section(work.next, &work.center, &work.inner, &work.outer, 0);
        for (i = 0; i < 5; i++)
            ((u_long128 *)vertices)[5 * row + i] = ((u_long128 *)work.next)[i];
        for (i = 0; i < 4; i++) {
            quad[i].colors[0] = quad[i].colors[2] = gradient[i];
            quad[i].colors[1] = quad[i].colors[3] = gradient[i + 1];
            quad[i].indices[0] = 5 * (row - 1) + i;
            quad[i].indices[1] = 5 * (row - 1) + i + 1;
            quad[i].indices[2] = 5 * row + i;
            quad[i].indices[3] = 5 * row + i + 1;
        }
    }
    ((Prim *)(work.strip.backing + header->pa + sizeof(Prim) + 4 * sizeof(Quad)))->ptype = -1;
    work.draw.flags = 0x2404;
    work.draw.context = D_00303550;
    work.draw.material = header->alpha | ((u16)header->alphafix << 8);
    work.draw.zeroC = 0;
    work.draw.offset = 0;
    work.draw.rgba = 0x80808080;
    work.draw.zero1C = 0;
    work.draw.zero40 = 0;
    work.draw.matrix[0] = work.draw.matrix[1] = work.draw.matrix[2] = work.draw.matrix[3] =
        D_01B009C0;
    work.draw.matrix44 = D_01B009C0;
    work.draw.light = D_01B008D0;
    work.draw.packet = D_01B00048;
    work.draw.vertices = STRIP_HEADER + header->va;
    work.draw.data = STRIP_HEADER + header->na;
    D_01B00048 = op1_md_draw(header, &work.draw);
}
