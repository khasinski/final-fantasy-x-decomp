#include "common.h"

typedef struct {
    void *f00;
    void *f04;
    void *f08;
} ListBB60;

typedef struct {
    u8 pad00[0x20];
    u8 *f20;
    s32 *f24;
    u8 pad28[0x8];
    ListBB60 list;
    u8 pad3C[0xE4];
    s32 f120;
    u16 f124;
} ObjBB60;

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
} PoolNodeBC80;

extern void *g_PppCurrentHeapMgr;
extern PoolNodeBC80 g_list_node_pool[1023];
extern u16 g_bc80_free;
extern u16 g_bc80_used;

extern void _pppAllFreePObject(ObjBB60 *);
extern void effect_list_remove(ListBB60 *, ObjBB60 *);
extern ObjBB60 *effect_list_iter_get(ListBB60 *);
extern void effect_list_iter_next(ListBB60 *);
extern void effect_apply_damage(s32, s32);

s32 particle_mgr_free_all(ObjBB60 *a0) {
    s32 cnt = 0;
    ListBB60 *s1 = &a0->list;
    ObjBB60 *s0;

    s1->f08 = s1->f00;
    while ((s0 = effect_list_iter_get(s1)) != 0) {
        g_PppCurrentHeapMgr = a0;
        _pppAllFreePObject(s0);
        cnt++;
        s0->f124 &= 0x7FFF;
        effect_list_remove(s1, s0);
        if (s0 == effect_list_iter_get(s1)) {
            effect_list_iter_next(s1);
        }
    }
    return cnt;
}

u8 *particle_mgr_get_resource(ObjBB60 *a0, s32 a1) {
    return a0->f20 + a1 * 32;
}

s32 *particle_mgr_get_shape_anim(ObjBB60 *a0, s32 a1) {
    return a0->f24 + a1;
}

void effect_apply_damage_all(void) {
    effect_apply_damage(-5, 0);
}

void effect_apply_damage_all_no_motion(void) {
    effect_apply_damage(-5, 2);
}

void particle_apply_damage(ObjBB60 *a0) {
    effect_apply_damage(a0->f120, 0);
}

void particle_apply_hit_motion_only(ObjBB60 *a0) {
    effect_apply_damage(a0->f120, 8);
}

void particle_apply_damage_no_motion(ObjBB60 *a0) {
    effect_apply_damage(a0->f120, 2);
}

void effect_list_pool_init(void) {
    PoolNodeBC80 *p = g_list_node_pool;
    s32 i;
    for (i = 0; i < 1023; i++) {
        p->f08 = 0;
        p++;
    }
    g_bc80_used = 0;
    g_bc80_free = 1023;
}

u16 effect_list_pool_free_count(void) {
    return g_bc80_free;
}

void effect_list_init(u32 *a0) {
    a0[2] = 0;
    a0[1] = 0;
    a0[0] = 0;
    a0[3] = 0;
}
