#include "p8_particle_setup.h"

extern unsigned char g_ovl_buf[];
extern unsigned char *g_ovl_ptr_49f0;
extern unsigned char *g_ovl_ptr_49f4;
extern unsigned char g_ovl_dat_0040[];
extern PartCallback g_ovl_cb_cfg[];
extern unsigned char g_ovl_dat_0578[];
extern unsigned char effect_apply_damage_all[];
extern float g_ovl_floor_y;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_objs[];
extern unsigned char g_ovl_dat_9fc0[];

extern void fn_ovl_09c8(P8Task *);
extern void fn_ovl_0bf0(struct ScriptWork *, void *);
extern float fn_ovl_1000(int);
extern void fn_ovl_1128(int, P8Vec *, int);
extern float fn_ovl_1578(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern void particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, void *, float);
extern void fn_ovl_4530(void *, int);

int ovl_09382_0a20(void) {
    unsigned char *p;
    P8PppMgr *mgr;
    P8PObj *obj;
    void *slot;
    P8Task *t;

    p = g_ovl_buf;
    g_ovl_ptr_49f0 = p;
    g_ovl_ptr_49f4 = p + 0x40000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_dat_9fc0, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_49f0, 0x40000);

    obj = &g_ovl_objs[1];
    particle_mgr_start(mgr, obj, 1, 0, 40, effect_apply_damage_all, 0.07f);
    fn_ovl_1128(0, &obj->trans, 2);
    *(obj->rot.f + 1) = fn_ovl_1000(0);
    obj->trans.f[1] += 6.0f;
    slot = p + 0x102800;
    effect_sound_seq_init(slot, g_ovl_dat_9fc0, g_ovl_dat_0578);
    obj->attachment = slot;

    obj--;
    particle_mgr_start(mgr, obj, 0, 20, 0, 0, 0.03f);
    fn_ovl_1128(0, &obj->trans, 2);
    *(obj->rot.f + 1) = fn_ovl_1000(0);
    obj->trans.f[1] += 6.0f;
    g_ovl_cb_cfg[2] = fn_ovl_0bf0;
    obj->partCallbacks = g_ovl_cb_cfg;

    g_ovl_floor_y = fn_ovl_1578(0);
    fn_ovl_4530(p + 0x100000, 32);
    t = effect_task_alloc(fn_ovl_09c8);
    effect_task_enqueue(t);
    return 0;
}
