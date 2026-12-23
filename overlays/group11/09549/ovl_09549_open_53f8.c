#include "particle_step.h"
#include "particle_runtime.h"
#include "animated_particle.h"

#include "ovl_resident.h"
extern HeapCfg *D_01B004BC;
extern HeapMgr D_01B004C0;
extern Slot80 D_01B004F0;
extern int D_01B051A4;
extern float D_01B053D0[4];
extern char D_01B07008[];

extern u8 g_pppWorldMatrix;
extern u8 g_pppCameraMatrix;
extern u8 g_pppWorldViewMatrix;
extern u8 g_pppScreenMatrix;
extern u8 g_pppWorldScreenMatrix;

extern int func_01B063F0(char *, ...);
extern AnimatedParticle *anim_particle_pool_alloc(void *, void *);

int func_01B053F8(void)
{
    return 1;
}

void blitzoff_spawn_bubble(void *a0, void *a1, float *a2)
{
    AnimatedParticle *p;

    p = anim_particle_pool_alloc(a0, a1);
    if (p == 0) {
        return;
    }
    p->remaining = 0x14;
    p->life = 0x14;
    p->flags = 2;
    p->pos[0] = a2[0] + (((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 1.70000005f;
    p->pos[1] = a2[1] + (((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 1.70000005f;
    p->pos[2] = a2[2] + (((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 1.70000005f;
    p->anim.rotation = TkDegtoRad(((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 360.0f);
    p->anim.scale = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 0.0625f * 0.100000001f;
}

void blitzoff_spinball_init(void)
{
    func_01B063F0(D_01B07008, D_01B051A4);
    g_PppCurrentHeapMgr = &D_01B004C0;
    _pppStartPart(&D_01B004F0, 0x1000, PARTICLE_PART(D_01B004BC->parts, 0), 1);
    D_01B004F0.pose.position.x = 0.0f;
    D_01B004F0.pose.position.y = 0.0f;
    D_01B004F0.pose.position.z = 0.0f;
    D_01B004F0.pose.position.w = 1.0f;
    D_01B004F0.pose.angles[0] = 0;
    D_01B004F0.pose.angles[1] = 0;
    D_01B004F0.pose.angles[2] = 0;
    D_01B004F0.pose.angles[3] = 1;
    D_01B004F0.pose.scale[0] = 0.0187500007f;
    D_01B004F0.pose.scale[1] = 0.0187500007f;
    D_01B004F0.pose.scale[2] = 0.0187500007f;
    D_01B004F0.pose.scale[3] = 1.0f;
    D_01B053D0[0] = 0.0f;
    D_01B053D0[1] = -503.5f;
    D_01B053D0[2] = 0.0f;
    D_01B053D0[3] = 1.0f;
}

#define SHARED_FN blitzoff_spinball_update
#define SHARED_S1 D_01B004F0
#define SHARED_S2 D_01B053D0
#include "shared/func_01B05660_09549.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
