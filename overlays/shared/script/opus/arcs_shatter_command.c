#include "lists_draw.h"
#include "shared/draw/orbit_particles.h"

s16 *opus_cmd_arcs_and_shatter(P1Th *th, s16 *pc)
{
    P1Sub *sub = th->sub;
    P1Chr *chr = owu_chr_hd[sub->chr];
    P1Obj300 *obj = &th->obj300;
    P1Sub *other;
    void *work;
    int n;
    P1Ring *ring;
    P1Th *self;
    OpusOrbitPool *list;

    switch (th->op & 0xF000) {
    case 0x0000:
        n = pc[1];
        pc += 2;
        ring = op_malloc(th->heap, n * sizeof(P1RingEnt) + 16);
        sub->work = ring;
        ring->count = n;
        ring->head = 0;
        break;
    case 0x1000:
        th->m00[0][0] = th->m00[0][1] = pc[1] * 0.00390625f;
        pc += 2;
        th->m00[0][2] = sub->f3C * 0.00390625f;
        op_unit_m_scale2(th->m40, th->m00);
        op_trans_m(th->m40, th->m40, sub->rot);
        op_mul_m(th->m00, opus_local_get(th, sub), th->m40);
        op_mul_m(th->m00, th->m2C0, th->m00);
        opus_arcs_draw(sub->work, sub, th, th->h212);
        break;
    case 0x2000:
        if (th->h212 == 0) {
            opus_arc_emit(opus_no_get(obj, sub, pc[1])->work, sub);
        }
        pc += 2;
        break;
    case 0x4000: {
        void *modelBuffer = obj->model;

        Ch_TextureSetImageBase(chr, -1, 0x3C00);
        Ch_TextureSetClutBase(chr, -1, 12000);
        pc += 1;
        op_mdc_all_make(modelBuffer, (struct Chr *)chr, 0, obj->model + 0x80000);
        work = sub->work = op_malloc(th->heap, opus_subdiv_mesh_size(modelBuffer));
        self = th;
        opus_rt_m_chara(self, sub->chr, 256.0f, sub->pos, sub->rot, self->b21E);
        opus_subdiv_mesh_build(work, modelBuffer, self);
        break;
    }
    case 0x5000:
        other = opus_no_get(obj, sub, pc[1]);
        pc += 2;
        self = th;
        opus_rt_m_chara(self, sub->chr, 256.0f, sub->pos, sub->rot, self->b21E);
        Ch_TextureLoadImage(chr, -1);
        Ch_TextureLoadClut(chr, -1);
        opus_subdiv_mesh_draw(sub->work, sub, other, self, self->m280, self->m2C0);
        break;
    case 0x6000:
        n = pc[1];
        pc += 2;
        list = op_malloc(th->heap, n * sizeof(OpusOrbitParticle) + sizeof(OpusOrbitPool));
        sub->work = list;
        opus_orbit_particles_init(list, n);
        break;
    case 0x7000:
        other = opus_no_get(obj, sub, pc[1]);
        self = th;
        opus_rt_m_chara(self, sub->chr, 256.0f, other->pos, other->rot, self->b21E);
        work = other->work;
        op_unit_m(self->m40);
        op_mul_m(self->mC0, opus_local_get(self, sub), self->m40);
        op_mul_m(self->mC0, self->m2C0, self->mC0);
        opus_orbit_particles_draw(sub->work, work, sub, opus_no_get(obj, sub, pc[2]), self, self->mC0, self->h212);
        pc += 3;
        break;
    case 0x8000:
        Sg_FadeOutW(1);
        pc += 1;
        break;
    }
    return pc;
}
