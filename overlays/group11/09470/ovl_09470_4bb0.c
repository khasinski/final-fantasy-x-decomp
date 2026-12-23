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

/* Keep repeated stack addresses local to each vector-library call. */
static __inline__ DrawFrame_09470_4bb0 *draw_frame(DrawFrame_09470_4bb0 *frame)
{
    register DrawFrame_09470_4bb0 *base __asm__("$29") = frame; /* DEBT(REG): pin to match ee-gcc register allocation */
    __asm__("" : "+r"(base)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    return base;
}
/* Keep the in-place vector calls in their original argument registers. */
#define NORMALIZE_ROW(stack, index)                                                                \
    {                                                                                              \
        float *row = draw_frame(stack)->mtx[index];                         \
        sceVu0Normalize(row, row);                                                                   \
    }

#define NEGATE_ROW(stack, index)                                                                   \
    {                                                                                              \
        float *row = draw_frame(stack)->mtx[index];                         \
        __asm__("" :  :  : "$f12");                                                        /* DEBT(ORDER): barrier to match ee-gcc scheduling */ \
        {                                                                                          \
            register float factor __asm__("$f12") = -1.0f;                                         /* DEBT(REG): pin to match ee-gcc register allocation */ \
                                                      \
            sceVu0ScaleVector(row, row, factor);                                                       \
        }                                                                                          \
    }

#define TRANSFORM_LIGHT(stack, index)                                                              \
    {                                                                                              \
        float *row = draw_frame(stack)->light_dir[index];                   \
        DrawFrame_09470_4bb0 *fm = (stack);                                           \
        __asm__("" :  :  : "$5");                                                  /* DEBT(ORDER): barrier to match ee-gcc scheduling */ \
        sceVu0ApplyMatrix(row, fm->mtx, row);                                                          \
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

    {
        int index = 0;
        register DrawFrame_09470_4bb0 *fm __asm__("$29") = &frame; /* DEBT(REG): pin to match ee-gcc register allocation */
        Sg_LightGetColor(index, fm->light_col[0]);
    }
    Sg_LightGetColor(1, draw_frame(&frame)->light_col[1]);
    Sg_LightGetColor(2, draw_frame(&frame)->light_col[2]);
    Sg_LightGetColor(3, draw_frame(&frame)->light_col[3]);

    Sg_LightGetDir(0, draw_frame(&frame)->light_dir[0]);
    {
        float *d1 = draw_frame(&frame)->light_dir[1];
        frame.light_dir[0][3] = 0.0f;
        Sg_LightGetDir(1, d1);
    }
    {
        float *d2 = draw_frame(&frame)->light_dir[2];
        frame.light_dir[1][3] = 0.0f;
        Sg_LightGetDir(2, d2);
    }
    draw_frame(&frame)->light_dir[2][3] = 0.0f;

    sceVu0InversMatrix(frame.mtx, node->transform->matrix);

    NORMALIZE_ROW(&frame, 0);
    {
        float factor = -1.0f;
        __asm__("" : "+f"(factor)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        {
            float *row = draw_frame(&frame)->mtx[0];
            sceVu0ScaleVector(row, row, factor);
        }
    }
    NORMALIZE_ROW(&frame, 1);
    NEGATE_ROW(&frame, 1);
    NORMALIZE_ROW(&frame, 2);
    NEGATE_ROW(&frame, 2);

    TRANSFORM_LIGHT(&frame, 0);
    TRANSFORM_LIGHT(&frame, 1);
    TRANSFORM_LIGHT(&frame, 2);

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
