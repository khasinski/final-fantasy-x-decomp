#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad000[0xC4];
    float fC4;
    u8 pad0C8[0x8];
    float vD0[4];
    u8 pad0E0[0x2C];
    void *p10C;
    u8 pad110[0x20];
} Sub9474;

typedef struct {
    Sub9474 sub0;          /* 0x000 */
    Sub9474 sub1;          /* 0x130 */
    u8 pad260[0x5F0];
    Sub9474 sub2;          /* 0x850 */
    u8 pad980[0x130];
    void *arrAB0[5];       /* 0xAB0 */
    u8 padAC4[0x20C];
    float vCD0[4];         /* 0xCD0 */
    u8 padCE0[0x1E8];
    float fEC8;            /* 0xEC8 */
} State9474;

extern u8 g_particle_mgr[];
extern State9474 *g_scene;
extern void yojimbo_summon_emit_point_light(void);
extern s32 particle_mgr_start(void *, void *, int, int, int, int, float);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

static inline void copy_vec_v1(void *dst, void *src)
{
    void *d = dst;
    MMI_COPY_VEC_A3(d, src);
}

void yojimbo_summon_petals_lights_start(void)
{
    State9474 *s = g_scene;
    u8 *pA2F8 = g_particle_mgr;
    Sub9474 *sub;
    float *vCD0 = s->vCD0;
    int i;

    sub = &s->sub1;
    particle_mgr_start(pA2F8, sub, 1, 0, 0, 0, 0.01f);
    copy_vec(sub->vD0, vCD0);
    {
        float f0 = sub->vD0[1];
        float f1 = s->fEC8;
        f0 -= 3000.0f;
        sub->fC4 = f1;
        sub->vD0[1] = f0;
    }

    sub = &s->sub0;
    __asm__("" : "+r"(sub)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    particle_mgr_start(pA2F8, sub, 0, 0, 0, 0, 0.02f);
    copy_vec(sub->vD0, vCD0);
    {
        float f0 = sub->vD0[1];
        float f1 = ((State9474 *)sub)->fEC8;
        f0 -= 3000.0f;
        sub->fC4 = f1;
        sub->vD0[1] = f0;
    }

    sub = &((State9474 *)sub)->sub2;
    particle_mgr_start(pA2F8, sub, 7, 80, 0, 0, 0.005f);
    copy_vec(sub->vD0, vCD0);
    {
        float f0 = sub->vD0[1];
        float f1 = 10.0f;
        f0 += f1;
        sub->vD0[1] = f0;
        f0 -= 3000.0f;
        f1 = s->fEC8;
        sub->vD0[1] = f0;
        sub->fC4 = f1;
    }

    for (i = 4; i >= 0; i--) {
        s->arrAB0[i] = 0;
    }

    sub->p10C = s->arrAB0;
    s->arrAB0[2] = yojimbo_summon_emit_point_light;
    s->arrAB0[1] = yojimbo_summon_emit_point_light;
    s->arrAB0[0] = yojimbo_summon_emit_point_light;
}
