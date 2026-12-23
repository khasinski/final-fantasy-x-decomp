#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
extern void *D_01B0004C;
extern struct Oef2Hdr *D_01B00960;
extern s32 D_01B00B84;
extern T6_PrOps D_01B00050;
extern u8 D_01B009C0[];
extern u8 D_01B00B20[];
extern u8 D_01B00F40[];
extern u8 D_01B00F58[];
extern u8 D_01B00F70[];
extern u8 D_01B00F90[];
extern u8 D_01B00FB0[];
extern u8 D_01B00FD0[];
extern u8 D_01B0ACA8[];
extern u8 D_01B0ACF0[];
extern u8 ego_random_debris_particle_step[];
extern HeapMgr D_01B1A040;
extern HeapCfg *D_01B1A06C;
extern u8 D_01B1A070[];
extern void *D_01B1B0C0;
extern u8 D_01C072E0[];
extern u8 D_01D072E0[];

extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void func_01B0EC00(void *);
struct Oef2Hdr;
extern int MsSetChrVisibleAppear(s32, s32);
extern void ego_effect_start_task_reset_frame(void *);
extern void aerospark_uw_camera_start(void *);

typedef struct {
    void *p0;
    void *p4;
} Msg2_09641_cdb8;

s32 aerospark_uw_init(void) {
    Msg2_09641_cdb8 msg;
    void *sp10;
    void *sp14;
    s32 i;
    u8 *p;

    ego_targets_init_battle();
    D_01B1B0C0 = D_01D072E0;
    D_01B0004C = D_01D072E0 + 0x5190;

    sp10 = D_01B00F40;
    EgoTaskTag_init(&sp10);
    sp14 = D_01B00F58;
    EgoTaskTag_init(&sp14);

    msg.p0 = D_01B00F70;
    msg.p4 = 0;
    func_01B0EC00(&msg);
    D_01B00F70[0x1B] = 1;

    msg.p0 = D_01B00F90;
    msg.p4 = 0;
    func_01B0EC00(&msg);
    D_01B00F90[0x1B] = 1;

    msg.p0 = D_01B00FB0;
    msg.p4 = 0;
    func_01B0EC00(&msg);

    msg.p0 = D_01B00FD0;
    msg.p4 = 0;
    func_01B0EC00(&msg);

    op_oef2_set2(D_01B00960);
    D_01B1A06C = P8ParticleConfig(D_01B00960, 0);
    _pppInitData(D_01B1A06C, &D_01B00050);
    pppInitEnv(&D_01B1A040, D_01B1A06C, D_01C072E0, 0x100000);

    for (i = 0x56; i >= 0; i--) {
        void **tbl = (void **)D_01B009C0;
        D_01B1A070[i * 0x30 + 0x22] = 0;
        tbl[D_01B00B20[i]] = ego_random_debris_particle_step;
    }

    op_oef2_tex_clut_cue_multi(D_01B00960, 0, 9, 2);
    op_oef2_sound_cue_multi(D_01B00960, 0, 0x3E8, 2);
    op_oef2_stream_cue(op_oef2_a_get(D_01B00960, 6, 2), 0, 2);
    MsSetChrVisibleAppear(D_01B00B84, 1);
    MsSetChrVisible(D_01B00B84, 0);
    ego_effect_start_task_reset_frame(D_01B0ACF0);
    aerospark_uw_camera_start(D_01B0ACA8);

    return 0;
}
