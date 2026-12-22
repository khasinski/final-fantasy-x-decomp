#include "p6_overlay.h"
#include "trail_effect.h"
#include "sprite_animation.h"
#include "vu0.h"

typedef float Matrix[4][4];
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
extern Matrix D_01B00980, D_01B009C0, D_01B00A00;
extern int D_01B00040;
extern void *D_01B00048;
extern u32 D_00303550;
extern void (*ROTATIONS[])(void *, u32 *);
extern void VISIT_ATTACHMENT(EgoIter *), VISIT_TRAIL(EgoIter *);
extern void QUERY_TRAIL(TrailQuery *), UPDATE_EMITTER(TrailEffect *, int);
extern u32 func_001ACEA0(void);
extern float func_001ACED8(void);
extern void *op1_md_draw(TrailModel *, ModelDraw *);

static inline void visit_attachment(EgoNode *node, u8 mark)
{
    EgoIter visit;
    visit.cur = node;
    visit.mark = mark;
    VISIT_ATTACHMENT(&visit);
}
static inline void visit_trail(EgoNode *node, u8 mark)
{
    EgoIter visit;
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

static inline void draw_emitter(EgoIter *it)
{
    TrailEffect *e;
    TrailQuery query;
    EgoFloat4 unusedQ[3];
    Matrix world;
    EgoFloat4 unusedW[6];
    EgoFloat4 position, tip;
    EgoFloat4 unusedT;
    ModelDraw modelDraw;
    TrailAttachment *trail;
    ShapeAnimation *animation;
    float opacity;
    int i, j, count;
    EgoFloat4 *p, *v;
    SpriteFrameCursor *state;

    e = (TrailEffect *)it->cur;
    opacity = e->stripOpacity;
    visit_attachment((EgoNode *)e->root, it->mark);
    visit_trail((EgoNode *)e->trail, it->mark);
    visit_attachment((EgoNode *)e->tip, it->mark);
    e = (TrailEffect *)it->cur;
    trail = e->trail;
    query.ring = &trail->ring;
    QUERY_TRAIL(&query);
    func_002DD0B0(&position, (EgoFloat4 *)query.points[1] + query.count[1] - 1);
    position.w = 1.0f;
    func_002DD0B0(&tip, e->tip->world[3]);
    func_002DCE38(world, D_01B00A00, trailWorldMatrix(e));
    if (trail->hit) {
        TrailModel *m;
        struct { Matrix effect; } matrices;
        random_rotation(matrices.effect);
        func_002DCE38(matrices.effect, matrices.effect, trailWorldMatrix(e));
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
    if (!trail->hit)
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
            if (e->projected) {
                func_002DD068(&v[i], trail->direction, -((func_001ACED8() - 0.99f) * 5.0f + 3.0f));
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
    func_002DCE38(world, D_01B00980, trailWorldMatrix(e));
    matrices.local[0][1] = 0;
    matrices.local[0][2] = 0;
    matrices.local[0][3] = 0;
    matrices.local[1][0] = 0;
    matrices.local[1][2] = 0;
    matrices.local[1][3] = 0;
    matrices.local[2][0] = 0;
    matrices.local[2][1] = 0;
    matrices.local[2][3] = 0;
    spriteDraw.color = 0x80808080;
    spriteDraw.secondMatrix = matrices.projected;
    spriteDraw.packedParams = 0;
    spriteDraw.matrix = matrices.projected;
    spriteDraw.field18 = 0;
    spriteDraw.flags = 128;
    spriteDraw.packet = D_01B00048;
    i = e->cursor;
    if (i > 64)
        i = 64;
    for (; i > 0; state++, p++, i--, v++) {
        ((u8 *)&spriteDraw.color)[3] = (int)(v->w * 255.0f);
        if (!((u8 *)&spriteDraw.color)[3])
            continue;
        matrices.local[0][0] = matrices.local[1][1] = matrices.local[2][2] = (1.0f - v->w) * 0.04f + 0.015f;
        func_002DCE08(matrices.local[3], world, p);
        func_002DCE38(matrices.projected, D_01B009C0, matrices.local);
        step_sprite_animation(state, animation, &spriteDraw, 1);
        if (!D_01B00040) {
            __asm__ volatile("lqc2 $vf1, 0(%0)" : : "r"(p) : "memory");
            __asm__ volatile("lqc2 $vf2, 0(%0)" : : "r"(v) : "memory");
            __asm__ volatile("lqc2 $vf3, 0(%0)" : : "r"(p) : "memory");
            __asm__ volatile("vadd.xyz $vf3, $vf1, $vf2");
            __asm__ volatile("sqc2 $vf3, 0(%0)" : : "r"(p) : "memory");
            if (e->projected) {
                v->x = 0.85f;
                __asm__ volatile("lqc2 $vf1, 0(%0)" : : "r"(v) : "memory");
                __asm__ volatile("lqc2 $vf2, 0(%0)" : : "r"(v) : "memory");
                __asm__ volatile("vmulx.xyz $vf2, $vf2, $vf1x");
                __asm__ volatile("sqc2 $vf2, 0(%0)" : : "r"(v) : "memory");
            } else
                v->y *= 0.85f;
            v->w *= 0.75f;
        }
    }
    D_01B00048 = spriteDraw.packet;
}
}

void MODEL_EMITTER_DRAW(EgoIter *it)
{
    EgoNode *parent = it->cur, *child;

    if (parent->mark == it->mark)
        it->done = 0;
    else {
        for (child = parent->last; child != parent;) {
            it->cur = child;
            child = child->prev;
            it->cur->klass->methods[EGO_NODE_VISIT].visit(it);
        }
        it->cur = parent;
        parent->mark = it->mark;
        it->done = 1;
    }
    if (it->done & 1)
        draw_emitter(it);
}
