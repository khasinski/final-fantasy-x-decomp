/* EE Battle-Effect Overlay: group 0x11, file 09065 (shared by ~131 p4 overlays)
 * .text: 0x01B02388..0x01B025E0 (1 function, 600B).
 */
#include "shared/draw/mesh/shard_types.h"
#include "shared/particle/particle_bindings.h"

extern PartPointers g_part_pointers;

/* Slots filled by func_01B01118 for this effect. */
enum {
    SHARD_POSITION = 0,
    SHARD_PACKED_COMPONENTS = 3,
    SHARD_SCALE = 6
};

u16 *opus_cmd_bound_part(ScriptThread *th, u16 *pc)
{
    OpusPool *pool;
    ScriptSub *slot;
    Slot80 *owner;
    u16 operand1;
    u16 operand2;
    u16 operand3;
    float *value1;
    float *value2;
    float *value3;
    ScriptSub *sub;

    pool = &th->pool;
    operand1 = pc[1];
    slot = th->sub;
    operand2 = pc[2];
    operand3 = pc[3];
    value1 = (float *)((u8 *)slot + operand1);
    value2 = (float *)((u8 *)slot + operand2);
    value3 = (float *)((u8 *)slot + operand3);
    owner = g_part_pointers.owner;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        sub = opus_no_get(pool, slot, (s16)operand1);
        if (sub->drawSelector == 3) {
            pool->callbacks->callback64.bindParticles(pool, sub->work.particle, operand2, operand3);
        }
        pc += 4;
        break;
    case 0x1000:
    {
        float *pos;
        op_unit_m_scale2(th->workMatrix.values, owner->pose.scale);
        pc += 1;
        op_rt_m_zxy(th->workMatrix.values, th->workMatrix.values, owner->pose.angles, &owner->pose.position);
        pos = g_part_pointers.data[SHARD_POSITION];
        th->result.values[0][0] = pos[0];
        th->result.values[0][1] = pos[1];
        th->result.values[0][2] = pos[2];
        op_apply_m_w1(slot->pos, th->workMatrix.values, th->result.values[0]);
        op_xyz_scale(slot->params[1].xyz, slot->pos, 16.0f);
        break;
    }
    case 0x2000:
    {
        const s32 *components;
        s32 component;
        op_unit_m(th->workMatrix.values);
        op_rt_m_zxy(th->workMatrix.values, th->workMatrix.values, owner->pose.angles, &owner->pose.position);
        components = g_part_pointers.data[SHARD_PACKED_COMPONENTS];
        if (operand1 != 0) {
            component = components[0];
            component >>= 4;
            component &= 0xFFF;
            *value1 = (float)component;
        }
        if (operand2 != 0) {
            component = components[1];
            component >>= 4;
            component &= 0xFFF;
            *value2 = (float)component;
        }
        if (operand3 != 0) {
            component = components[2];
            component >>= 4;
            component &= 0xFFF;
            *value3 = (float)component;
        }
        pc += 4;
        break;
    }
    case 0x3000:
    {
        const float *scale = g_part_pointers.data[SHARD_SCALE];
        pc += 2;
        *value1 = owner->pose.scale[0] * (*scale) * 2097152.0f;
        break;
    }
    }
    return pc;
}
