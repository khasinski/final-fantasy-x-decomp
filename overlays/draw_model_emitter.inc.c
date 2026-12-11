#include "p6_overlay.h"
#include "trail_ring.h"
#include "vu0.h"

typedef float Matrix[4][4];
typedef struct {
    u16 frame, timer;
} FrameState;
typedef struct {
    s16 offset, duration;
    u32 unused;
} Frame;
typedef struct {
    u8 pad0[6];
    s16 count;
    u8 pad8[8];
    Frame frames[0];
} Animation;
typedef struct {
    u8 pad0[0xA0];
    Matrix transform;
    u8 padE0[0x1C];
    int enabled;
} Attachment;
typedef struct {
    TrailRing ring;
    u8 pad2C[0xA0 - 0x2C];
    Matrix transform;
    u8 padE0[0x1C];
    int enabled;
} TrailAttachment;
typedef struct {
    u32 flags, unused04, offset08, offset0C;
    u8 pad10[6];
    u16 material;
} Model;
typedef struct {
    P6Node node;
    u32 unused1C;
    P6Vec positions[64], velocities[64];
    FrameState animation[64];
    Attachment *root;
    TrailAttachment *trail;
    Attachment *tip;
    Animation *sprite;
    Model *model;
    float opacity;
    u32 unused938;
    s8 cooldown;
    u8 cursor, pad93E[10];
    int directional;
} Emitter;
typedef struct {
    u32 flags, drawContext;
    u16 material, pad0A;
    u32 zero0C;
    unsigned long offset;
    union {
        u32 rgba;
        u8 channel[4];
    } color;
    u32 zero1C;
    void *matrix[4], *unused30, *packet, *data08, *data0C;
    u32 zero40;
    void *matrix44;
    u32 field48;
    u8 field4C, field4D, reserved4E[26];
} ModelDraw;
typedef struct {
    u16 unused, drawFlags;
    union {
        u32 rgba;
        u8 channel[4];
    } color;
    unsigned long offset;
    void *matrix, *packet;
    u8 field18, padding[3];
    void *secondMatrix;
    u8 reserved20[16];
} SpriteDraw;

extern Matrix D_01B00980, D_01B009C0, D_01B00A00;
extern int D_01B00040;
extern void *D_01B00048;
extern u32 D_00303550;
extern void (*ROTATIONS[])(void *, u32 *);
extern void VISIT_ATTACHMENT(P6Iter *), VISIT_TRAIL(P6Iter *);
extern void QUERY_TRAIL(TrailQuery *), UPDATE_EMITTER(Emitter *, int);
extern u32 func_001ACEA0(void);
extern float func_001ACED8(void);
extern void *op1_md_draw(Model *, ModelDraw *);
extern void *func_002CD590(void *, SpriteDraw *);

static inline void visit_attachment(P6Node *node, u8 mark)
{
    P6Iter visit;
    visit.cur = node;
    visit.mark = mark;
    VISIT_ATTACHMENT(&visit);
}
static inline void visit_trail(P6Node *node, u8 mark)
{
    P6Iter visit;
    visit.cur = node;
    visit.mark = mark;
    VISIT_TRAIL(&visit);
}

static inline void random_rotation(Matrix m)
{
    u32 angles[4];
    angles[0] = func_001ACEA0();
    angles[1] = func_001ACEA0();
    ROTATIONS[0](m, angles);
}

static inline void draw_emitter(P6Iter *it)
{
    Emitter *e;
    TrailQuery query;
    P6Vec unusedQ[3];
    Matrix world;
    P6Vec unusedW[6];
    P6Vec position, tip;
    P6Vec unusedT;
    ModelDraw modelDraw;
    TrailAttachment *trail;
    Animation *animation;
    float opacity;
    int i, j, count;
    P6Vec *p, *v;
    FrameState *state;

    e = (Emitter *)it->cur;
    opacity = e->opacity;
    visit_attachment((P6Node *)e->root, it->mark);
    visit_trail((P6Node *)e->trail, it->mark);
    visit_attachment((P6Node *)e->tip, it->mark);
    e = (Emitter *)it->cur;
    trail = e->trail;
    query.ring = &trail->ring;
    QUERY_TRAIL(&query);
    func_002DD0B0(&position, (P6Vec *)query.points[1] + query.count[1] - 1);
    position.w = 1.0f;
    func_002DD0B0(&tip, e->tip->transform[3]);
    func_002DCE38(world, D_01B00A00, e->root->transform);
    if (trail->enabled) {
        Model *m;
        struct { Matrix effect; } matrices;
        random_rotation(matrices.effect);
        func_002DCE38(matrices.effect, matrices.effect, e->root->transform);
        func_002DD068(matrices.effect[0], matrices.effect[0], 0.0004f);
        func_002DD068(matrices.effect[1], matrices.effect[1], 0.0004f);
        func_002DD068(matrices.effect[2], matrices.effect[2], 0.0004f);
        func_002DD0B0(matrices.effect[3], &position);
        func_002DCE38(matrices.effect, D_01B00A00, matrices.effect);
        m = e->model;
        if (m->flags & 1)
            modelDraw.flags = 128;
        else
            modelDraw.flags = 0;
        if (!(m->flags & 2))
            modelDraw.flags |= 16;
        modelDraw.zero1C = 0;
        modelDraw.material = m->material;
        modelDraw.data08 = (u8 *)m + m->offset08;
        modelDraw.data0C = (u8 *)m + m->offset0C;
        modelDraw.zero0C = 0;
        modelDraw.offset = 0;
        modelDraw.zero40 = 0;
        modelDraw.drawContext = D_00303550;
        modelDraw.matrix[0] = matrices.effect;
        modelDraw.matrix44 = matrices.effect;
        modelDraw.matrix[1] = matrices.effect;
        modelDraw.matrix[2] = matrices.effect;
        modelDraw.color.rgba = 0x80808080;
        modelDraw.color.channel[3] = (int)(opacity * 128.0f);
        modelDraw.matrix[3] = matrices.effect;
        modelDraw.packet = D_01B00048;
        D_01B00048 = op1_md_draw(m, &modelDraw);
    }
    UPDATE_EMITTER(e, 0);
    if (!trail->enabled)
        return;
    {
    struct { Matrix local, projected; } matrices;
    SpriteDraw spriteDraw;
    p = e->positions;
    animation = e->sprite;
    v = e->velocities;
    state = e->animation;
    if (!D_01B00040)
        e->cooldown--;
    if (e->cooldown <= 0) {
        count = (func_001ACEA0() & 3) + 1;
        for (j = 0; j < count; j++) {
            i = e->cursor & 63;
            /* DEBT(REG): the empty asm adds a use/set of i so global alloc ranks it above v and keeps i in s1. */
            __asm__("" : "+r"(i));
            state[i].timer = state[i].frame = 0;
            func_002DD0B0(&p[i], &position);
            if (e->directional) {
                func_002DD068(&v[i], trail->transform[3], -((func_001ACED8() - 0.99f) * 5.0f + 3.0f));
                v[i].x += (func_001ACED8() - 1.49f) * 3.0f;
                v[i].y += (func_001ACED8() - 1.49f) * 3.0f;
                v[i].z += (func_001ACED8() - 1.49f) * 3.0f;
            } else {
                v[i].x = (0.1f - (func_001ACED8() - 0.99f) * 0.2f) * 0.1f;
                v[i].z = (0.1f - (func_001ACED8() - 0.99f) * 0.2f) * 0.1f;
                v[i].y = -((func_001ACED8() - 0.99f) * 8.0f + 1.0f);
            }
            v[i].w = opacity;
            e->cooldown = 1;
            e->cursor++;
        }
    }
    func_002DCE38(world, D_01B00980, e->root->transform);
    matrices.local[0][1] = 0;
    matrices.local[0][2] = 0;
    matrices.local[0][3] = 0;
    matrices.local[1][0] = 0;
    matrices.local[1][2] = 0;
    matrices.local[1][3] = 0;
    matrices.local[2][0] = 0;
    matrices.local[2][1] = 0;
    matrices.local[2][3] = 0;
    spriteDraw.color.rgba = 0x80808080;
    spriteDraw.secondMatrix = matrices.projected;
    spriteDraw.offset = 0;
    spriteDraw.matrix = matrices.projected;
    spriteDraw.field18 = 0;
    spriteDraw.drawFlags = 128;
    spriteDraw.packet = D_01B00048;
    i = e->cursor;
    if (i > 64)
        i = 64;
    for (; i > 0; state++, p++, i--, v++) {
        spriteDraw.color.channel[3] = (int)(v->w * 255.0f);
        if (!spriteDraw.color.channel[3])
            continue;
        matrices.local[0][0] = matrices.local[1][1] = matrices.local[2][2] = (1.0f - v->w) * 0.04f + 0.015f;
        func_002DCE08(matrices.local[3], world, p);
        func_002DCE38(matrices.projected, D_01B009C0, matrices.local);
        if ((int)state->frame < animation->count) {
            Frame *f = &animation->frames[state->frame];
            spriteDraw.packet = func_002CD590((u8 *)animation + f->offset, &spriteDraw);
            state->timer += 256;
            if (state->timer >= f->duration) {
                state->timer = state->timer - f->duration;
                state->frame++;
                if (state->frame >= animation->count) {
                    state->frame = 0;
                    state->timer = 0;
                }
            }
        }
        if (!D_01B00040) {
            VU0_LQC2(1, 0, p);
            VU0_LQC2(2, 0, v);
            VU0_LQC2(3, 0, p);
            VU0_OP("vadd.xyz $vf3, $vf1, $vf2");
            VU0_SQC2(3, 0, p);
            if (e->directional) {
                v->x = 0.85f;
                VU0_LQC2(1, 0, v);
                VU0_LQC2(2, 0, v);
                VU0_OP("vmulx.xyz $vf2, $vf2, $vf1x");
                VU0_SQC2(2, 0, v);
            } else
                v->y *= 0.85f;
            v->w *= 0.75f;
        }
    }
    D_01B00048 = spriteDraw.packet;
}
}

void MODEL_EMITTER_DRAW(P6Iter *it)
{
    P6Node *parent = it->cur, *child;

    if (parent->mark == it->mark)
        it->done = 0;
    else {
        for (child = parent->last; child != parent;) {
            it->cur = child;
            child = child->prev;
            it->cur->vt->fn[7](it);
        }
        it->cur = parent;
        parent->mark = it->mark;
        it->done = 1;
    }
    if (it->done & 1)
        draw_emitter(it);
}
