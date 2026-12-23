#include "p6_short_visit.h"

#include "ovl_resident.h"
#include "p1_overlay.h"

typedef struct {
    u8 pad[0x58];
    P1Chr *chr;
} EffectOwner_09470_4bb0;
typedef struct EgoChrOvr {
    EgoClass *klass;
    u8 pad04[4];
    struct EgoChrOvr *next;
    u8 pad0C[4];
    struct EgoChrOvr *child;
    u8 pad14[6];
    u8 visit_stamp;
    u8 pad1B[0x65];
    unsigned long q80;
    EffectOwner_09470_4bb0 *owner;
    struct {
        u8 pad00[0xa0];
        float matrix[4][4];
    } *transform;
    void *payload;
    float f94;
    float f98;
    u8 pad9C[0x18];
    u16 flags;
    u8 padB6[4];
    s16 countdown;
} EgoChrOvr;

typedef struct {
    EgoChrOvr *node;
    u8 active;
    u8 stamp;
} Visitor_09470_4bb0;

typedef struct {
    unsigned long a;
    unsigned long b;
} Copy16_09470_4bb0;
typedef union {
    Copy16_09470_4bb0 copy;
    float values[4];
} Vec;

typedef struct {
    u8 pad00[8];
    unsigned long q08;
    float (*light_colors)[4];
    float (*light_directions)[4];
    u8 pad18[0x18];
    Vec *vector30;
    u8 pad34[0x10];
    float (*matrix)[4];
    void *payload;
    Vec *vector4C;
    float f50;
    float f54;
    unsigned long q58;
} DrawCtx_09470_4bb0;

extern unsigned long D_006F2D10;
extern float D_01B00840[][4];
extern Copy16_09470_4bb0 D_01B701D0;

extern void Sg_LightGetDir(s32, float *);
extern void Sg_LightGetColor(s32, float *);
extern float Ch_GetDataScale(P1Chr *);

extern void EgoChrOvr_draw_mdc(DrawCtx_09470_4bb0 *);
extern void EgoChrOvr_cleanup(EgoChrOvr **);
extern void EgoNode_detach(EgoChrOvr **);

typedef struct {
    float mtx[4][4];
    float pad40[4];
    DrawCtx_09470_4bb0 ctx;
    float light_col[4][4];
    float light_dir[3][4];
    Vec v120;
    Vec v130;
    EgoChrOvr *arg1;
    EgoChrOvr *arg2;
} DrawFrame_09470_4bb0;

/* Vector helpers; each returns the vector that was written. */
static __inline__ float *vec_normalize(float *v)
{
    sceVu0Normalize(v, v);
    return v;
}

static __inline__ float *vec_scale(float *v, float factor)
{
    sceVu0ScaleVector(v, v, factor);
    return v;
}

static __inline__ float *vec_transform(float *v, float (*matrix)[4])
{
    sceVu0ApplyMatrix(v, matrix, v);
    return v;
}

static __inline__ float *light_get_color(int index, float *color)
{
    Sg_LightGetColor(index, color);
    return color;
}

static __inline__ float *light_get_dir(int index, float *direction)
{
    Sg_LightGetDir(index, direction);
    direction[3] = 0.0f;
    return direction;
}

void EgoChrOvr_visit(Visitor_09470_4bb0 *visitor)
{
    DrawFrame_09470_4bb0 frame;
    EgoChrOvr *root = visitor->node;
    EgoChrOvr *node;
    float scale;
    float f94;
    float f98;

    if (root->visit_stamp == visitor->stamp) {
        visitor->active = 0;
    } else {
        EgoChrOvr *child = root->child;
        while (child != root) {
            visitor->node = child;
            child = child->next;
            visitor->node->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)visitor);
        }
        visitor->node = root;
        root->visit_stamp = visitor->stamp;
        visitor->active = 1;
    }

    if ((visitor->active & 1) == 0) {
        return;
    }

    node = visitor->node;
    if (node->countdown-- > 0) {
        return;
    }

    if ((node->flags & 1) == 0) {
        return;
    }

    if (node->payload == 0) {
        return;
    }

    frame.v120.copy = D_01B701D0;
    frame.v130.copy = D_01B701D0;

    if (node->flags & 2) {
        Ch_TextureLoadImage(node->owner->chr, -1);
        Ch_TextureLoadClut(node->owner->chr, -1);
    }

    light_get_color(0, frame.light_col[0]);
    light_get_color(1, frame.light_col[1]);
    light_get_color(2, frame.light_col[2]);
    light_get_color(3, frame.light_col[3]);
    light_get_dir(0, frame.light_dir[0]);
    light_get_dir(1, frame.light_dir[1]);
    light_get_dir(2, frame.light_dir[2]);

    /* Light directions in the space of the model. */
    sceVu0InversMatrix(frame.mtx, node->transform->matrix);
    vec_scale(vec_normalize(frame.mtx[0]), -1.0f);
    vec_scale(vec_normalize(frame.mtx[1]), -1.0f);
    vec_scale(vec_normalize(frame.mtx[2]), -1.0f);
    vec_transform(frame.light_dir[0], frame.mtx);
    vec_transform(frame.light_dir[1], frame.mtx);
    vec_transform(frame.light_dir[2], frame.mtx);

    sceVu0MulMatrix(frame.mtx, D_01B00840, node->transform->matrix);

    scale = Ch_GetDataScale(node->owner->chr);
    frame.v130.values[3] = scale;

    f94 = node->f94 * scale * 10.0f;
    frame.ctx.q08 = node->q80;
    frame.ctx.payload = node->payload;
    frame.ctx.q58 = D_006F2D10;
    frame.ctx.vector30 = &frame.v120;
    frame.ctx.f54 = f94;
    frame.ctx.vector4C = &frame.v130;
    frame.ctx.light_colors = frame.light_col;
    frame.ctx.light_directions = frame.light_dir;
    f98 = node->f98 * scale * 10.0f;
    frame.ctx.matrix = frame.mtx;
    frame.ctx.f50 = f94 + f98;
    EgoChrOvr_draw_mdc(&frame.ctx);
    if (node->flags & 0x10) {
        frame.arg1 = node;
        EgoNode_detach(&frame.arg1);
        frame.arg2 = node;
        EgoChrOvr_cleanup(&frame.arg2);
    }
}
