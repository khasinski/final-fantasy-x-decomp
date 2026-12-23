#include "p6_node.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct EgoLzrMv EgoLzrMv;
typedef struct {
    EgoLzrMv *node;
    u8 flags, mark;
    u8 pad06[10];
} Visit_09431;

struct EgoLzrMv {
    EgoClass *klass;
    EgoLzrMv *next, *prev, *first, *last, *parent;
    u16 childCount;
    u8 mark, flags;
    u8 pad1C[0x14];
    float position[4];
    float velocity[4];
    int rotation[4], spin[4];
    u8 *source;
    float alpha;
    u32 w78;
    u16 h7C, active, enabled, h82;
};

typedef struct {
    EgoLzrMv *node;
    u16 count;
    u8 pad06[6];
    float (*samples)[4];
} SampleRequest_09431;
extern void (*D_01B19C80)(void *, void *);
extern void func_01B28D48(Visit_09431 *);
extern void EgoRing_reserve_full_wrap(SampleRequest_09431 *);

static __inline__ void update_ring_samples(Visit_09431 *ctx)
{
    float matrix[16], matrix1[16], matrix2[16];
    float point[4], step[4], scratch0[4], scratch1[4];
    int delta[4];
    Visit_09431 visit;
    SampleRequest_09431 request;
    int scratch2[4];
    EgoLzrMv *n = ctx->node;
    if (n->mark == ctx->mark) {
        ctx->flags = 0;
    } else {
        EgoLzrMv *c = n->last;
        while (c != n) {
            ctx->node = c;
            c = c->prev;
            ctx->node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)ctx);
        }
        ctx->node = n;
        n->mark = ctx->mark;
        ctx->flags = 1;
    }

    if (ctx->flags & 1) {
        int i;
        EgoLzrMv *ring = ctx->node;
        visit.node = (EgoLzrMv *)ring->source;
        visit.mark = ctx->mark;
        func_01B28D48(&visit);
        if (ring->alpha < 0.0f) {
            ring->alpha = 0.0f;
        }
        if (ring->active && !D_01B00040 && ring->enabled) {
            request.node = ring;
            request.count = 4;
            EgoRing_reserve_full_wrap(&request);
            sceVu0ScaleVector(step, ring->velocity, 1.0f / request.count);
            delta[0] = ring->spin[0] / request.count;
            delta[1] = ring->spin[1] / request.count;
            delta[2] = ring->spin[2] / request.count;
            for (i = 0; i < request.count; i++) {
                point[1] = 15.0f;
                point[0] = 5.0f;
                point[3] = 1.0f;
                point[2] = 0.0f;
                D_01B19C80(matrix, ring->rotation);
                sceVu0CopyVector(matrix + 12, ring->position);
                sceVu0MulMatrix(matrix, ring->source + 0xA0, matrix);
                sceVu0ApplyMatrix(point, matrix, point);
                point[1] = D_01B00738;
                point[3] = ring->alpha;
                sceVu0CopyVector(request.samples[i], point);
                ring->position[0] += step[0];
                ring->position[1] += step[1];
                ring->position[2] += step[2];
                ring->rotation[0] += delta[0];
                ring->rotation[1] += delta[1];
                ring->rotation[2] += delta[2];
            }
        }
    }
}
void ovl_09431_1f340(Visit_09431 *ctx) { update_ring_samples(ctx); }
