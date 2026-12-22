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
    int actor, element, relative, channel, animating, elapsed, duration;
} EgoOvrMat;

extern void (*D_01B022C8[])(Matrix, Vector);
struct Chr;
extern void func_00110C30(struct Chr *chr, s32 i, float v);
struct Chr;
extern void *Ch_GetRootGlobalMatrix(struct Chr *chr, void *src);
extern void func_00108DA0(struct Chr *chr, s32 i, s32 v);

static __inline__ float tenth(void)
{
    float scale = 0.1f;
    __asm__("" : "+f"(scale)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    return scale;
}
void func_01B042E8(Update_09230_42e8 *ctx)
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
            func_00110C30((struct Chr *)m->actor, m->channel, m->value);
        }
        D_01B022C8[m->rotation_type](m->orientation, m->rotation->pos);
        func_002DD0B0(m->scale, m->scaling->pos);
        if (m->relative) {
            func_002DD0B0(m->local[3], m->origin);
            func_002DD068(mats[0], m->local[0], tenth());
            func_002DD068(mats[1], m->local[1], tenth());
            func_002DD068(mats[2], m->local[2], tenth());
            func_002DD0B0(mats[3], m->local[3]);
            func_002DCE08(m->local[3], mats, m->position->pos);
        } else {
            m->local[3][0] = m->position->pos[0];
            m->local[3][1] = m->position->pos[1];
            m->local[3][2] = m->position->pos[2];
        }
        {
            void *q = mats[4];
            func_002DCE38(q, m->local, m->orientation);
            __asm__("" : "=r"(q)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        }
        func_002DD068(scale, m->scaling->pos, m->scaling->pos[3]);
        {
            void *q = mats[4];
            func_002DCEC8(m->unit[0], q);
            __asm__("" : "=r"(q)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        }
        func_002DD068(m->transform[0], m->unit[0], scale[0]);
        func_002DCEC8(m->unit[1], mats[5]);
        func_002DD068(m->transform[1], m->unit[1], scale[1]);
        func_002DCEC8(m->unit[2], mats[6]);
        func_002DD068(m->transform[2], m->unit[2], scale[2]);
        func_002DD0B0(m->transform[3], mats[7]);
        func_002DCF48(mats, Ch_GetRootGlobalMatrix((struct Chr *)m->actor, 0));
        func_002DCE38(m->world, mats, mats[4]);
        m->world[3][0] *= 1000000.0f;
        m->world[3][1] *= 1000000.0f;
        m->world[3][2] *= 1000000.0f;
        func_00108DA0((struct Chr *)m->actor, m->element, (s32)m->world);
    }
}
