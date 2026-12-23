#include "vu0.h"
#include "p8_types.h"
/* EE Battle-Effect Overlay: group 0x11, file 09643 (0x01B01D50..0x01B02324)
 * .text: 7 functions (1,492 bytes)
 */
#include "model_trail.h"

#include "ovl_resident.h"

extern u8 *D_01B094A8;
extern u8 D_01B09360[];
extern int D_01B00838[];

void effect_target_get_bone_pos(int a0, int a1, int a2, void *a3);
void model_trail_draw(void *a0, void *a1, void *a2);
void op_et_tex_load_triger(int a0);
int MsPauseChrEffectAll(int a0);
void func_0029A878(void);
void effect_color_flash_start(void *a0, int a1);
void **particle_mgr_get_shape_anim(void *a0, int a1);
void func_01B01898(ModelTrail *trail, TrailRes *resource);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);
void bahamut_summon_back_color_lerp_start(void *a0, int a1);
void func_01B016D0(void);
void particle_mgr_free(void *a0, void *a1);
void particle_mgr_start(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);
void effect_target_make_scale_rot_mtx(int a0, void *a1, void *a2);

void func_01B01D50(P8Task *task)
{
    float m[4][4];
    float pos[4];
    u8 *s3 = D_01B094A8;
    FadeScene *scene = (FadeScene *)s3;
    ModelTrail *trail;
    int i;

    sceVu0UnitMatrix(m);
    trail = scene->set.trails;
    m[0][0] = m[1][1] = m[2][2] = 0.3f;
    for (i = 0; i < 4; i++) {
        effect_target_get_bone_pos(-1, D_01B00838[i], 0, pos);
        if (scene->set.enabled == 0) {
            if (trail->startColor.rgba[3] >= 2) {
                trail->startColor.rgba[3]--;
            } else {
                trail->startColor.rgba[3] = 0;
            }
        }
        model_trail_draw(trail, m, pos);
        trail++;
    }
}

void func_01B01E28(void)
{
    op_et_tex_load_triger(0);
    MsPauseChrEffectAll(0);
    func_0029A878();
}

void func_01B01E50(void)
{
    u8 *s3;
    u8 *v0;
    void *s1;
    ModelTrail *trail;
    int i;

    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    s3 = D_01B094A8;
    v0 = s3 + 0xB00;
    v0[0x83] = 0x80;
    v0[0x80] = 0xFF;
    v0[0x81] = 0xFF;
    v0[0x82] = 0xFF;
    v0[0x84] = 0xFF;
    v0[0x85] = 0xFF;
    v0[0x86] = 0xFF;
    v0[0x98] = 0x48;
    v0[0x87] = 0;
    *(int *)(v0 + 0x88) = 0;
    v0[0x99] = 0;
    effect_color_flash_start(v0, 0x14);
    s1 = *particle_mgr_get_shape_anim(D_01B09360, 8);
    trail = ((FadeScene *)s3)->set.trails;
    for (i = 0; i < 4; i++) {
        func_01B01898(trail, s1);
        trail->steps = 0x96;
        trail->spacing = 4.0f;
        trail->startColor.rgba[3] = 0x18;
        trail++;
    }
    ((FadeScene *)s3)->set.enabled = 1;
    if (((FadeScene *)s3)->set.updateTask == 0) {
        P8Task *t = effect_task_alloc(func_01B01D50);
        effect_task_enqueue(t);
        ((FadeScene *)s3)->set.updateTask = t;
    }
}

void func_01B01F80(u8 *a0)
{
    int c[4];

    c[0] = *(int *)(a0 + 0x2C);
    c[1] = *(int *)(a0 + 0x30);
    c[2] = *(int *)(a0 + 0x34);
    c[3] = 0x80;
    bahamut_summon_back_color_lerp_start(c, *(int *)(a0 + 0x38));
}

void func_01B01FC8(void)
{
    ((FadeScene *)D_01B094A8)->set.enabled = 0;
}

void func_01B01FD8(P8Task *task)
{
    u8 *w = D_01B094A8;
    FadeScene *scene = (FadeScene *)w;

    if (scene->set.fadeFrames > 0) {
        (scene->set.fadeFrames)--;
    }
    func_01B016D0();
}

#define SHARED_FN func_01B01FF8
#define SHARED_S1 D_01B094A8
#define SHARED_S2 particle_mgr_get_shape_anim
#define SHARED_S3 D_01B09360
#define SHARED_S4 func_01B01898
#define SHARED_S5 particle_mgr_free
#define SHARED_S6 particle_mgr_start
#define SHARED_S7 effect_target_make_scale_rot_mtx
#define SHARED_S8 effect_task_alloc
#define SHARED_S9 func_01B01FD8
#define SHARED_S10 effect_task_enqueue
#include "shared/func_01B02FA0_09212.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7
#undef SHARED_S8
#undef SHARED_S9
#undef SHARED_S10
