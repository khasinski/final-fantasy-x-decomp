#include "p6_node.h"
#include "vu0.h"
#include "ovl_resident.h"

typedef struct EgoLookAng EgoLookAng;
typedef struct Ovl09194Ctx87D0 Ovl09194Ctx87D0;

struct EgoLookAng {
    EgoClass *klass;     /* 0x00 */
    u8 pad4[4];
    EgoLookAng *next;     /* 0x08 */
    u8 padC[4];
    EgoLookAng *child;    /* 0x10 */
    u8 *f14;                    /* 0x14 */
    u8 pad18[2];
    u8 tick;                    /* 0x1A */
    u8 pad1B[5];
    float vec20[4];             /* 0x20 */
    EgoLookAng *src0;     /* 0x30 */
    EgoLookAng *src1;     /* 0x34 */
    s32 ofs[3];                 /* 0x38..0x40 */
    float rate[3];              /* 0x44..0x4C */
};

struct Ovl09194Ctx87D0 {
    EgoLookAng *node;     /* 0x00 */
    u8 dirty;                   /* 0x04 */
    u8 tick;                    /* 0x05 */
    u8 pad6[10];
};

extern float ego_vec_angle_wy(float *v);
extern float ego_vec_angle_xz(float *v);

void ovl_09194_01b087d0(Ovl09194Ctx87D0 *ctx) {
    EgoLookAng *node = ctx->node;

    if (node->tick == ctx->tick) {
        ctx->dirty = 0;
    } else {
        EgoLookAng *child = node->child;
        while (child != node) {
            ctx->node = child;
            child = child->next;
            ctx->node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)ctx);
        }
        ctx->node = node;
        node->tick = ctx->tick;
        ctx->dirty = 1;
    }

    if (ctx->dirty & 1) {
        float vec[4];
        s32 ang[3];
        Ovl09194Ctx87D0 c0;
        Ovl09194Ctx87D0 c1;
        EgoLookAng *cur = ctx->node;
        s32 *dst = (s32 *)(cur->f14 + 0x20);
        float len;
        s32 i;

        c0.node = cur->src0;
        c0.tick = ctx->tick;
        c0.node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&c0);

        c1.node = cur->src1;
        c1.tick = ctx->tick;
        c1.node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&c1);

        sceVu0SubVector(vec, cur->src0->vec20, cur->src1->vec20);

        VU0_LQC2(31, 0, vec);
        VU0_OP("vmul.xz $vf31, $vf31, $vf31");
        VU0_OP("vaddz.x $vf31, $vf31, $vf31");
        VU0_OP("vsqrt Q, $vf31x");
        VU0_OP("vwaitq");
        VU0_OP("vaddq.x $vf31, $vf0, Q");
        VU0_QMFC2(len, 31);
        {
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            {
                float *p = vec;
                vec[3] = len;
                ang[0] = (s32)(ego_vec_angle_wy(p) * 32768.0f / 3.1415927410125732421875f);
            }
            ang[1] = (s32)((4.7123889923095703125f - ego_vec_angle_xz(vec)) * 32768.0f / 3.1415927410125732421875f);
        }
        ang[2] = 0;

        for (i = 2; i >= 0; i--) {
            ang[i] += cur->ofs[i];
            dst[i] += (s32)((float)((s16)ang[i] - (s16)dst[i]) * cur->rate[i]);
        }
    }
}
