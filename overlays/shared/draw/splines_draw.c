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

void opus_draw_spline_shapes(ScriptThread *th, OpusPool *pool)
{
    ScriptSub *node;
    register void *matC0 __asm__("$22"); /* DEBT(REG): changes places with args ($21) without it */
    s16 *args;
    OpuSplBuf *curve;
    s32 count;
    float step;
    float t;
    s32 i;
    float (*pts)[4];
    register ScriptSub *node2 __asm__("$17"); /* DEBT(REG): changes places with th ($18) without it */
    ShapeAnimation *res;
    void *mtx_ret;
    OpShapePacket *res_data;
    u32 color;
    u8 *packet;

    node = th->sub;
    args = node->scratch.drawArgs;
    if (args[0] != 0) {
        node2 = opus_no_get(pool, node, args[0]);
    } else {
        node2 = node;
    }

    count = (s32)node->params[1].xyz[0];
    step = 1.0f / node->params[1].xyz[2];
    curve = node2->work.spline;
    t = 0.0f;
    pts = pool->slots.workBuffer;
    for (i = 0; i < count; i++, pts++, t += step) {
        op_spline_xyz(*pts, t, curve->path.values, curve->table, curve->count);
    }

    matC0 = th->drawMatrix;
    node2 = opus_no_get(pool, node, node->control.local.id);
    op_unit_m_scale(matC0, 1.0f);
    op_rt_m(matC0, matC0, node2->params, node2->pos);
    node2 = opus_no_get(pool, node, args[2]);
    if (node2 == pool->slots.subs) {
        return;
    }

    res = op_oef2_a_get(pool->resources[node->resourceIndex].effect, OEF2_TABLE_MODELS, args[1]);
    res_data = shapePacketAt(res, res->frames[0].offset);
    th->result.shape.flags = 128;
    color = node->data.draw.color.word;
    packet = pool->packetCursor;
    th->result.shape.color = color;
    th->result.shape.secondMatrix = th->workMatrix.values;
    th->result.shape.matrix = th->workMatrix.values;
    __builtin_memset(&th->result.shape.params, 0, sizeof(ShapeParams));
    th->result.shape.packet = packet;
    mtx_ret = opus_local_get(th, node);
    /* DEBT(ORDER): the loop computes the address of workMatrix again; without this gcse keeps the one from above in a register */
    __asm__("" : "+r"(th) : "r"(pool));

    pts = pool->slots.workBuffer;
    for (i = 0; i < count; i++, pts++) {
        VU0_ABM_APPLY_POINT(th->modelMatrix[3], matC0, pts);
        if (th->modelMatrix[3][1] > node->pos[1]) {
            node->flags.events |= 0x1000;
            node2->flags.events |= 0x1000;
            goto hit; /* goto: search hit: keep matching point and skip post-loop pts-- */
        }
        {
            float sc = node->params[0].w * (1.0f / 4096.0f);
            OVL_SCALE_MATRIX(th->modelMatrix, sc);
            VU0_ABM_APPLY_POINT(th->modelMatrix[3], mtx_ret, pts);
            VU0_ABM_MUL_MATRIX(th->workMatrix.values, th->screenMatrix, th->modelMatrix);
        }
        th->result.shape.packet = op_shape_draw(res_data, &th->result.shape);
    }
    pts--;
hit:
    node2->pos[0] = (*pts)[0];
    node2->pos[1] = (*pts)[1];
    node2->pos[2] = (*pts)[2];
    op_xyz_scale(node2->params[1].xyz, node2->pos, 16.0f);
    pool->packetCursor = th->result.shape.packet;
}
