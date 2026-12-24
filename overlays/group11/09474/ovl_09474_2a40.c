#include "common.h"
#include "vu0.h"
#include "p8_types.h"

typedef struct {
    P8PObj sub0;          /* 0x000 */
    P8PObj sub1;          /* 0x130 */
    u8 pad260[0x5F0];
    P8PObj sub2;          /* 0x850 */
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

void yojimbo_summon_petals_lights_start(void)
{
    State9474 *s = g_scene;
    P8PObj *obj;
    int i;

    obj = &s->sub1;
    particle_mgr_start(g_particle_mgr, obj, 1, 0, 0, 0, 0.01f);
    MMI_COPY_VEC_A3(obj->trans.f, s->vCD0);
    obj->rot.v.y = s->fEC8;
    obj->trans.v.y -= 3000.0f;
    obj = &s->sub0;
    particle_mgr_start(g_particle_mgr, obj, 0, 0, 0, 0, 0.02f);
    MMI_COPY_VEC_A3(obj->trans.f, s->vCD0);
    obj->rot.v.y = s->fEC8;
    obj->trans.v.y -= 3000.0f;
    obj = &s->sub2;
    particle_mgr_start(g_particle_mgr, obj, 7, 80, 0, 0, 0.005f);
    MMI_COPY_VEC_A3(obj->trans.f, s->vCD0);
    obj->trans.v.y += 10.0f;
    obj->rot.v.y = s->fEC8;
    obj->trans.v.y -= 3000.0f;
    for (i = 4; i >= 0; i--) {
        s->arrAB0[i] = 0;
    }
    s->arrAB0[2] = yojimbo_summon_emit_point_light;
    s->arrAB0[1] = yojimbo_summon_emit_point_light;
    s->arrAB0[0] = yojimbo_summon_emit_point_light;
    obj->partCallbacks = (void *)s->arrAB0;
}
