#include "shared/draw/mesh/shard_types.h"
#include "ffx/funcs.h"

void opus_shards_init(P4SrcModel *src, P4Shards *dst, P4Param *sub);

s16 *opus_cmd_shards(ScriptThread *th, s16 *pc)
{
    ScriptSub *sub = th->sub;
    P4Param *param;
    P4SrcModel *model;
    P4Shards *dst;

    if (((s16)th->flags & 0xF000) == 0) {
        param = (P4Param *)((u8 *)pc + pc[2]);
        model = op_oef2_a_get(th->pool.resources[sub->resourceIndex].effect, OEF2_TABLE_MODELS, pc[1]);
        pc += 3;
        dst = op_malloc(th->pool.heap, sizeof(P4Shards) + model->count * sizeof(P4Shard));
        *(P4Param **)&sub->scratch = param; /* DEBT(CAST): the store of a union member stays in order */
        dst->mode = param->positionMode;
        sub->work.ptr = dst;
        opus_shards_init(model, dst, param);
        sub->drawSelector = 0x82;
        opus_draw_on(&th->pool.slots, th->slotIndex);
    }
    return pc;
}
