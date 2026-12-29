#include "shared/draw/mesh/shard_types.h"
#include "ffx/funcs.h"

void opus_shards_init(P4SrcModel *src, P4Shards *dst, P4Param *prm);

s16 *opus_cmd_shards(P4Thread *th, s16 *pc)
{
    P4Prm *prm = th->prm;
    P4Param *param;
    P4SrcModel *model;
    P4Shards *dst;

    if ((th->h21A & 0xF000) == 0) {
        param = (P4Param *)((u8 *)pc + pc[2]);
        model = op_oef2_a_get(th->res[prm->res_idx], OEF2_TABLE_MODELS, pc[1]);
        pc += 3;
        dst = op_malloc(th->heap, sizeof(P4Shards) + model->count * sizeof(P4Shard));
        prm->param = param;
        dst->mode = param->positionMode;
        prm->shards = dst;
        opus_shards_init(model, dst, param);
        prm->state = 0x82;
        opus_draw_on(&th->draw_list.ids, th->draw_id);
    }
    return pc;
}
