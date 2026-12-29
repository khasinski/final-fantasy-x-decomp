#include "mesh_draw.h"

extern float g_OpViewScreenMatrix[];

s8 MsGetAnimaChainOff(void);
void op_oef2_tex0_get(struct Oef2Hdr *res, short id, void *out);
void op_unit_m_scale(void *m, float scale);

s16 *opus_cmd_ring_wave(ScriptThread *th, s16 *pc)
{
    int texture[8];
    ScriptSub *sub = th->sub;
    struct Oef2Hdr *resource = th->pool.resources[sub->resourceIndex].effect;
    ScriptSub *ring;
    void *local;

    switch ((s16)th->flags & 0xF000) {
    case 0x1000:
        ring = opus_no_get(&th->pool, sub, pc[1]);
        op_oef2_tex0_get(resource, pc[2], texture);
        op_unit_m_scale(th->result.values, 1.0f / 16);
        local = opus_local_get(th, sub);
        opus_ring_wave_draw(&th->pool, sub, ring, texture, pc + 3, th->result.values, local, g_OpViewScreenMatrix);
        pc += 8;
        break;
    case 0x2000:
        if (MsGetAnimaChainOff()) {
            pc += 2;
        } else {
            pc = (s16 *)((u8 *)pc + pc[1]);
        }
        break;
    }
    return pc;
}
