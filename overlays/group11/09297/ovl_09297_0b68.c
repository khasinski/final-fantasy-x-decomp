#include "p9_camera.h"
#include "particle_shake.h"
#include "task_transition.h"
#include "p8_character_path.h"
#include "p9_vm.h"
#include "p8_particle_setup.h"
#include "vu0.h"
#include "ovl_resident.h"

extern u8 g_heap_buf[];
extern void *g_7cf0;
extern void *g_7cf4;
extern P8PppMgr g_7590;
extern P8CharacterPath g_7440;
extern ParticleShake g_7500;
extern P9Vm g_7530;
extern P8PObj g_objs[6];
extern u8 g_res_data[];
extern u8 g_hdr_40[];
extern const P8MotCmd g_5e0[];
extern P9Word g_568[];
extern float g_630[];
extern float g_648[];

extern void ovl_3d90(P8PppMgr *, void *, void *, int);
extern void ovl_6e68(P8CharacterPath *, int, void *, int, float, float, float);
extern void ovl_2f30(int, P8Motion *, const P8MotCmd *);
extern void ovl_20c0(int);
extern void ovl_51f0(int);
extern void ovl_54d8(int);
extern P9Camera *ovl_5520(int);
extern void ovl_6d48(P9Vm *, P9Word *);
extern P8Task *ovl_3b08(P8TaskFn);
extern void ovl_3cd0(P8Task *);
extern int ovl_6d68(P9Vm *);
extern int ovl_3f48(P8PppMgr *, void *);
extern void ovl_3288(P8Motion *, int);
extern void ovl_22b0(int, int);
extern void ovl_5330(void);
extern void ovl_0b48(P8Task *);
extern P8PObj *ovl_3e68(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern void ovl_1548(int, void *, int);
extern float ovl_1420(int);
extern void ovl_2040(int, int);
extern int ovl_1390(int);
extern void func_00110570(int, int);
extern void ovl_5638(P9Camera *, int, float *, int, int);
extern void ovl_7190(ParticleShake *, int);

void ovl_09297_0cf8(P8Task *task);

int ovl_09297_0b68(void)
{
    float pos[4];
    u8 *heap = g_heap_buf;
    P8PppMgr *mgr = &g_7590;
    P9Camera *cam;

    g_7cf4 = heap + 0x40000;
    g_7cf0 = heap;
    mgr->cfg = P8ParticleConfig(g_res_data, 0);
    ovl_3d90(mgr, g_hdr_40, g_7cf0, 0x40000);

    pos[0] = -194.0f;
    pos[1] = 0.0f;
    pos[2] = 60.0f;
    pos[3] = 1.0f;
    ovl_6e68(&g_7440, -1, pos, 28, 0.7f, 1.3f, 0.99f);
    ovl_2f30(-1, &g_7440.motion, g_5e0);
    ovl_20c0(-1);
    ovl_51f0(1);
    ovl_54d8(0);

    cam = ovl_5520(-1);
    cam->ref1.x = -376.0f;
    cam->ref1.y = 65.0f;
    cam->ref1.z = 199.0f;
    cam->ref0.x = -199.0f;
    cam->ref0.y = -5.0f;
    cam->ref0.z = 64.0f;

    ovl_6d48(&g_7530, g_568);
    ovl_3cd0(ovl_3b08(ovl_09297_0cf8));
    return 0;
}

void ovl_09297_0cf8(P8Task *task)
{
    int a = ovl_6d68(&g_7530);
    int b = ovl_3f48(&g_7590, g_7cf4);

    if (b == 1 && a == 1) {
        ovl_3288(&g_7440.motion, 1);
        ovl_22b0(-1, 0);
        ovl_5330();
        SetTaskCountdown(task, 3, ovl_0b48);
    }
}

void ovl_09297_0d98(void)
{
    P8PObj *obj;

    obj = &g_objs[2];
    ovl_3e68(&g_7590, obj, 2, 0, 0, 0, 0.48f);
    ovl_1548(-1, obj->trans.f, 2);
    obj->rot.v.y = ovl_1420(-1);
    obj->trans.f[1] -= 8.0f;
    obj->offset.v.x = -20.0f;
    obj->offset.v.z = 20.0f;

    obj = &g_objs[0];
    ovl_3e68(&g_7590, obj, 0, 0x30, 0, 0, 0.8f);
    ovl_1548(-1, obj->trans.f, 1);
    obj->rot.v.y = ovl_1420(-1);
    obj->trans.f[1] += 5.0f;
    obj->offset.v.z = 20.0f;

    obj = &g_objs[4];
    ovl_3e68(&g_7590, obj, 4, 0x30, 0, 0, 0.6f);
    ovl_1548(-1, obj->trans.f, 1);
    obj->rot.v.y = ovl_1420(-1);

    obj = &g_objs[1];
    ovl_3e68(&g_7590, obj, 1, 0x64, 0, 0, 0.6f);
    obj->trans.f[0] = -194.0f;
    obj->trans.f[1] = 50.0f;
    obj->trans.f[2] = 60.0f;

    obj = &g_objs[5];
    ovl_3e68(&g_7590, obj, 5, 0x8A, 0, 0, 0.5f);
    obj->trans.f[0] = -224.0f;
    obj->trans.f[1] = 30.0f;
    obj->trans.f[2] = 60.0f;
}

void ovl_09297_0f98(void)
{
    float pos[4];
    P8CharacterPath *s = &g_7440;

    func_001B6790(s->characterId, pos);
    pos[3] = 1.0f;
    MMI_COPY_VEC_A3(&s->origin, pos);

    pos[1] += 300.0f;
    MMI_COPY_VEC_A3(&s->destination, pos);

    s->control[4].x = 0.0f;
    s->control[4].y = 300.0f;
    s->control[4].z = 0.0f;
    s->control[4].w = 1.0f;
    __asm__ volatile("lq $7, 0(%1)" : : "r"(&s->control[1]), "r"(&s->control[4]) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(&s->control[1]) : "memory");
    __asm__ volatile("lq $7, 0(%1)" : : "r"(&s->control[2]), "r"(&s->control[4]) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(&s->control[2]) : "memory");
    __asm__ volatile("lq $7, 0(%1)" : : "r"(&s->control[3]), "r"(&s->control[4]) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(&s->control[3]) : "memory");

    s->remaining = 50;
    s->increment = 0.02f;
    s->progress = 0.0f;
    ovl_2040(-1, 0);
    func_00110570(ovl_1390(-1), 0);
}

void ovl_09297_1078(void)
{
    P9Camera *cam = ovl_5520(-1);

    cam->ref1.x = 128.0f;
    cam->ref1.y = -16.0f;
    cam->ref1.z = 62.0f;
    cam->ref0.x = -270.0f;
    cam->ref0.y = -13.0f;
    cam->ref0.z = 62.0f;
}

void ovl_09297_10d8(void)
{
    P9Camera *cam = ovl_5520(-1);

    ovl_5638(cam, 0, g_630, 2, 40);
    ovl_5638(cam, 1, g_648, 2, 40);
}

void ovl_09297_1138(void)
{
    ParticleShake *s = &g_7500;

    ovl_7190(s, 0x30);
    s->curve[0][0] = 0.0f;
    s->curve[0][1] = 2.0f;
    s->curve[0][2] = 0.0f;
    s->curve[1][0] = 0.0f;
    s->curve[1][1] = 0.0f;
    s->curve[1][2] = 0.0f;
}
