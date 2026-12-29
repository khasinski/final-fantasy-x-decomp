#include "common.h"
#include "ffx/types.h"
#include "shared/script/opus/lists_draw.h"

struct OpD07A0Out;
extern void op_oef2_tex0_get(void *resource, s16 id, struct OpD07A0Out *out);
extern void op_unit_m_scale(void *dst, float scale);
extern void sceVu0ViewScreenMatrix(void *m40, float f0, float f1, float f2, float f3, float f4, float f5, float f6, float f7, float f8);
extern void opus_ring_wave_draw(void *obj, ScriptSub *sub, ScriptSub *other, void *buf, s16 *pc, ScriptThread *th, void *local, void *m40);

s16 *opus_cmd_ring_wave_custom_proj(ScriptThread *th, s16 *pc)
{
    u8 buf[0x20];
    ScriptSub *sub = th->sub;
    void *res = th->pool.resources[sub->resourceIndex].effect;
    ScriptSub *other;
    void *local;
    OpusPool *obj;

    if (((s16)th->flags & 0xF000) == 0x1000) {
        obj = &th->pool;
        other = opus_no_get(obj, sub, pc[1]);
        op_oef2_tex0_get(res, pc[2], (struct OpD07A0Out *)buf);
        op_unit_m_scale(th, 0.0625f);
        local = opus_local_get(th, sub);
        sceVu0ViewScreenMatrix(th->workMatrix.values, 512.0f, 0.8f, 0.87285f, sub->params[1].xyz[0] + 2048.0f, sub->params[1].xyz[1] + 2048.0f, 1.0f, 16777215.0f, 1.0f, 65536.0f);
        opus_ring_wave_draw(obj, sub, other, buf, pc + 3, th, local, th->workMatrix.values);
        pc += 8;
    }
    return pc;
}
