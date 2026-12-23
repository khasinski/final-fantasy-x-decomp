#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
extern void *D_01B0004C;
extern T6_PrOps D_01B00060;
extern void *D_01B005C4;
extern u8 D_01B00B40;
extern u8 D_01B00B58[0x20];
extern u8 D_01B00B78;
extern u8 D_01B027A0;
extern u8 D_01B028C0;
extern HeapMgr D_01B0F4D0;
extern HeapCfg *D_01B0F4FC;
extern u8 D_01BC3480;
extern u8 D_01CC3480;

extern void ego_targets_init_simple(void);
extern void geosgano_collapse_debris_start(void *);
extern void geosgano_collapse_scene_task(void *);
extern void func_01B04EE8(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_init(void *);
extern void EgoTaskTag_push_back(void *);

typedef struct {
    u8 pad00[0x18];
    int f18;
    float f1C;
    float f20;
    int pad24;
    int f28;
} OvlB_09418_01b045a0;

void geosgano_collapse_scene_start(OvlB_09418_01b045a0 *a0) {
    struct {
        void *p00;
        void *p04;
        void *p08;
    } arg0;

    arg0.p00 = a0;
    arg0.p04 = (void *)geosgano_collapse_scene_task;
    arg0.p08 = a0;
    EgoTask_init(&arg0);

    arg0.p00 = &D_01B00B40;
    arg0.p04 = a0;
    EgoTaskTag_push_back(&arg0);

    a0->f18 = 0;
    a0->f1C = a0->f20 = 0.0f;
    a0->f28 = 0;
}

int geosgano_collapse_init(void) {
    struct {
        void *p00;
        int p04;
        int pad08;
        int pad0C;
    } arg0;
    void *tmp10;

    ego_targets_init_simple();
    D_01B0004C = &D_01CC3480;
    tmp10 = &D_01B00B40;
    EgoTaskTag_init(&tmp10);

    arg0.p00 = D_01B00B58;
    arg0.p04 = 0;
    func_01B04EE8(&arg0);

    D_01B00B58[0x1B] = 1;

    arg0.p00 = &D_01B00B78;
    arg0.p04 = 0;
    func_01B04EE8(&arg0);

    op_oef2_set2(D_01B005C4);
    D_01B0F4FC = P8ParticleConfig(D_01B005C4, 0);
    _pppInitData(D_01B0F4FC, &D_01B00060);
    pppInitEnv(&D_01B0F4D0, D_01B0F4FC, &D_01BC3480, 0x100000);
    op_oef2_tex_clut_cue_multi(D_01B005C4, 0, 1000, 2);
    op_oef2_sound_cue_multi(D_01B005C4, 0, 1000, 2);
    geosgano_collapse_debris_start(&D_01B027A0);
    geosgano_collapse_scene_start((OvlB_09418_01b045a0 *)&D_01B028C0);
    return 0;
}
