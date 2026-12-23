#include "p8_particle_setup.h"
#include "effect.h"
#include "particle_runtime.h"
#include "particle_scene_410.h"

#include "ovl_resident.h"
typedef struct {
    void *p00;
    void *p04;
    s32 w08;
    u8 b0C;
    u8 pad[3];
} Msg4078;

extern void *D_01B0004C;
extern T6_PrOps D_01B00050;
extern s32 D_01B00418;
extern u8 D_01B00428;
extern u8 D_01B005D0[];
extern u8 D_01B007E0[];
extern u8 D_01B007F8[];
extern u8 D_01B00818[];
extern u8 D_01B00840[];
extern u8 D_01B00880[];
extern u8 D_01B008C0[];
extern u8 D_01B00910[];
extern u8 D_01B00A90[];
extern u8 D_01B00AD0[];
extern u8 D_01B00B20[];
extern u8 D_01B00CA0[];
extern HeapMgr D_01B0F778;
extern HeapCfg *D_01B0F7A4;
extern u8 D_01B73C20[];
extern u8 D_01C73C20[];

extern int MsSetChrRot(s32, float);
struct Oef2Hdr;

extern void ego_targets_init_battle(void);
extern void func_01B01EF8(void);
extern void func_01B025C0(void);
extern void ego_effect_start_task_clear_frame(void);
extern void func_01B03248(void *);
extern void func_01B03DA0(void *);
extern void func_01B04078(void *);
extern void func_01B06E18(void *);
extern void func_01B072E8(void *);
extern void func_01B07990(void *);
extern void EgoChrAng_init(void *);
extern void func_01B0AB38(void *);
extern void EgoTaskTag_init(void *);
extern float ego_vec_angle_xz(float *);

int ronso_seed_cannon_init(void)
{
    /* DEBT(REG): keep the overlay base in s7 across resource lookups. */
    register ParticleScene410 *scene __asm__("$23") = (ParticleScene410 *)0x01B00000;
    union {
        void *p[6];
        Msg4078 m4078;
        float v0[4];
        struct {
            u32 pad[4];
            union {
                void *p[6];
                float v1[4];
            } u10;
        } s10;
        struct {
            u32 pad[8];
            void *p[2];
        } s20;
        struct {
            u32 pad[12];
            void *p[1];
        } s30;
    } u;
    u8 *ca0;

    ego_targets_init_battle();

    D_01B0004C = D_01C73C20;

    u.s30.p[0] = D_01B007E0;
    EgoTaskTag_init(u.s30.p);

    u.p[0] = D_01B007F8;
    u.p[1] = 0;
    func_01B03248(&u);

    D_01B007F8[0x1B] = 1;

    u.p[0] = D_01B00818;
    u.p[1] = 0;
    func_01B03248(&u);

    ca0 = D_01B00CA0;
    u.m4078.p00 = ca0;
    u.m4078.p04 = D_01B007F8;
    u.m4078.w08 = D_01B00418;
    u.m4078.b0C = 0;
    func_01B04078(&u);

    ca0 += 0xA0;
    u.m4078.p00 = ca0;
    u.m4078.p04 = D_01B007F8;
    u.m4078.w08 = D_01B00428;
    u.m4078.b0C = 0;
    func_01B04078(&u);

    u.p[0] = D_01B00840;
    u.p[1] = D_01B007F8;
    func_01B072E8(&u);

    u.p[0] = D_01B00880;
    u.p[1] = D_01B007F8;
    EgoChrAng_init(&u);

    u.p[0] = D_01B008C0;
    u.p[1] = D_01B007F8;
    func_01B07990(&u);

    D_01B00840[0x30] = (u8)D_01B00418;
    D_01B00880[0x34] = (u8)D_01B00418;
    D_01B008C0[0x40] = (u8)D_01B00418;

    {
        void **p1 = u.s10.u10.p;
        p1[0] = D_01B00910;
        p1[1] = D_01B007F8;
        p1[2] = D_01B005D0;
        p1[3] = D_01B00840;
        p1[4] = D_01B00880;
        p1[5] = D_01B008C0;
        func_01B0AB38(p1);
    }

    u.p[0] = &D_01B00A60;
    u.p[1] = D_01B007F8;
    func_01B06E18(&u);

    u.p[0] = ca0;
    u.p[1] = D_01B00A60.value.f;
    func_01B03DA0(&u);

    D_01B00A60.value.f[3] = 1.0f;

    u.p[0] = D_01B00A90;
    u.p[1] = D_01B007F8;
    EgoChrAng_init(&u);

    u.p[0] = D_01B00AD0;
    u.p[1] = D_01B007F8;
    func_01B07990(&u);

    D_01B00A90[0x34] = D_01B00428;
    D_01B00AD0[0x40] = D_01B00428;

    u.p[0] = D_01B00B20;
    u.p[1] = D_01B007F8;
    u.p[2] = D_01B005D0;
    u.p[3] = &D_01B00A60;
    u.p[4] = D_01B00A90;
    u.p[5] = D_01B00AD0;
    func_01B0AB38(&u);

    MsGetChrPos(D_01B00418, u.v0);
    MsGetChrPos(D_01B00428, u.s10.u10.v1);
    sceVu0SubVector(u.v0, u.s10.u10.v1, u.v0);
    MsSetChrRot(D_01B00418, ego_vec_angle_xz(u.v0));

    {
        void **p2 = u.s20.p;
        VectorNode *c70 = &D_01B00C70;
        p2[1] = D_01B007F8;
        p2[0] = c70;
        func_01B06E18(p2);

        *(c70->value.f + 0) = 1.0f;
        *(c70->value.f + 1) = 1.0f;
        *(c70->value.f + 2) = 1.0f;
        *(c70->value.f + 3) = 2.0f;
    }

    op_oef2_set2(scene->resource);
    D_01B0F7A4 = P8ParticleConfig(scene->resource, 0);
    _pppInitData(D_01B0F7A4, &D_01B00050);
    pppInitEnv(&D_01B0F778, D_01B0F7A4, D_01B73C20, 0x100000);
    op_oef2_tex_clut_cue_multi(scene->resource, 0, 1000, 2);
    op_oef2_sound_cue_multi(scene->resource, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(scene->resource, 6, 2), 0, 2);
    func_01B01EF8();
    func_01B025C0();
    ego_effect_start_task_clear_frame();
    return 0;
}
