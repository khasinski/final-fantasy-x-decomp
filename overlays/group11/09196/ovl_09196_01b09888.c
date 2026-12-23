#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"
#include "externs.h"

typedef struct Ovl09196FlagObj {
    u8 pad00[0x1B];
    u8 b1B;
} Ovl09196FlagObj;

typedef struct Ovl09196VecObj {
    u8 pad00[0x20];
    union {
        float f[4];
        s32 w[4];
        u_long128 q;
    } v20_09196_01b09888;
} Ovl09196VecObj;

typedef struct Ovl09196Node {
    u8 pad00[0x14C];
    u8 b14C;
} Ovl09196Node;

extern void *D_01B0004C;
extern T6_PrOps D_01B00050;
extern struct Oef2Hdr *D_01B00730;
extern struct Oef2Hdr *D_01B00734;
extern u8 D_01B00750;
extern u8 D_01B00890[];
extern u8 D_01B008C0[];
extern u8 D_01B008F0[];
extern Ovl09196FlagObj D_01B00B30;
extern Ovl09196FlagObj D_01B00B50;
extern u8 D_01B00B70[];
extern u8 D_01B00B90[];
extern union {
    float f[4];
    u_long128 q;
} D_01B00BC0;
extern Ovl09196VecObj D_01B00DE0;
extern Ovl09196VecObj D_01B00E10;
extern u8 D_01B00E40[];
extern Ovl09196VecObj D_01B01CD0;
extern u8 D_01B01D60[];
extern u8 D_01B01F50[];
extern Ovl09196VecObj D_01B01F90;
extern Ovl09196VecObj D_01B01FC0;
extern Ovl09196VecObj D_01B01FF0;
extern Ovl09196Node D_01B02020;
extern Ovl09196VecObj D_01B02420;
extern Ovl09196VecObj D_01B02450;
extern Ovl09196VecObj D_01B02480;
extern Ovl09196Node D_01B024B0;
extern u8 D_01B02600[];
extern Ovl09196VecObj D_01B02660;
extern Ovl09196VecObj D_01B02690;
extern Ovl09196VecObj D_01B026C0;
extern Ovl09196Node D_01B026F0;
extern u8 D_01B02C50[];
extern u8 D_01B032C0[];
extern HeapMgr D_01B196F0;
extern HeapCfg *D_01B1971C;
extern u8 D_01C4B540[];
extern u8 D_01D4B540[];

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
void func_01B079D0(void *);
void anima_summon_scene_start(void *);
void func_01B0C9E8(void *);
void func_01B11270(void *);
void EgoBonePos_init(void *);
void func_01B12258(void *);
void func_01B13678(void *);
void func_01B14AC8(void *);
void EgoTaskTag_init(void *);

#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
#define DEF_CALL4(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d) { void *m[4]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; name(m); }
#define DEF_CALL6(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d, void *e, void *f) { void *m[6]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; m[4] = e; m[5] = f; name(m); }

DEF_CALL1(EgoTaskTag_init)
DEF_CALL2(func_01B0C9E8)
DEF_CALL2(func_01B11270)
DEF_CALL4(EgoBonePos_init)
DEF_CALL4(func_01B12258)
DEF_CALL2(func_01B13678)

static __inline__ void call_func_01B14AC8_a(void *a, void *b, void *c, void *d, void *e, void *f)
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
    func_01B14AC8(m);
}

DEF_CALL6(func_01B14AC8)

s32 anima_summon_init(void)
{
    float f38;

    ego_targets_init_battle();
    D_01B0004C = D_01D4B540;
    op_oef2_set2(D_01B00730);
    op_oef2_set2(D_01B00734);
    D_01B1971C = P8ParticleConfig(D_01B00730, 0);
    _pppInitData(D_01B1971C, &D_01B00050);
    pppInitEnv(&D_01B196F0, D_01B1971C, D_01C4B540, 0x100000);
    op_oef2_tex_clut_cue_multi(D_01B00730, 0, 0xB, 2);
    op_oef2_sound_cue_multi(D_01B00734, 0, 0x3E8, 2);
    op_oef2_stream_cue(op_oef2_a_get(D_01B00734, 6, 6), 0, 2);
    op_oef2_stream_cue(op_oef2_a_get(D_01B00734, 6, 7), 1, 2);

    call_EgoTaskTag_init(D_01B00B00);
    call_EgoTaskTag_init(D_01B00B18);

    call_func_01B0C9E8(&D_01B00B30, 0);
    D_01B00B30.b1B = 1;
    call_func_01B0C9E8(&D_01B00B50, 0);
    D_01B00B50.b1B = 1;
    call_func_01B0C9E8(D_01B00B70, 0);
    call_func_01B0C9E8(D_01B00B90, 0);

    MsGetChrBtlPos(D_01B00740, D_01B00BC0.f);
    D_01B00BC0.f[3] = 1.0f;

    call_func_01B11270(&D_01B00DE0, &D_01B00B30);
    sceVu0CopyVector(D_01B00DE0.v20_09196_01b09888.f, &D_01B00BC0);
    D_01B00DE0.v20_09196_01b09888.f[1] -= 600.0f;

    call_func_01B11270(&D_01B00E10, &D_01B00B30);
    sceVu0CopyVector(D_01B00E10.v20_09196_01b09888.f, &D_01B00BC0);

    call_func_01B14AC8_a(D_01B00E40, &D_01B00B30, D_01B008F0, &D_01B00E10, D_01B008C0, D_01B00890);

    D_01B02410 = MsGetChrHandle(D_01B00740);

    call_func_01B11270(&D_01B02450, &D_01B00B30);
    D_01B02450.v20_09196_01b09888.q = D_01B00BC0.q;

    call_func_01B11270(&D_01B02420, &D_01B00B30);
    MsGetChrScale(D_01B00740, D_01B02420.v20_09196_01b09888.f);
    D_01B02420.v20_09196_01b09888.f[3] = 0.001f;

    call_func_01B13678(&D_01B02480, &D_01B00B30);
    D_01B02480.v20_09196_01b09888.w[0] = 0;
    MsGetChrDir(D_01B00740, &f38);
    D_01B02480.v20_09196_01b09888.w[2] = 0;
    D_01B02480.v20_09196_01b09888.w[1] = (s32)((4.712389f - f38) * 32768.0f / 3.1415927f);

    call_func_01B14AC8(&D_01B024B0, &D_01B00B30, D_01B008F0, &D_01B02450, &D_01B02480, &D_01B02420);
    D_01B024B0.b14C = 1;

    call_EgoBonePos_init(D_01B02600, &D_01B00B30, D_01B02410, (void *)0x6B);

    call_func_01B13678(&D_01B01CD0, &D_01B00B30);
    {
        s32 x = D_01B02480.v20_09196_01b09888.w[0];
        s32 y = D_01B02480.v20_09196_01b09888.w[1];
        s32 z = D_01B02480.v20_09196_01b09888.w[2];
        D_01B01CD0.v20_09196_01b09888.w[0] = x;
        D_01B01CD0.v20_09196_01b09888.w[1] = y;
        D_01B01CD0.v20_09196_01b09888.w[2] = z;
    }
    call_func_01B14AC8(D_01B01D60, &D_01B00B30, D_01B008F0, &D_01B00E10, &D_01B01CD0, D_01B00890);

    D_01B02650 = MsGetChrHandle(D_01B00750);
    call_func_01B11270(&D_01B02690, &D_01B00B30);
    D_01B02690.v20_09196_01b09888.f[3] = 1.0f;
    D_01B02690.v20_09196_01b09888.w[0] = 0;
    D_01B02690.v20_09196_01b09888.w[1] = 0;
    D_01B02690.v20_09196_01b09888.w[2] = 0;

    call_func_01B11270(&D_01B02660, &D_01B00B30);
    MsGetChrScale(D_01B00750, D_01B02660.v20_09196_01b09888.f);
    D_01B02660.v20_09196_01b09888.f[3] = 0.001f;

    call_func_01B13678(&D_01B026C0, &D_01B00B30);
    D_01B026C0.v20_09196_01b09888.w[0] = 0;
    D_01B026C0.v20_09196_01b09888.w[1] = 0;
    D_01B026C0.v20_09196_01b09888.w[2] = 0;

    call_func_01B14AC8(&D_01B026F0, &D_01B00B30, D_01B01D60, &D_01B02690, &D_01B026C0, &D_01B02660);
    D_01B026F0.b14C = 1;

    ChN_ReadSystemMGRPstart(0x300F, 1);
    Ch_DataRead(0x300F);

    call_func_01B13678(&D_01B01FF0, &D_01B00B30);
    D_01B01FF0.v20_09196_01b09888.w[0] = 0;
    D_01B01FF0.v20_09196_01b09888.w[1] = 0;
    D_01B01FF0.v20_09196_01b09888.w[2] = 0;

    call_func_01B11270(&D_01B01FC0, &D_01B00B30);
    sceVu0CopyVector(D_01B01FC0.v20_09196_01b09888.f, D_01B02420.v20_09196_01b09888.f);
    D_01B01FC0.v20_09196_01b09888.f[3] *= 4.0f;

    call_func_01B11270(&D_01B01F90, &D_01B00B30);
    D_01B01F90.v20_09196_01b09888.w[0] = 0;
    D_01B01F90.v20_09196_01b09888.w[2] = 0;
    D_01B01F90.v20_09196_01b09888.f[1] = D_01B02420.v20_09196_01b09888.f[1] * -350.0f;
    D_01B01F90.v20_09196_01b09888.w[3] = 0;

    call_func_01B12258(D_01B01F50, &D_01B00B30, &D_01B01F90, &D_01B00DE0);

    call_func_01B14AC8(&D_01B02020, &D_01B00B30, D_01B008F0, D_01B01F50, &D_01B01FF0, &D_01B01FC0);
    D_01B02020.b14C = 1;

    ChN_ReadSystemMGRPstart(0x3010, 1);
    Ch_DataRead(0x3010);
    MsBattleSpecialCameraPause(1);
    Sg_AccSetClear(1, 0, 0, 0);
    anima_summon_scene_start(D_01B032C0);
    func_01B079D0(D_01B02C50);
    return 0;
}
