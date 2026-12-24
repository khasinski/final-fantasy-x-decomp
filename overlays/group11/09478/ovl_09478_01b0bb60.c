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

s32 particle_mgr_free_all(ObjBB60 *mgr) {
    s32 cnt = 0;
    ListBB60 *particles = &mgr->list;
    ObjBB60 *particle;

    particles->f08 = particles->f00;
    while ((particle = effect_list_iter_get(particles)) != 0) {
        g_PppCurrentHeapMgr = mgr;
        _pppAllFreePObject(particle);
        cnt++;
        particle->f124 &= 0x7FFF;
        effect_list_remove(particles, particle);
        if (particle == effect_list_iter_get(particles)) {
            effect_list_iter_next(particles);
        }
    }
    return cnt;
}

u8 *particle_mgr_get_resource(ObjBB60 *mgr, s32 index) {
    return mgr->f20 + index * 32;
}

s32 *particle_mgr_get_shape_anim(ObjBB60 *mgr, s32 index) {
    return mgr->f24 + index;
}

void effect_apply_damage_all(void) {
    effect_apply_damage(-5, 0);
}

void effect_apply_damage_all_no_motion(void) {
    effect_apply_damage(-5, 2);
}

void particle_apply_damage(ObjBB60 *particle) {
    effect_apply_damage(particle->f120, 0);
}

void particle_apply_hit_motion_only(ObjBB60 *particle) {
    effect_apply_damage(particle->f120, 8);
}

void particle_apply_damage_no_motion(ObjBB60 *particle) {
    effect_apply_damage(particle->f120, 2);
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

void effect_list_init(u32 *list) {
    list[2] = 0;
    list[1] = 0;
    list[0] = 0;
    list[3] = 0;
}
