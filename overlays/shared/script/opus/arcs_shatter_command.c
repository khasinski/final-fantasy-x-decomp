#include "arcs.h"
#include "shared/draw/orbit_particles.h"

s16 *opus_cmd_arcs_and_shatter(ScriptThread *th, s16 *pc)
{
    ScriptSub *sub = th->sub;
    struct Chr *chr = owu_chr_hd[sub->characterId];
    OpusPool *pool = &th->pool;
    ScriptSub *other;
    void *work;
    int count;
    OpusArcList *arcs;
    ScriptThread *self;
    OpusOrbitPool *orbits;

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
        opus_arcs_draw(sub->work.ptr, sub, th, th->updatesPaused);
        break;
    case 0x2000:
        if (th->updatesPaused == 0) {
            opus_arc_emit(opus_no_get(pool, sub, pc[1])->work.ptr, sub);
        }
        pc += 2;
        break;
    case 0x4000: {
        void *modelBuffer = pool->slots.workBuffer;

        Ch_TextureSetImageBase(chr, -1, 0x3C00);
        Ch_TextureSetClutBase(chr, -1, 12000);
        pc += 1;
        op_mdc_all_make(modelBuffer, (struct Chr *)chr, 0, (u8 *)pool->slots.workBuffer + 0x80000);
        work = sub->work.ptr = op_malloc(th->pool.heap, opus_subdiv_mesh_size(modelBuffer));
        self = th;
        opus_rt_m_chara(self, sub->characterId, 256.0f, sub->params[0].xyz, sub->pos, self->inBattle);
        opus_subdiv_mesh_build(work, modelBuffer, self);
        break;
    }
    case 0x5000:
        other = opus_no_get(pool, sub, pc[1]);
        pc += 2;
        self = th;
        opus_rt_m_chara(self, sub->characterId, 256.0f, sub->params[0].xyz, sub->pos, self->inBattle);
        Ch_TextureLoadImage(chr, -1);
        Ch_TextureLoadClut(chr, -1);
        opus_subdiv_mesh_draw(sub->work.ptr, sub, other, self, self->localMatrix, self->screenMatrix);
        break;
    case 0x6000:
        count = pc[1];
        pc += 2;
        orbits = op_malloc(th->pool.heap, count * sizeof(OpusOrbitParticle) + sizeof(OpusOrbitPool));
        sub->work.ptr = orbits;
        opus_orbit_particles_init(orbits, count);
        break;
    case 0x7000:
        other = opus_no_get(pool, sub, pc[1]);
        self = th;
        opus_rt_m_chara(self, sub->characterId, 256.0f, other->params[0].xyz, other->pos, self->inBattle);
        work = other->work.ptr;
        op_unit_m(self->workMatrix.values);
        op_mul_m(self->drawMatrix, opus_local_get(self, sub), self->workMatrix.values);
        op_mul_m(self->drawMatrix, self->screenMatrix, self->drawMatrix);
        opus_orbit_particles_draw(sub->work.ptr, work, sub, opus_no_get(pool, sub, pc[2]), self, self->drawMatrix, self->updatesPaused);
        pc += 3;
        break;
    case 0x8000:
        Sg_FadeOutW(1);
        pc += 1;
        break;
    }
    return pc;
}
