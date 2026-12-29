#include "shared/script/opus/arcs.h"

extern void opus_arcs_draw_hooked(void *work, ScriptSub *sub, ScriptThread *th, int paused);

s16 *opus_cmd_arcs(ScriptThread *th, s16 *pc)
{
    ScriptSub *sub = th->sub;
    int count;
    OpusArcList *arcs;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        count = pc[1];
        pc += 2;
        arcs = op_malloc(th->pool.heap, count * sizeof(OpusArc) + offsetof(OpusArcList, arcs));
        sub->work.ptr = arcs;
        arcs->count = count;
        arcs->head = 0;
        break;
    case 0x1000:
        th->result.values[0][0] = th->result.values[0][1] = pc[1] * 0.00390625f;
        pc += 2;
        th->result.values[0][2] = sub->params[0].w * 0.00390625f;
        op_unit_m_scale2(th->workMatrix.values, th->result.values);
        op_trans_m(th->workMatrix.values, th->workMatrix.values, sub->pos);
        op_mul_m(th->result.values, opus_local_get(th, sub), th->workMatrix.values);
        op_mul_m(th->result.values, th->screenMatrix, th->result.values);
        opus_arcs_draw_hooked(sub->work.ptr, sub, th, th->updatesPaused);
        break;
    case 0x2000:
        if (th->updatesPaused == 0) {
            opus_arc_emit(opus_no_get(&th->pool, sub, pc[1])->work.ptr, sub);
        }
        pc += 2;
        break;
    }
    return pc;
}
