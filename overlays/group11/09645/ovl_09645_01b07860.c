#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"
#include "externs.h"

typedef struct Ovl09645FlagObj {
    u8 pad00[0x1B];
    u8 b1B;
} Ovl09645FlagObj;

typedef struct Ovl09645VecObj {
    u8 pad00[0x20];
    union {
        float f[4];
        s32 w[4];
        u_long128 q;
    } v20_09645_01b07860;
} Ovl09645VecObj;

typedef struct Ovl09645Node {
    u8 pad00[0x14C];
    u8 b14C;
} Ovl09645Node;

typedef struct MsgA758 {
    void *a;
    void *b;
    s32 c;
    u8 d;
    u8 pad[3];
} MsgA758;

extern void *D_01B0004C;
extern T6_PrOps D_01B00050;
extern struct Oef2Hdr *D_01B00730;
extern struct Oef2Hdr *D_01B00734;
extern u8 D_01B00750;
extern Ovl09645FlagObj D_01B00B30;
extern Ovl09645FlagObj D_01B00B50;
extern u8 D_01B00B90[];
extern union {
    float f[4];
    u_long128 q;
} D_01B00BB0;
extern Ovl09645VecObj D_01B00DD0;
extern Ovl09645VecObj D_01B00E00;
extern u8 D_01B00E30[];
extern Ovl09645VecObj D_01B01CC0;
extern u8 D_01B01D50[];
extern u8 D_01B01F40[];
extern Ovl09645VecObj D_01B01F80;
extern Ovl09645VecObj D_01B01FB0;
extern Ovl09645VecObj D_01B01FE0;
extern Ovl09645Node D_01B02010;
extern Ovl09645VecObj D_01B02410;
extern Ovl09645VecObj D_01B02440;
extern Ovl09645VecObj D_01B02470;
extern Ovl09645Node D_01B024A0;
extern Ovl09645VecObj D_01B02650;
extern Ovl09645VecObj D_01B02680;
extern Ovl09645VecObj D_01B026B0;
extern Ovl09645Node D_01B026E0;
extern u8 D_01B02C40[];
extern u8 D_01B032B0[];
extern HeapMgr D_01B150A0;
extern HeapCfg *D_01B150CC;
extern u8 D_01C1C870[];
extern u8 D_01D1C870[];

void ChN_ReadSystemMGRPstart(s32, s32);
void Ch_DataRead(s32);
void Sg_AccSetClear(s32, s32, s32, s32);
struct Chr;
struct Chr *MsGetChrHandle(s32);
void MsGetChrScale(s32, void *);
int MsGetChrDir(s32, float *);
s32 MsGetChrBtlPos(int, float *);
void MsBattleSpecialCameraPause(s32);
s32 op_oef2_stream_cue(void *, s32, s32);
extern int op_oef2_sound_cue_multi(struct Oef2Hdr *, u16, u16, int);
void op_oef2_set2(struct Oef2Hdr *);
struct Oef2Hdr;
int op_oef2_tex_clut_cue_multi(struct Oef2Hdr *p, u16 start, u16 end, int mask);
void sceVu0CopyVector(void *, void *);

void ego_targets_init_battle(void);
void unused_anima_summon_camera_start(void *);
void unused_anima_summon_scene_start(void *);
void func_01B09928(void *);
void func_01B0A758(void *);
void func_01B0E1B0(void *);
void EgoBonePos_init(void *);
void func_01B0F198(void *);
void func_01B0FEF0(void *);
void func_01B10BA8(void *);
void EgoTaskTag_init(void *);

#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
#define DEF_CALL4(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d) { void *m[4]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; name(m); }
#define DEF_CALL6(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d, void *e, void *f) { void *m[6]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; m[4] = e; m[5] = f; name(m); }

DEF_CALL1(EgoTaskTag_init)
DEF_CALL2(func_01B09928)
DEF_CALL2(func_01B0E1B0)
DEF_CALL4(EgoBonePos_init)
DEF_CALL4(func_01B0F198)
DEF_CALL2(func_01B0FEF0)

static __inline__ void call_func_01B10BA8_a(void *a, void *b, void *c, void *d, void *e, void *f)
{
    void *m[6];
    /* DEBT(REG): use a0 for the first word before passing the message address */
    register void *a0_tmp __asm__("$4") = a;
    m[0] = a0_tmp;
    m[4] = e;
    m[1] = b;
    m[2] = c;
    m[3] = d;
    m[5] = f;
    func_01B10BA8(m);
}

static __inline__ void call_func_01B0A758(void *a, void *b, s32 c, u8 d)
{
    MsgA758 m;
    m.b = b;
    m.d = d;
    m.c = c;
    m.a = a;
    func_01B0A758(&m);
}

DEF_CALL6(func_01B10BA8)

s32 unused_anima_summon_init(void)
{
    float f38;

    ego_targets_init_battle();
    D_01B0004C = D_01D1C870;
    op_oef2_set2(D_01B00730);
    op_oef2_set2(D_01B00734);
    D_01B150CC = P8ParticleConfig(D_01B00730, 0);
    _pppInitData(D_01B150CC, &D_01B00050);
    pppInitEnv(&D_01B150A0, D_01B150CC, D_01C1C870, 0x100000);
    op_oef2_tex_clut_cue_multi(D_01B00730, 0, 0xB, 2);
    op_oef2_sound_cue_multi(D_01B00734, 0, 0x3E8, 2);
    op_oef2_stream_cue(op_oef2_a_get(D_01B00734, 6, 1), 0, 2);
    op_oef2_stream_cue(op_oef2_a_get(D_01B00734, 6, 2), 1, 2);

    call_EgoTaskTag_init(D_01B00B00);
    call_EgoTaskTag_init(D_01B00B18);

    call_func_01B09928(&D_01B00B30, 0);
    D_01B00B30.b1B = 1;
    call_func_01B09928(&D_01B00B50, 0);
    D_01B00B50.b1B = 1;
    call_func_01B09928(D_01B00B70, 0);
    call_func_01B09928(D_01B00B90, 0);

    MsGetChrBtlPos(D_01B00740, D_01B00BB0.f);
    D_01B00BB0.f[3] = 1.0f;

    call_func_01B0E1B0(&D_01B00DD0, &D_01B00B30);
    sceVu0CopyVector(D_01B00DD0.v20_09645_01b07860.f, &D_01B00BB0);
    D_01B00DD0.v20_09645_01b07860.f[1] -= 600.0f;

    call_func_01B0E1B0(&D_01B00E00, &D_01B00B30);
    sceVu0CopyVector(D_01B00E00.v20_09645_01b07860.f, &D_01B00BB0);

    call_func_01B10BA8_a(D_01B00E30, &D_01B00B30, D_01B008F0, &D_01B00E00, D_01B008C0, D_01B00890);

    D_01B02400 = MsGetChrHandle(D_01B00740);

    call_func_01B0E1B0(&D_01B02440, &D_01B00B30);
    D_01B02440.v20_09645_01b07860.q = D_01B00BB0.q;

    call_func_01B0E1B0(&D_01B02410, &D_01B00B30);
    MsGetChrScale(D_01B00740, D_01B02410.v20_09645_01b07860.f);
    D_01B02410.v20_09645_01b07860.f[3] = 0.001f;

    call_func_01B0FEF0(&D_01B02470, &D_01B00B30);
    D_01B02470.v20_09645_01b07860.w[0] = 0;
    MsGetChrDir(D_01B00740, &f38);
    D_01B02470.v20_09645_01b07860.w[2] = 0;
    D_01B02470.v20_09645_01b07860.w[1] = (s32)((4.712389f - f38) * 32768.0f / 3.1415927f);

    call_func_01B10BA8(&D_01B024A0, &D_01B00B30, D_01B008F0, &D_01B02440, &D_01B02470, &D_01B02410);
    D_01B024A0.b14C = 1;

    call_EgoBonePos_init(D_01B025F0, &D_01B00B30, D_01B02400, (void *)0x6B);

    call_func_01B0FEF0(&D_01B01CC0, &D_01B00B30);
    {
        s32 x = D_01B02470.v20_09645_01b07860.w[0];
        s32 y = D_01B02470.v20_09645_01b07860.w[1];
        s32 z = D_01B02470.v20_09645_01b07860.w[2];
        D_01B01CC0.v20_09645_01b07860.w[0] = x;
        D_01B01CC0.v20_09645_01b07860.w[1] = y;
        D_01B01CC0.v20_09645_01b07860.w[2] = z;
    }
    call_func_01B10BA8(D_01B01D50, &D_01B00B30, D_01B008F0, &D_01B00E00, &D_01B01CC0, D_01B00890);

    D_01B02640 = MsGetChrHandle(D_01B00750);
    call_func_01B0E1B0(&D_01B02680, &D_01B00B30);
    D_01B02680.v20_09645_01b07860.f[3] = 1.0f;
    D_01B02680.v20_09645_01b07860.w[0] = 0;
    D_01B02680.v20_09645_01b07860.w[1] = 0;
    D_01B02680.v20_09645_01b07860.w[2] = 0;

    call_func_01B0E1B0(&D_01B02650, &D_01B00B30);
    MsGetChrScale(D_01B00750, D_01B02650.v20_09645_01b07860.f);
    D_01B02650.v20_09645_01b07860.f[3] = 0.001f;

    call_func_01B0FEF0(&D_01B026B0, &D_01B00B30);
    D_01B026B0.v20_09645_01b07860.w[0] = 0;
    D_01B026B0.v20_09645_01b07860.w[1] = 0;
    D_01B026B0.v20_09645_01b07860.w[2] = 0;

    call_func_01B10BA8(&D_01B026E0, &D_01B00B30, D_01B01D50, &D_01B02680, &D_01B026B0, &D_01B02650);
    D_01B026E0.b14C = 1;

    ChN_ReadSystemMGRPstart(0x300F, 1);
    Ch_DataRead(0x300F);

    call_func_01B0FEF0(&D_01B01FE0, &D_01B00B30);
    D_01B01FE0.v20_09645_01b07860.w[0] = 0;
    D_01B01FE0.v20_09645_01b07860.w[1] = 0;
    D_01B01FE0.v20_09645_01b07860.w[2] = 0;

    call_func_01B0E1B0(&D_01B01FB0, &D_01B00B30);
    sceVu0CopyVector(D_01B01FB0.v20_09645_01b07860.f, D_01B02410.v20_09645_01b07860.f);
    D_01B01FB0.v20_09645_01b07860.f[3] *= 4.0f;

    call_func_01B0E1B0(&D_01B01F80, &D_01B00B30);
    D_01B01F80.v20_09645_01b07860.w[0] = 0;
    D_01B01F80.v20_09645_01b07860.w[2] = 0;
    D_01B01F80.v20_09645_01b07860.f[1] = D_01B02410.v20_09645_01b07860.f[1] * -350.0f;
    D_01B01F80.v20_09645_01b07860.w[3] = 0;

    call_func_01B0F198(D_01B01F40, &D_01B00B30, &D_01B01F80, &D_01B00DD0);

    call_func_01B10BA8(&D_01B02010, &D_01B00B30, D_01B008F0, D_01B01F40, &D_01B01FE0, &D_01B01FB0);
    D_01B02010.b14C = 1;

    MsBattleSpecialCameraPause(1);
    Sg_AccSetClear(1, 0, 0, 0);
    call_func_01B0A758(D_01B02830, &D_01B00B30, D_01B00750, 0);
    unused_anima_summon_scene_start(D_01B032B0);
    unused_anima_summon_camera_start(D_01B02C40);
    return 0;
}
