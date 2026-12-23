#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct Ovl09086FlagObj {
    u8 pad00[0x1B];
    u8 b1B;
} Ovl09086FlagObj;

typedef struct Ovl09086VecObj {
    u8 pad00[0x20];
    union {
        float f[4];
        s32 w[4];
        u_long128 q;
    } v20_09086_01b07e68;
} Ovl09086VecObj;

typedef struct Ovl09086Node_09086_01b07e68 {
    u8 pad00[0x14C];
    u8 b14C;
} Ovl09086Node_09086_01b07e68;

typedef struct Ovl09086Actor {
    u8 pad00[0x58];
    void *p58;
} Ovl09086Actor;

typedef struct MsgBB48_09086_01b07e68 {
    void *a;
    void *b;
    s32 c;
    u8 d;
    u8 pad[3];
} MsgBB48_09086_01b07e68;

extern void *D_01B0004C;
extern T6_PrOps D_01B00050;
extern struct Oef2Hdr *D_01B00730;
extern struct Oef2Hdr *D_01B00734;
extern Ovl09086FlagObj D_01B00B20;
extern union {
    float f[4];
    u_long128 q;
} D_01B00B60;
extern Ovl09086VecObj D_01B00D80;
extern Ovl09086VecObj D_01B00DB0;
extern Ovl09086VecObj D_01B01C70;
extern u8 D_01B01D00[];
extern Ovl09086VecObj D_01B01F30;
extern Ovl09086VecObj D_01B01F60;
extern Ovl09086VecObj D_01B01F90;
extern Ovl09086Node_09086_01b07e68 D_01B01FC0;
extern Ovl09086VecObj D_01B02110;
extern Ovl09086VecObj D_01B02140;
extern Ovl09086VecObj D_01B02170;
extern Ovl09086Node_09086_01b07e68 D_01B021A0;
extern Ovl09086Actor D_01B02440;
extern u8 D_01B027A0[];
extern u8 D_01B05330[];
extern HeapMgr D_01B17380;
extern HeapCfg *D_01B173AC;
extern u8 D_01C1E680[];
extern u8 D_01D1E680[];

struct Oef2Hdr;

void ego_targets_init_simple(void);
void anima_summon_event_camera_start(void *);
void anima_summon_event_scene_start(void *);
void func_01B0AD18(void *);
void func_01B0B250(void *);
void func_01B0B330(void *);
int func_01B0B790(void *);
void func_01B0BAD8(void *);
void func_01B0BB48(void *);
void func_01B0F5A0(void *);
void EgoBonePos_init(void *);
void func_01B10588(void *);
void func_01B11310(void *);
void func_01B12760(void *);
void EgoTaskTag_init(void *);

#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
#define DEF_CALL4(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d) { void *m[4]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; name(m); }
#define DEF_CALL6(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d, void *e, void *f) { void *m[6]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; m[4] = e; m[5] = f; name(m); }

DEF_CALL1(EgoTaskTag_init)
DEF_CALL2(func_01B0AD18)
DEF_CALL2(func_01B0B250)
DEF_CALL2(func_01B0B330)
DEF_CALL2(func_01B0B790)
DEF_CALL2(func_01B0BAD8)
DEF_CALL2(func_01B0F5A0)
DEF_CALL4(EgoBonePos_init)
DEF_CALL4(func_01B10588)
DEF_CALL2(func_01B11310)
DEF_CALL6(func_01B12760)
static __inline__ void call_func_01B12760_a(void *a, void *b, void *c, void *d, void *e, void *f, float *pf)
{
    void *m[6];
    m[0] = a;
    *pf = 1.0f;
    m[1] = b;
    m[2] = c;
    m[3] = d;
    m[4] = e;
    m[5] = f;
    func_01B12760(m);
}

static __inline__ void call_func_01B0BB48(void *a, void *b, s32 c, u8 d)
{
    MsgBB48_09086_01b07e68 m;
    m.c = c;
    m.a = a;
    m.b = b;
    m.d = d;
    func_01B0BB48(&m);
}

s32 anima_summon_event_init(void)
{
    ego_targets_init_simple();
    D_01B0004C = D_01D1E680;
    op_oef2_set2(D_01B00730);
    op_oef2_set2(D_01B00734);
    D_01B173AC = P8ParticleConfig(D_01B00730, 0);
    _pppInitData(D_01B173AC, &D_01B00050);
    pppInitEnv(&D_01B17380, D_01B173AC, D_01C1E680, 0x100000);
    op_oef2_tex_clut_cue_multi(D_01B00730, 0, 0xB, 2);
    op_oef2_sound_cue_multi(D_01B00734, 0, 0x3E8, 2);

    {
        void *v1 = D_01B00B00;
        call_EgoTaskTag_init(v1);
    }

    call_func_01B0AD18(&D_01B00B20, 0);
    D_01B00B20.b1B = 1;
    call_func_01B0AD18(D_01B00B40, 0);

    call_func_01B0BB48(&D_01B02440, &D_01B00B20, 0x14, 1);
    call_func_01B0B790(&D_01B02440, &D_01B00B60);
    D_01B00B60.f[3] = 1.0f;

    call_func_01B0F5A0(&D_01B00D80, &D_01B00B20);
    sceVu0CopyVector(D_01B00D80.v20_09086_01b07e68.f, &D_01B00B60);
    D_01B00D80.v20_09086_01b07e68.f[1] -= 600.0f;

    call_func_01B0F5A0(&D_01B00DB0, &D_01B00B20);
    call_func_01B0B790(&D_01B02440, D_01B00DB0.v20_09086_01b07e68.f);
    call_func_01B12760_a(D_01B00DE0, &D_01B00B20, D_01B008F0, &D_01B00DB0, D_01B008C0, D_01B00890, &D_01B00DB0.v20_09086_01b07e68.f[3]);

    call_func_01B0B330(&D_01B02440, 0);

    call_func_01B0F5A0(&D_01B02140, &D_01B00B20);
    D_01B02140.v20_09086_01b07e68.q = D_01B00B60.q;

    call_func_01B0F5A0(&D_01B02110, &D_01B00B20);
    call_func_01B0B250(&D_01B02440, D_01B02110.v20_09086_01b07e68.f);

    call_func_01B11310(&D_01B02170, &D_01B00B20);
    call_func_01B0BAD8(&D_01B02440, D_01B02170.v20_09086_01b07e68.f);

    call_func_01B12760(&D_01B021A0, &D_01B00B20, D_01B008F0, &D_01B02140, &D_01B02170, &D_01B02110);
    D_01B021A0.b14C = 1;

    call_EgoBonePos_init(D_01B022F0, &D_01B00B20, D_01B02440.p58, (void *)0x6B);

    call_func_01B11310(&D_01B01C70, &D_01B00B20);
    D_01B01C70.v20_09086_01b07e68.w[0] = D_01B02170.v20_09086_01b07e68.w[0];
    D_01B01C70.v20_09086_01b07e68.w[1] = D_01B02170.v20_09086_01b07e68.w[1];
    D_01B01C70.v20_09086_01b07e68.w[2] = D_01B02170.v20_09086_01b07e68.w[2];

    call_func_01B12760(D_01B01D00, &D_01B00B20, D_01B008F0, &D_01B00DB0, &D_01B01C70, D_01B00890);

    call_func_01B11310(&D_01B01F90, &D_01B00B20);
    D_01B01F90.v20_09086_01b07e68.w[0] = 0;
    D_01B01F90.v20_09086_01b07e68.w[1] = 0;
    D_01B01F90.v20_09086_01b07e68.w[2] = 0;

    call_func_01B0F5A0(&D_01B01F60, &D_01B00B20);
    sceVu0CopyVector(D_01B01F60.v20_09086_01b07e68.f, D_01B02110.v20_09086_01b07e68.f);

    call_func_01B0F5A0(&D_01B01F30, &D_01B00B20);
    D_01B01F30.v20_09086_01b07e68.w[0] = 0;
    D_01B01F30.v20_09086_01b07e68.w[2] = 0;
    D_01B01F30.v20_09086_01b07e68.f[1] = D_01B02110.v20_09086_01b07e68.f[1] * -350.0f;
    D_01B01F30.v20_09086_01b07e68.w[3] = 0;

    call_func_01B10588(D_01B01EF0, &D_01B00B20, &D_01B01F30, &D_01B00D80);

    call_func_01B12760(&D_01B01FC0, &D_01B00B20, D_01B008F0, D_01B01EF0, &D_01B01F90, &D_01B01F60);
    D_01B01FC0.b14C = 1;

    anima_summon_event_camera_start(D_01B05330);
    anima_summon_event_scene_start(D_01B027A0);
    return 0;
}
