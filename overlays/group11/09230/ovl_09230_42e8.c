/* PAL 0x01B042E8: motion node update. */
#include "p6_node.h"

#include "ovl_resident.h"
typedef float Vector[4];
typedef Vector Matrix[4];
typedef struct Node_09230_42e8 Node_09230_42e8;
typedef struct Update_09230_42e8 Update_09230_42e8;
struct Node_09230_42e8 {
    EgoClass *klass;
    Node_09230_42e8 *prev, *next, *tail, *head, *parent;
    u16 count;
    u8 stamp, flags;
    u32 pad1C;
    Vector pos;
};
struct Update_09230_42e8 {
    Node_09230_42e8 *node;
    u8 dirty, stamp;
    u8 pad06[10];
};
struct Chr;
typedef struct {
    Node_09230_42e8 base;
    u8 pad30[0x30];
    Matrix orientation, transform;
    Vector unit[3];
    int pad110[8];
    Vector scale;
    Node_09230_42e8 *position, *scaling, *rotation;
    u8 rotation_type;
    u8 pad14D[3];
    Matrix local, world;
    Vector origin;
    float from, delta, value;
    struct Chr *actor;
    int element, relative, channel, animating, elapsed, duration;
} EgoOvrMat;

extern void (*g_ego_rot_mtx_funcs[])(Matrix, Vector);
extern void Ch_ModelSetAlpha(struct Chr *chr, s32 i, float v);
extern void *Ch_GetRootGlobalMatrix(struct Chr *chr, void *src);
extern void Ch_ElemSetReplaceMatrix(struct Chr *chr, s32 i, void *v);

static __inline__ void *scale_tenth(void *dst, void *src)
{
    sceVu0ScaleVector(dst, src, 0.1f);
    return dst;
}

static __inline__ void *mul_mtx_ret(void *dst, void *a, void *b)
{
    sceVu0MulMatrix(dst, a, b);
    return dst;
}

static __inline__ void *norm_ret(void *dst, void *src)
{
    sceVu0Normalize(dst, src);
    return src;
}
void EgoOvrMat_visit(Update_09230_42e8 *ctx)
{
    Vector mats[8];
    Vector scale;
    Update_09230_42e8 pos, rotation, scaling;
    Node_09230_42e8 *self = ctx->node;
    if (self->stamp == ctx->stamp) {
        ctx->dirty = 0;
    } else {
        Node_09230_42e8 *child = self->head;
        while (child != self) {
            ctx->node = child;
            child = child->next;
            ctx->node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)ctx);
        }
        ctx->node = self;
        self->stamp = ctx->stamp;
        ctx->dirty = 1;
    }

    if (ctx->dirty & 1) {
        EgoOvrMat *m = (EgoOvrMat *)ctx->node;
        pos.node = m->position;
        pos.stamp = ctx->stamp;
        pos.node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&pos);
        rotation.node = m->rotation;
        rotation.stamp = ctx->stamp;
        rotation.node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&rotation);
        scaling.node = m->scaling;
        scaling.stamp = ctx->stamp;
        scaling.node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&scaling);
        if (m->animating) {
            int elapsed = m->elapsed;
            m->elapsed = elapsed + 1;
            m->value = m->from + m->delta * elapsed / m->duration;
            if (elapsed >= m->duration) {
                m->animating = 0;
                m->value = m->from + m->delta;
            }
            Ch_ModelSetAlpha(m->actor, m->channel, m->value);
        }
        g_ego_rot_mtx_funcs[m->rotation_type](m->orientation, m->rotation->pos);
        sceVu0CopyVector(m->scale, m->scaling->pos);
        if (m->relative) {
            sceVu0CopyVector(m->local[3], m->origin);
            scale_tenth(mats[0], m->local[0]);
            scale_tenth(mats[1], m->local[1]);
            scale_tenth(mats[2], m->local[2]);
            sceVu0CopyVector(mats[3], m->local[3]);
            sceVu0ApplyMatrix(m->local[3], mats, m->position->pos);
        } else {
            m->local[3][0] = m->position->pos[0];
            m->local[3][1] = m->position->pos[1];
            m->local[3][2] = m->position->pos[2];
        }
        mul_mtx_ret(mats[4], m->local, m->orientation);
        sceVu0ScaleVector(scale, m->scaling->pos, m->scaling->pos[3]);
        norm_ret(m->unit[0], mats[4]);
        sceVu0ScaleVector(m->transform[0], m->unit[0], scale[0]);
        sceVu0Normalize(m->unit[1], mats[5]);
        sceVu0ScaleVector(m->transform[1], m->unit[1], scale[1]);
        sceVu0Normalize(m->unit[2], mats[6]);
        sceVu0ScaleVector(m->transform[2], m->unit[2], scale[2]);
        sceVu0CopyVector(m->transform[3], mats[7]);
        sceVu0InversMatrix(mats, Ch_GetRootGlobalMatrix(m->actor, 0));
        sceVu0MulMatrix(m->world, mats, mats[4]);
        m->world[3][0] *= 1000000.0f;
        m->world[3][1] *= 1000000.0f;
        m->world[3][2] *= 1000000.0f;
        Ch_ElemSetReplaceMatrix(m->actor, m->element, m->world);
    }
}
