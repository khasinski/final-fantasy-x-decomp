#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void func_01B0CF88(void *);
extern void func_01B0DDB8(void *);
extern void EgoShake_init(void *);
extern void EgdBlur2_init(void *);
extern void jecht_shot_camera_start(void *, void *, void *);
extern void jecht_shot_scene_start(void *, void *, void *);

extern void *D_01B0004C;
extern T6_PrOps D_01B00050;
extern void *D_01B00708;
extern void *D_01B0070C;
extern void *D_01B007BC;
extern u8 D_01B008E0[];
extern u8 D_01B00970[];
extern u8 D_01B00B80[];
extern u8 D_01B00B98[];
extern u8 D_01B00BB0[];
extern u8 D_01B00BD0[];
extern u8 D_01B00BF0[];
extern u8 D_01B00C10[];
extern u8 D_01B00C60[];
extern u8 D_01B00D20[];
extern u8 D_01B015B0[];
extern u8 D_01B01650[];
extern HeapMgr D_01B17E88;
extern u8 D_01DF2BE0[];
extern u8 D_01CF2BE0[];

typedef struct {
    void *a;
    void *b;
    void *c;
    void *d;
} Args4;

typedef struct {
    void *a;
    void *b;
    void *c;
    u8 d;
} Args4B_09621_9ae0;

s32 jecht_shot_init(void) {
    union {
        Args4 p;
        Args4B_09621_9ae0 pb;
    } arg;
    void *tmp0;
    void *tmp1;

    ego_targets_init_battle();
    D_01B0004C = D_01DF2BE0;

    tmp0 = D_01B00B80;
    EgoTaskTag_init(&tmp0);

    tmp1 = D_01B00B98;
    EgoTaskTag_init(&tmp1);

    arg.p.a = D_01B00BB0;
    arg.p.b = 0;
    func_01B0CF88(&arg.p);
    *(u8 *)(D_01B00BB0 + 0x1B) = 1;

    arg.p.a = D_01B00BD0;
    arg.p.b = 0;
    func_01B0CF88(&arg.p);
    *(u8 *)(D_01B00BD0 + 0x1B) = 1;

    arg.p.a = D_01B00BF0;
    arg.p.b = 0;
    func_01B0CF88(&arg.p);

    arg.pb.a = D_01B015B0;
    arg.pb.b = D_01B00BB0;
    arg.pb.c = D_01B007BC;
    arg.pb.d = 0;
    func_01B0DDB8(&arg.pb);

    arg.p.a = D_01B00C10;
    arg.p.b = D_01B00BB0;
    EgoShake_init(&arg.p);

    arg.p.a = D_01B00C60;
    arg.p.b = D_01B00BF0;
    arg.p.c = D_01B008E0;
    arg.p.d = D_01B00970;
    EgdBlur2_init(&arg.p);

    {
        float *c = (float *)D_01B00C60;
        c[8] = c[9] = c[10] = c[12] = c[13] = c[14] = 128.0f;
        c[11] = c[15] = 0.0f;
        c[25] = c[24] = 1.0f;
        op_oef2_set2(D_01B00708);
    }

    op_oef2_set2(D_01B0070C);
    {
        /* DEBT(REG): retain the high half of the config address across particle init */
        register u8 *s6 __asm__("$22") = (u8 *)0x01B10000;
        HeapCfg *p = P8ParticleConfig(D_01B00708, 0);
        *(HeapCfg **)(s6 + 0x7EB4) = p;
        _pppInitData(p, &D_01B00050);
        pppInitEnv(&D_01B17E88, *(HeapCfg **)(s6 + 0x7EB4), D_01CF2BE0, 0x00100000);
    }
    op_oef2_tex_clut_cue_multi(D_01B0070C, 0, 10, 2);
    op_oef2_sound_cue_multi(D_01B0070C, 0, 1000, 2);
    ChN_ReadSystemMGRPstart(0x301E, 1);
    Ch_DataRead(0x301E);
    jecht_shot_camera_start(D_01B00D20, D_01B015B0, D_01B00C10);
    jecht_shot_scene_start(D_01B01650, D_01B015B0, D_01B00C10);
    return 0;
}
