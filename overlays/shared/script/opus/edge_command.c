/* EE Battle-Effect Overlay: group 0x11, file 09065 (shared by ~131 p4 overlays)
 * .text: 0x01B025E0..0x01B026A4 (1 function, 196B).
 */
#include "shared/draw/mesh/shard_types.h"
#include "vu0.h"

extern void opus_screen_edge_init(void *shards, ScriptThread *th);
extern void opus_screen_edge_draw(ScriptThread *th, ScriptSub *sub, void *shards, float *position, void *packet);

u16 *opus_cmd_screen_edge(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub;

    sub = th->sub;
    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        sub->work.ptr = op_malloc(th->pool.heap, 0x27E20);
        MMI_SQ_ZERO(0, th);
        th->result.values[0][0] = 0.0f;
        th->result.values[0][1] = 0.0f;
        pc += 1;
        opus_screen_edge_init(sub->work.ptr, th);
        break;
    case 0x1000:
        MMI_SQ_ZERO(0, th);
        th->result.values[0][0] = 2048.0f;
        th->result.values[0][1] = 2048.0f;
        opus_screen_edge_draw(th, sub, sub->work.ptr, sub->pos, th->pool.slots.workBuffer);
        pc += 1;
        break;
    }
    return pc;
}
