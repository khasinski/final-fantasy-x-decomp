#include "opus_mesh_draw.h"

extern float g_OpViewScreenMatrix[];

s8 MsGetAnimaChainOff(void);
void op_oef2_tex0_get(int res, short id, void *out);
void op_unit_m_scale(void *m, float scale);

s16 *opus_cmd_ring_wave(P3Thread *th, s16 *pc)
{
    int buf[8];
    ScriptSub *sub = th->sub;
    int res = th->res[sub->resourceIndex];
    ScriptSub *o;
    void *loc;

    switch ((s16)th->flags & 0xF000) {
    case 0x1000:
        o = opus_no_get(&th->obj300, sub, pc[1]);
        op_oef2_tex0_get(res, pc[2], buf);
        op_unit_m_scale(th->m00, 1.0f / 16);
        loc = opus_local_get(th, sub);
        opus_ring_wave_draw(&th->obj300, sub, o, buf, pc + 3, th->m00, loc, g_OpViewScreenMatrix);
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
