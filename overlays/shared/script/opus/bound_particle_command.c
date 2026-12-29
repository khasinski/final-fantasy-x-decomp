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

u16 *opus_cmd_bound_part(P4Thread *th, u16 *pc)
{
    P4List *list;
    P4Prm *prm;
    Slot80 *owner;
    u16 o1;
    u16 o2;
    u16 o3;
    float *p1;
    float *p2;
    float *p3;
    P4Prm *sub;

    list = &th->draw_list;
    o1 = pc[1];
    prm = th->prm;
    o2 = pc[2];
    o3 = pc[3];
    p1 = (float *)((u8 *)prm + o1);
    p2 = (float *)((u8 *)prm + o2);
    p3 = (float *)((u8 *)prm + o3);
    owner = g_part_pointers.owner;

    switch (th->h21A & 0xF000) {
    case 0x0000:
        sub = opus_no_get(list, prm, (s16)o1);
        if (sub->state == 3) {
            list->vt->draw(list, sub->shards, o2, o3);
        }
        pc += 4;
        break;
    case 0x1000:
    {
        float *pos;
        op_unit_m_scale2(th->mtx, owner->pose.scale);
        pc += 1;
        op_rt_m_zxy(th->mtx, th->mtx, owner->pose.angles, &owner->pose.position);
        pos = g_part_pointers.data[SHARD_POSITION];
        th->pos[0] = pos[0];
        th->pos[1] = pos[1];
        th->pos[2] = pos[2];
        op_apply_m_w1(prm->position, th->mtx, th->pos);
        op_xyz_scale(prm->scaledPosition, prm->position, 16.0f);
        break;
    }
    case 0x2000:
    {
        const s32 *tex;
        s32 component;
        op_unit_m(th->mtx);
        op_rt_m_zxy(th->mtx, th->mtx, owner->pose.angles, &owner->pose.position);
        tex = g_part_pointers.data[SHARD_PACKED_COMPONENTS];
        if (o1 != 0) {
            component = tex[0];
            component >>= 4;
            component &= 0xFFF;
            *p1 = (float)component;
        }
        if (o2 != 0) {
            component = tex[1];
            component >>= 4;
            component &= 0xFFF;
            *p2 = (float)component;
        }
        if (o3 != 0) {
            component = tex[2];
            component >>= 4;
            component &= 0xFFF;
            *p3 = (float)component;
        }
        pc += 4;
        break;
    }
    case 0x3000:
    {
        const float *scale = g_part_pointers.data[SHARD_SCALE];
        pc += 2;
        *p1 = owner->pose.scale[0] * (*scale) * 2097152.0f;
        break;
    }
    }
    return pc;
}
