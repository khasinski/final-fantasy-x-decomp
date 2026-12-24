#include "common.h"
#include "vu0.h"
#include "vu0_overlay.h"

#include "ffx/op_trail.h"

ScriptSub *opus_no_get(OpusPool *, ScriptSub *, s16);
void *opus_local_get(ScriptThread *, ScriptSub *);
void op_unit_m_scale(void *, float);
void op_rt_m(void *, void *, void *, void *);
void op_xyz_scale(float *, float *, float);
void *op_shape_draw(OpShapePacket *, ShapeDrawParams *);

void opus_draw_spline_shapes(ScriptThread *obj_arg, OpusPool *ctx_arg)
{
    register OpusPool *ctx __asm__("$23") = ctx_arg; /* DEBT(REG): keep ctx in $23 over PRE p40 */
    ScriptSub *node;
    s16 *sub;
    OpuSplBuf *curve;
    s32 count;
    float step;
    float t;
    s32 i;
    float (*pts)[4];
    register void *matC0 __asm__("$22"); /* DEBT(REG): keep matC0 in $22 across GCSE barrier */
    register ScriptSub *node2 __asm__("$17"); /* DEBT(REG): keep obj_arg in $18 after GCSE barrier */
    ShapeAnimation *res;
    void *mtx_ret;
    OpShapePacket *res_data;

    node = obj_arg->sub;
    sub = node->a8.drawArgs;
    if (sub[0] != 0) {
        node2 = opus_no_get(ctx, node, sub[0]);
    } else {
        node2 = node;
    }

    count = (s32)node->params[1].xyz[0];
    step = 1.0f / node->params[1].xyz[2];
    curve = node2->work.spline;
    t = 0.0f;
    pts = ctx->slots.workBuffer;
    for (i = 0; i < count; i++, pts++, t += step) {
        op_spline_xyz(*pts, t, curve->path.values, curve->table, curve->count);
    }

    matC0 = obj_arg->drawMatrix;
    node2 = opus_no_get(ctx, node, node->control.local.id);
    op_unit_m_scale(matC0, 1.0f);
    op_rt_m(matC0, matC0, node2->params, node2->pos);
    node2 = opus_no_get(ctx, node, sub[2]);
    if (node2 == ctx->slots.subs) {
        return;
    }

    i = 0;
    {
        /* DEBT(TYPE): pinned $2 holds scaled index (u32) then ctx+index (u8 *). */
        register union { u8 *p; u32 u; } b1e __asm__("$2"); /* DEBT(REG): keep index in $2 when ctx is pinned */
        b1e.u = node->resourceIndex;
        b1e.u <<= 2;
        b1e.p = (u8 *)ctx + b1e.u;
        res = op_oef2_a_get(*(void **)(b1e.p + 0x60), OEF2_TABLE_MODELS, sub[1]);
    }
    {
        void *m40;
        ScriptThread *a0_tmp;
        ScriptSub *a1_tmp;
        u32 color;
        u8 *packet;
        res_data = shapePacketAt(res, res->frames[0].offset);
        obj_arg->result.shape.flags = 128;
        m40 = obj_arg->workMatrix.values;
        a1_tmp = node;
        a0_tmp = obj_arg;
        __asm__ volatile("" : "+r"(a1_tmp), "+r"(a0_tmp)); /* DEBT(ORDER): Keep the packet address and flags live through the transform setup. */
        color = node->data.draw.color.word;
        packet = ctx->packetCursor;
        ((ShapeDrawParams *)obj_arg)->params = (ShapeParams){ 0 };
        __asm__(""); /* DEBT(ORDER): Clear the shape parameters before setting the color and matrix. */
        obj_arg->result.shape.color = color;
        obj_arg->result.shape.matrix = m40;
        __asm__(""); /* DEBT(ORDER): Set the matrix before the packet and second matrix. */
        obj_arg->result.shape.packet = packet;
        obj_arg->result.shape.secondMatrix = m40;
        mtx_ret = opus_local_get(a0_tmp, a1_tmp);
    }
    __asm__("" : "+r"(obj_arg)); /* DEBT(ORDER): prevent GCSE merging mat40 across loop */

    pts = ctx->slots.workBuffer;
    if (count > 0) {
        do {
            VU0_ABM_APPLY_POINT(obj_arg->modelMatrix[3], matC0, pts);

            if (obj_arg->modelMatrix[3][1] > node->pos[1]) {
                node->flags.events |= 0x1000;
                node2->flags.events |= 0x1000;
                goto after_loop; /* goto: search hit: keep matching point and skip post-loop pts-- */
            }

            {
                float sc = node->params[0].w * (1.0f / 4096.0f);
                OVL_SCALE_MATRIX(obj_arg->modelMatrix, sc);
                VU0_ABM_APPLY_POINT(obj_arg->modelMatrix[3], mtx_ret, pts);
                VU0_ABM_MUL_MATRIX(obj_arg->workMatrix.values, obj_arg->screenMatrix, obj_arg->modelMatrix);
            }
            obj_arg->result.shape.packet = op_shape_draw(res_data, &obj_arg->result.shape);
            i++;
            pts++;
        } while (i < count);
    }
    pts--;

after_loop:
    node2->pos[0] = (*pts)[0];
    node2->pos[1] = (*pts)[1];
    node2->pos[2] = (*pts)[2];
    op_xyz_scale(node2->params[1].xyz, node2->pos, 16.0f);
    ctx->packetCursor = obj_arg->result.shape.packet;
}
