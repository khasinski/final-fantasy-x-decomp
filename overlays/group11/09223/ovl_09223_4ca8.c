#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_msg_types.h"
#include "ovl_resident.h"
extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void func_01B05798(void *);
extern void func_01B06130(void *);
extern void EgoChrAng_init(void *);
extern void func_01B067D8(void *);
extern void func_01B08CB0(void *);
extern void func_01B05C60(void *);
extern void func_01B07790(void *);
extern float ego_vec_angle_xz(void *);
extern int MsSetChrRot(s32, float);
struct Oef2Hdr;
extern s32 MsGetDamageResult(s32, u8, void *, void *, void *);
extern void ego_effect_start_task_clear_frame(void);

extern void *D_01B0004C;
extern T6_PrOps D_01B00050;
extern struct Oef2Hdr *D_01B004D8;
extern s32 D_01B004E8;
extern s32 D_01B004EC;
extern u8 D_01B004F8;
extern u8 D_01B006A0[];
extern u8 D_01B008B0[];
extern u8 D_01B008C8[];
extern u8 D_01B008E8[];
extern u8 D_01B00910[];
extern u8 D_01B00950[];
extern u8 D_01B00990[];
extern u8 D_01B009E0[];
extern u8 D_01B00B30[];
extern u8 D_01B00B70[];
extern u8 D_01B00BB0[];
extern u8 D_01B00C00[];
extern u8 D_01B00D50[];
extern u8 D_01B00D80[];
extern u8 D_01B00DB0[];
extern u8 D_01B00DE0[];
extern float D_01B00E10;
extern s32 D_01B00E14;
extern HeapMgr D_01B0D1C8;
extern HeapCfg *D_01B0D1F4;
extern u8 D_01D58200[];
extern u8 D_01B58200[];

s32 seed_burst_init(void) {
    union {
        Args6 p;
        struct {
            float v0[4];
            union {
                Args6 q;
                float v1[4];
            } u;
        } vecs;
    } arg;
    void *p0;
    s32 tmp;

    ego_targets_init_battle();
    D_01B0004C = D_01D58200;
    p0 = D_01B008B0;
    EgoTaskTag_init(&p0);

    arg.p.a = D_01B008C8;
    arg.p.b = 0;
    func_01B05798(&arg.p);
    D_01B008C8[0x1B] = 1;

    arg.p.a = D_01B008E8;
    arg.p.b = 0;
    func_01B05798(&arg.p);

    arg.p.a = D_01B00910;
    arg.p.b = D_01B008C8;
    func_01B06130(&arg.p);

    arg.p.a = D_01B00950;
    arg.p.b = D_01B008C8;
    EgoChrAng_init(&arg.p);

    arg.p.a = D_01B00990;
    arg.p.b = D_01B008C8;
    func_01B067D8(&arg.p);

    {
        Args6 *q = &arg.vecs.u.q;
        u8 id = (u8)D_01B004EC;
        arg.vecs.u.q.a = D_01B009E0;
        q->f = D_01B00990;
        D_01B00910[0x30] = id;
        D_01B00950[0x34] = id;
        q->d = D_01B00910;
        q->e = D_01B00950;
        D_01B00990[0x40] = id;
        q->b = D_01B008C8;
        q->c = D_01B006A0;
        func_01B08CB0(q);
    }

    arg.p.a = D_01B00B30;
    arg.p.b = D_01B008C8;
    func_01B06130(&arg.p);

    arg.p.a = D_01B00B70;
    arg.p.b = D_01B008C8;
    EgoChrAng_init(&arg.p);

    arg.p.a = D_01B00BB0;
    arg.p.b = D_01B008C8;
    func_01B067D8(&arg.p);

    {
        u8 id = D_01B004F8;
        arg.p.c = D_01B006A0;
        arg.p.f = D_01B00BB0;
        arg.p.a = D_01B00C00;
        D_01B00B30[0x30] = id;
        D_01B00B70[0x34] = id;
        arg.p.d = D_01B00B30;
        arg.p.e = D_01B00B70;
        D_01B00BB0[0x40] = id;
        arg.p.b = D_01B008C8;
        func_01B08CB0(&arg.p);
    }

    arg.p.a = D_01B00D50;
    arg.p.b = D_01B008C8;
    func_01B05C60(&arg.p);
    *(float *)(D_01B00D50 + 0x20) = 1.0f;
    *(float *)(D_01B00D50 + 0x24) = 1.0f;
    *(float *)(D_01B00D50 + 0x28) = 1.0f;
    *(float *)(D_01B00D50 + 0x2C) = 0.1f;

    arg.p.a = D_01B00DB0;
    arg.p.b = D_01B008C8;
    func_01B05C60(&arg.p);
    *(float *)(D_01B00DB0 + 0x20) = 1.0f;
    *(float *)(D_01B00DB0 + 0x24) = 1.0f;
    *(float *)(D_01B00DB0 + 0x28) = 1.0f;
    *(float *)(D_01B00DB0 + 0x2C) = 0.6f;

    arg.p.a = D_01B00D80;
    arg.p.b = D_01B008C8;
    func_01B07790(&arg.p);
    *(s32 *)(D_01B00D80 + 0x20) = 0;
    *(s32 *)(D_01B00D80 + 0x24) = 0;
    *(s32 *)(D_01B00D80 + 0x28) = 0;

    {
        u8 id = D_01B004F8;
        MsGetChrPos(D_01B004EC, arg.vecs.v0);
        MsGetChrPos(id, arg.vecs.u.v1);
        sceVu0SubVector(arg.vecs.v0, arg.vecs.u.v1, arg.vecs.v0);
        D_01B00E10 = ego_vec_angle_xz(arg.vecs.v0);
        MsSetChrRot(D_01B004EC, D_01B00E10);
    }

    arg.p.a = D_01B00DE0;
    arg.p.b = D_01B008C8;
    func_01B07790(&arg.p);
    *(s32 *)(D_01B00DE0 + 0x28) = 0;
    *(s32 *)(D_01B00DE0 + 0x20) = 0;
    *(s32 *)(D_01B00DE0 + 0x24) = (s32)((4.712389f - D_01B00E10) * 32768.0f / 3.1415927f);

    op_oef2_set2(D_01B004D8);
    D_01B0D1F4 = P8ParticleConfig(D_01B004D8, 0);
    _pppInitData(D_01B0D1F4, &D_01B00050);
    pppInitEnv(&D_01B0D1C8, D_01B0D1F4, D_01B58200, 0x200000);
    op_oef2_tex_clut_cue_multi(D_01B004D8, 0, 1000, 2);
    op_oef2_sound_cue_multi(D_01B004D8, 0, 1000, 2);
    D_01B00E14 = (MsGetDamageResult(D_01B004E8, D_01B004F8, &tmp, &tmp, &tmp) == 1);
    ego_effect_start_task_clear_frame();
    return 0;
}
