#include "particle_runtime.h"
#include "animated_particle.h"

#include "ovl_resident.h"
#include "externs.h"
extern float D_01B00518;
extern float D_01B0051C;
extern float D_01B00520;
extern float D_01B00524;
extern float D_01B00528;
extern float D_01B0052C;
extern float D_01B00530;
extern HeapCfg *D_01B0055C;
extern HeapMgr D_01B00560;
extern void *D_01B00790;
extern void *D_01B00794;
extern ShapeDrawWork D_01B007A0;
extern u8 D_01B007E0;
struct Chr;
extern struct Chr *D_01B00854;
extern int D_01B00870;
extern int D_01B00878;
extern char D_01B02A50[];
extern char D_01B02A60[];
extern char D_01B02A78[];
extern char D_01B02A98[];
extern char D_01B02AB0[];

extern int func_01B01E48(char *, ...);
extern void func_01B01E78(char *, ...);
extern void anim_particle_pool_init(void *, void *, int);
extern void anim_particle_pool_update(void *);
extern AnimatedParticle *anim_particle_pool_alloc(void *, void *);
extern void *anim_particle_pool_draw(void *, void *, void *, float);
extern void anim_particle_pool_set_forces(void *, int, float, float);
extern int anim_particle_pool_count_active(void *);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

void shield_break_spawn_blue_mote(void *a0, void *a1, float *a2)
{
    AnimatedParticle *p;

    p = anim_particle_pool_alloc(a0, a1);
    if (p == 0) {
        func_01B01E48(D_01B02A50);
        return;
    }
    p->flags = 2;
    p->life = p->remaining = (int)D_01B00524;
    p->pos[0] = a2[0] + D_01B00518 * ((((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->pos[1] = a2[1] + D_01B00518 * ((((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->pos[2] = a2[2] + D_01B00518 * ((((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->velocity[0] = D_01B0052C * ((((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->velocity[1] = D_01B0052C * ((((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->velocity[2] = D_01B0052C * ((((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->anim.rotation = TkDegtoRad(((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 360.0f);
    p->anim.scale = D_01B0051C * 0.899999976f + (D_01B0051C * 0.100000001f) * ((float)(func_002EFD78() & 0x7FFF) / 32767.0f);
    func_002EFD78();
    p->anim.r = 0x4B;
    p->anim.g = 0x81;
    p->anim.b = 0xCF;
}

void shield_break_spawn_white_mote(void *a0, void *a1, float *a2)
{
    AnimatedParticle *p;

    p = anim_particle_pool_alloc(a0, a1);
    if (p == 0) {
        func_01B01E48(D_01B02A50);
        return;
    }
    p->flags = 2;
    p->life = p->remaining = (int)D_01B00528;
    p->pos[0] = a2[0] + D_01B00518 * ((((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->pos[1] = a2[1] + D_01B00518 * ((((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->pos[2] = a2[2] + D_01B00518 * ((((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->velocity[0] = D_01B00530 * ((((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->velocity[1] = D_01B00530 * ((((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->velocity[2] = D_01B00530 * ((((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f);
    p->anim.rotation = TkDegtoRad(((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 360.0f);
    p->anim.scale = D_01B00520 * 0.899999976f + (D_01B00520 * 0.100000001f) * ((float)(func_002EFD78() & 0x7FFF) / 32767.0f);
}

int shield_break_particle_init(void)
{
    func_01B01E48(D_01B02A60);
    D_01B00794 = op_oef2_a_get(D_01B00558, 4, 1);
    D_01B00790 = op_oef2_a_get(D_01B00558, 4, 0);
    func_002EF0D0(&D_01B007A0, 0, 0x30);
    D_01B007A0.draw.color.word = 0x80808080;
    D_01B007A0.draw.flags = 0x80;
    anim_particle_pool_init(&D_01B007E0, D_01B007D0, 500);
    anim_particle_pool_set_forces(&D_01B007E0, 0, 0.0f, 0.0f);
    return 1;
}

int shield_break_particle_update(void)
{
    float pos[4];
    int bone;

    bone = (int)op_random_p(152.0f);
    if (bone == 0) {
        bone = 1;
    }
    if (bone == 0x98) {
        bone = 0x97;
    }
    Ch_ElemGetPos(D_01B00854, bone, 0, (struct Vec4 *)pos);
    if (D_01B00878 < 0x168) {
        shield_break_spawn_white_mote(&D_01B007E0, D_01B00794, pos);
        shield_break_spawn_white_mote(&D_01B007E0, D_01B00794, pos);
        if (D_01B00878 % 5 == 0) {
            shield_break_spawn_blue_mote(&D_01B007E0, D_01B00790, pos);
        }
    }
    anim_particle_pool_update(&D_01B007E0);
    D_01B00870 = anim_particle_pool_count_active(&D_01B007E0);
    D_01B0054C = anim_particle_pool_draw(&D_01B007E0, &D_01B007A0, D_01B0054C, 0.0f);
    if ((u8 *)D_01B0054C >= (u8 *)D_01B00548 + 0x80000) {
        func_01B01E78(D_01B02A78);
    }
    func_002DA610(0, 0);
    return anim_particle_pool_count_active(&D_01B007E0) != 0;
}

int shield_break_particle_close(void)
{
    func_01B01E48(D_01B02A98, D_01B00850);
    return 1;
}

int shield_break_hit_init(Slot80 *p)
{
    func_01B01E48(D_01B02AB0, D_01B00850);
    g_PppCurrentHeapMgr = &D_01B00560;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B0055C->parts, 0), 1);
    p->pose.position.x = -32.0f;
    p->pose.position.y = -22.0f;
    p->pose.position.z = 23.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = -0x1600;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.329593986f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
