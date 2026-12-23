#include "p8_particle_setup.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
typedef struct PPool_09521_main2 {
    u8 data[0x70];
} PPool_09521_main2;

typedef struct PBuf {
    u8 data[0xBB80];
} PBuf;

typedef struct RenderCfg {
    union {
        struct {
            u16 h00;
            u16 h02;
            u32 w04;
        } s;
        u8 raw[0x30];
    } u;
} RenderCfg;

extern T6_PrOps D_01B00040[];
extern u8 D_01B00428[];
extern u8 D_01B00440[];
extern u8 D_01B00470[];
extern u8 D_01B004A0[];
extern u8 D_01B004D0[];
extern void *D_01B004F4;
extern void *D_01B004F8;
extern void *D_01B004FC;
extern int D_01B00504;
extern void *D_01B00508;
extern HeapCfg *D_01B0050C;
extern HeapMgr D_01B00510;
extern void *D_01B009C0;
extern RenderCfg D_01B009D0;
extern PBuf D_01B00A00[2];

extern PPool_09521_main2 D_01B18100[2];
extern struct Chr *D_01B181E0;
extern struct Chr *D_01B181E4;
extern u8 D_01B181F0[];
extern u8 D_01B18300[];
extern u8 D_01B18410[];
extern u8 D_01B18520[];
extern u8 D_01B18630[];

extern char D_01B1B0D8[];
extern char D_01B1B0E8[];
extern char D_01B1B0F8[];
extern u8 D_01B1B260[];
extern u8 D_01B5E7D0[];

void besaid_splash_spawn_ball_spray(void *, void *, float *);
int func_01B1A348(char *, ...);
void func_01B1A378(char *);
void anim_particle_pool_init(void *, void *, int);
void anim_particle_pool_set_forces(void *, int, float, float);
void timed_effect_ring_init(void *, void *, int);
struct Chr;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
struct Chr *AtelGetCharHandleFromBindPC2(int id);

int besaid_splash_emit_ball_spray(void)
{
    float v[4];
    int i;

    Ch_ElemGetPos(D_01B181E4, 0, 0, (struct Vec4 *)v);
    for (i = 0; i < 83; i++) {
        besaid_splash_spawn_ball_spray(&D_01B18100[1], D_01B009C0, v);
    }
    return 1;
}

int besaid_splash_effect_init(int a0)
{
    u8 *mem = D_01B5E7D0;
    int i;

    D_01B004F4 = mem;
    D_01B004F8 = mem + 0x80000;
    D_01B004FC = (u8 *)D_01B004F8 + 0x80000;
    func_01B1A348(D_01B1B0D8);
    D_01B00504 = a0;
    D_01B00508 = D_01B1B260;
    op_oef2_set2(D_01B1B260);
    op_oef2_tex_clut_cue_multi(D_01B00508, 0, 1000, 0x2000);
    D_01B0050C = P8ParticleConfig(D_01B00508, 0);
    _pppInitData(D_01B0050C, D_01B00040);
    pppInitEnv(&D_01B00510, D_01B0050C, D_01B004F4, 0x80000);
    BindParticleResources(&D_01B00510, D_01B0050C);
    timed_effect_ring_init(D_01B181F0, D_01B00428, 1);
    timed_effect_ring_init(D_01B18300, D_01B00440, 2);
    timed_effect_ring_init(D_01B18410, D_01B00470, 2);
    timed_effect_ring_init(D_01B18520, D_01B004A0, 2);
    timed_effect_ring_init(D_01B18630, D_01B004D0, 1);
    D_01B181E0 = AtelGetCharHandleFromBindPC2(0);
    if (D_01B181E0 == 0) {
        func_01B1A378(D_01B1B0E8);
    }
    D_01B181E4 = AtelGetCharHandleFromBindPC2(0x14);
    if (D_01B181E4 == 0) {
        func_01B1A378(D_01B1B0F8);
    }
    D_01B009C0 = op_oef2_a_get(D_01B00508, 4, 0);
    func_002EF0D0(&D_01B009D0, 0, 0x30);
    D_01B009D0.u.s.h02 = 0x80;
    D_01B009D0.u.s.w04 = 0x80808080;
    for (i = 0; i < 2; i++) {
        anim_particle_pool_init(&D_01B18100[i], &D_01B00A00[i], 0xFA);
        anim_particle_pool_set_forces(&D_01B18100[i], 0, 0.1f, 0.0f);
    }
    anim_particle_pool_set_forces(&D_01B18100[1], 0, 0.0f, 0.0f);
    return 1;
}
