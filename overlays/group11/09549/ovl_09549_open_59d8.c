#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "animated_particle.h"

#include "ovl_resident.h"
#include "externs.h"
extern T6_PrOps D_01B00040;
extern u8 D_01B00450;
extern u8 D_01B00468;
extern void *D_01B004A4;
extern HeapCfg *D_01B004BC;
extern HeapMgr D_01B004C0;
extern void *D_01B005F0;
extern ShapeDrawWork D_01B00600;
extern u8 D_01B00630;
extern u8 D_01B05130;
extern struct Chr *D_01B051A0;
extern char D_01B07068[];
extern char D_01B07078[];
extern char D_01B07088[];
extern u8 D_01B07210;
extern u8 D_01B48760;

extern void blitzoff_spawn_bubble(void *, void *, void *);
extern int func_01B063F0(char *, ...);
extern void func_01B06420(char *, ...);
extern void anim_particle_pool_init(void *, void *, int);
extern void anim_particle_pool_update(void *);
extern void *anim_particle_pool_draw(void *, void *, void *, float);
extern void anim_particle_pool_set_forces(void *, int, float, float);
extern void timed_effect_ring_init(void *, void *, int);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
extern struct Chr *AtelGetCharHandleFromBindPC2(int id);

void blitzoff_bubble_init(void)
{
    func_01B063F0(D_01B07068);
    D_01B005F0 = op_oef2_a_get(D_01B004B8, 4, 0);
    func_002EF0D0(&D_01B00600, 0, 0x30);
    D_01B00600.draw.flags = 0x80;
    D_01B00600.draw.color.word = 0x80808080;
    anim_particle_pool_init(&D_01B05130, &D_01B00630, 100);
    anim_particle_pool_set_forces(&D_01B05130, 0, 0.100000001f, 0.0f);
}

void blitzoff_bubble_update(void)
{
    float pos[4];

    Ch_ElemGetPos(D_01B051A0, 0, 0, (struct Vec4 *)pos);
    blitzoff_spawn_bubble(&D_01B05130, D_01B005F0, pos);
    blitzoff_spawn_bubble(&D_01B05130, D_01B005F0, pos);
    blitzoff_spawn_bubble(&D_01B05130, D_01B005F0, pos);
    blitzoff_spawn_bubble(&D_01B05130, D_01B005F0, pos);
    blitzoff_spawn_bubble(&D_01B05130, D_01B005F0, pos);
    blitzoff_spawn_bubble(&D_01B05130, D_01B005F0, pos);
    anim_particle_pool_update(&D_01B05130);
    D_01B004B0 = anim_particle_pool_draw(&D_01B05130, &D_01B00600, D_01B004B0, 0.0f);
}

int blitzoff_effect_init(void *a0)
{
    func_01B063F0(D_01B07078);
    D_01B004A4 = &D_01B48760;
    D_01B004A8 = (u8 *)D_01B004A4 + 0x80000;
    D_01B004AC = (u8 *)D_01B004A8 + 0x80000;
    D_01B004B8 = &D_01B07210;
    D_01B004B4 = a0;
    op_oef2_set2(D_01B004B8);
    op_oef2_tex_clut_cue_multi(D_01B004B8, 0, 1000, 0x2000);
    D_01B004BC = P8ParticleConfig(D_01B004B8, 0);
    _pppInitData(D_01B004BC, &D_01B00040);
    pppInitEnv(&D_01B004C0, D_01B004BC, D_01B004A4, 0x80000);
    BindParticleResources(&D_01B004C0, D_01B004BC);
    timed_effect_ring_init(&D_01B051A8, &D_01B00450, 1);
    timed_effect_ring_init(&D_01B052B8, &D_01B00468, 2);
    D_01B051A0 = AtelGetCharHandleFromBindPC2(0x14);
    if (D_01B051A0 == 0) {
        func_01B06420(D_01B07088);
    }
    D_01B005F0 = op_oef2_a_get(D_01B004B8, 4, 0);
    func_002EF0D0(&D_01B00600, 0, 0x30);
    D_01B00600.draw.flags = 0x80;
    D_01B00600.draw.color.word = 0x80808080;
    anim_particle_pool_init(&D_01B05130, &D_01B00630, 100);
    anim_particle_pool_set_forces(&D_01B05130, 0, 0.100000001f, 0.0f);
    return 1;
}
