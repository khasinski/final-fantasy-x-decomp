#include "model_particle_scene.h"
#include "vu0.h"

#define COPY_VEC(dst, src) { MMI_COPY_VEC_A3(dst, src); }

typedef struct {
    s32 s00;
    s32 count;
} Cfg11F0;

extern Cfg11F0 D_01B011F0;
extern void D_01B03A78(ParticleModel *);
extern void D_01B03E70(ParticleModel *);
extern u8 D_01B0D6B8[];
extern ParticleModel D_01B0E540[];
extern ParticleScene9351 *D_01B0E828;

extern void func_01B0C4E0(ColorTrack *, s32);
extern void func_01B0C650(BlurTrack *, s32);
extern void func_01B0C758(ParticleShake *, s32);
extern void func_01B08F88(void *, void *);
extern int func_01B08B18(void *, void *, s32, s32, s32, s32, float);

void func_01B03EA8(ParticleImpactModel *a0)
{
    ParticleScene9351 *s3 = D_01B0E828;
    ColorTrack *v0 = &s3->colors[1];
    ParticleShake *s0;
    BlurTrack *blur;
    ParticleModel *s5;
    s32 i;
    ParticleTarget *e;

    v0->start[0] = 0xFF;
    v0->start[1] = 0xFF;
    v0->start[2] = 0xFF;
    v0->start[3] = 0x80;
    v0->end[0] = 0xFF;
    v0->end[1] = 0x20;
    v0->end[2] = 0x20;
    v0->end[3] = 0;
    v0->delay = 0;
    v0->blend = 0x48;
    v0->fix = 0;
    func_01B0C4E0(v0, 0x14);

    blur = &s3->impactBlur;
    blur->start = 100;
    blur->delay = 3;
    blur->onFinish = 0;
    blur->end = 0;
    func_01B0C650(blur, 100);

    s0 = &s3->shakes[1];
    func_01B0C758(s0, 0x30);
    s0->curve[0][0] = 4.0f;
    s0->curve[0][1] = 2.0f;
    s0->curve[0][2] = 0;
    s0->curve[1][0] = 4.0f;
    s0->curve[1][1] = 2.0f;
    s0->curve[1][2] = 0;
    s0->flags |= 3;

    {
        void *s2 = D_01B0D6B8;
        /* DEBT(REG): Keep the model table anchor in s1 across the release and setup calls. */
        register ParticleModel *s1 __asm__("$17") = D_01B0E540;
        func_01B08F88(s2, s1);

        s5 = s1 - 7;
        func_01B08B18(s2, s5, 5, 0, 0, 0, 0.120000005f);
        COPY_VEC(s5->position, a0->target);
        s5->heading = s3->heading;
        s5->update = D_01B03A78;

        s5 = s1 - 9;
        func_01B08B18(s2, s5, 3, 0, 0, 0, 0.10800001f);
        COPY_VEC(s5->position, a0->target);
        s5->heading = s3->heading;
        s5->update = D_01B03E70;
    }

    e = s3->targets;
    for (i = 0; i < D_01B011F0.count; i++, e++) {
        e->slowRotation = 1;
    }
}
