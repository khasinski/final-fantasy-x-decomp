#include "p8_particle_setup.h"
#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x18];
    int w18;
    u8 pad1C[0x34];
    int w50;
} Obj3F78;

typedef struct {
    void *p0;
    void *p4;
    void *p8;
} Msg3_09557_3f78;

typedef struct {
    void *p0;
    void *p4;
} Msg2_09557_3f78;

typedef struct {
    u8 pad00[0x1B];
    u8 b1B;
} NodeA28;

extern void *D_01B0004C;
extern u8 D_01B00050[];
extern struct Oef2Hdr *D_01B00640;
extern u8 D_01B00A10[];
extern NodeA28 D_01B00A28;
extern u8 D_01B00A48[];
extern u8 D_01B00A68[];
extern u8 D_01B00B70[];
extern struct HeapMgr D_01B10530;
extern P8PppCfg *D_01B1055C;
extern u8 D_01BADF80[];
extern u8 D_01CADF80[];

extern void _pppInitData(P8PppCfg *, void *);
extern void pppInitEnv(struct HeapMgr *, P8PppCfg *, void *, int);

extern void ego_targets_init_battle(void);
extern void camisade_scene_task(void);
extern void EgoShake_init(void *);
extern void effect_clear_screen_offset(void *);
extern void EgoNode_detach(void *);
extern void func_01B04E18(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_init(void *);
extern void EgoTaskTag_push_back(void *);

void camisade_scene_start(Obj3F78 *o)
{
    Msg3_09557_3f78 m;
    m.p0 = o;
    m.p4 = (void *)camisade_scene_task;
    m.p8 = o;
    EgoTask_init(&m);
    m.p0 = D_01B00A10;
    m.p4 = o;
    EgoTaskTag_push_back(&m);
    o->w50 = 0;
    o->w18 = 0;
}

int camisade_effect_init(void)
{
    Msg2_09557_3f78 m;
    void *p;

    ego_targets_init_battle();
    D_01B0004C = D_01CADF80;
    p = D_01B00A10;
    EgoTaskTag_init(&p);
    m.p0 = &D_01B00A28;
    m.p4 = 0;
    func_01B04E18(&m);
    D_01B00A28.b1B = 1;
    m.p0 = D_01B00A48;
    m.p4 = 0;
    func_01B04E18(&m);
    m.p0 = D_01B00A68;
    m.p4 = &D_01B00A28;
    EgoShake_init(&m);
    op_oef2_set2(D_01B00640);
    D_01B1055C = P8ParticleConfig(D_01B00640, 0);
    _pppInitData(D_01B1055C, D_01B00050);
    pppInitEnv(&D_01B10530, D_01B1055C, D_01BADF80, 0x100000);
    op_oef2_tex_clut_cue_multi(D_01B00640, 0, 1000, 2);
    op_oef2_sound_cue_multi(D_01B00640, 0, 1000, 2);
    camisade_scene_start((Obj3F78 *)D_01B00B70);
    return 0;
}

int camisade_effect_fini(void)
{
    void *p0;
    void *p1;

    p0 = D_01B00A68;
    EgoNode_detach(&p0);
    p1 = D_01B00A68;
    effect_clear_screen_offset(&p1);
    return 0;
}
