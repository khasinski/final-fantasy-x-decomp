#include "particle_runtime.h"
#include "oef_overlay.h"
#include "ffx/op_timed.h"
#include "externs.h"

typedef struct BattleActorSlot {
    int id;            /* 0x00 */
    u8 pad04[0x3C];
    float pos1[4];     /* 0x40 */
    u8 pad50[0x80];
} BattleActorSlot;             /* 0xD0 */

extern int D_01B0B400;
extern void *D_01B0C0E4;
extern void *D_01B0C0E8;
extern void *D_01B0C0EC;
extern void *D_01B0C0F0;
extern void *D_01B0C0F4;
extern void *D_01B0C0F8;
extern void *D_01B0C0FC;
extern void *D_01B0C100;
extern void *D_01B0C104;
extern void *D_01B0C108;
extern void *D_01B0C10C;
extern void *D_01B0C110;
extern void *D_01B0C114;
extern void *D_01B0C118;
extern Slot80 D_01B0C120;
extern Slot80 D_01B0C1A0;
extern Slot80 D_01B0C220;
extern Slot80 D_01B0C2A0[3];
extern Slot80 D_01B0C420;
extern Slot80 D_01B0C4A0;
extern Slot80 D_01B0C520;
extern Slot80 D_01B0C5A0;
extern Slot80 D_01B0C620;
extern Slot80 D_01B0C6A0[3];
extern Slot80 D_01B0C820;
extern Slot80 D_01B0C8A0;
extern Slot80 D_01B0C920;
extern Slot80 D_01B0C9A0;
extern s16 D_01B0CADC;
extern s16 D_01B0CADE;
extern s16 D_01B0CAE0;
extern s16 D_01B0CAE2;
extern s16 D_01B0CAE4;
extern s16 D_01B0CAE6;
extern s16 D_01B0CAE8;
extern s16 D_01B0CAEA;
extern s16 D_01B0CAEC;
extern s16 D_01B0CAEE;
extern s16 D_01B0CAF0;
extern s16 D_01B0CAF2;
extern s16 D_01B0CAF4;
extern s16 D_01B0CAF6;
extern s16 D_01B0CAF8;
extern s16 D_01B0CAFA;
extern s16 D_01B0CAFC;
extern s16 D_01B0CAFE;
extern s16 D_01B0CB00;
extern s16 D_01B0CB02;
extern s16 D_01B0CB04;
extern s16 D_01B0CB06;
extern s16 D_01B0CB08;
extern s16 D_01B0CB0A;
extern s16 D_01B0CB0E;
extern s16 D_01B0CB10;
extern s16 D_01B0CB12;
extern s16 D_01B0CB14;
extern s16 D_01B0CB1C;
extern s16 D_01B0CB1E;
extern s16 D_01B0CB20;
extern s16 D_01B0CB22;
extern float D_01B0CB30[4];
extern float D_01B0CB40[16];
extern int D_01B0CB80;
extern int D_01B0CB84;
extern s32 D_01B0CB8C;
extern BattleActorSlot D_01B0CBA0[3];
extern BattleActorSlot D_01B0CE10[8];
extern BattleActorSlot D_01B0D490[8];
extern BattleActorSlot D_01B0EDC0;
extern u8 D_01BE9720[];
extern u8 D_01C07760[];

int MsGetRamChrMonster(int);
float MsGetChrGround(int);
void sceVu0CopyVector(void *, void *);
int MsGetSummonerNum(int);
u8 *MsGetBattleList(int, int *);
int MsGetDamageInfo(int a, int b, int *outA, int *outB, int *outC);
void scene_actor_init_from_chr(BattleActorSlot *);
int scene_actor_find_by_id(BattleActorSlot *, int, int);
void scene_cue_dual_oef2_textures(void);
void effect_camera_init_prio8(int);
void effect_camera_set_active(int);
void scene_slot80_pool_clear(void);
void scene_curve_pool_init(void);
void scene_slot64_pool_clear(void);
void scene_after_ot3d_draw_pools(void *arg0, void *arg1);

int delta_attack_formation_init(int eff_id)
{
    int cnt;
    int i;
    u8 *tlist;
    u8 *blist;

    D_01B0B400 = eff_id;
    D_01B0CAD0 = 0;
    D_01B0CBA0[0].id = MsGetEff2Chr(eff_id);
    if (MsGetRamChrMonster(D_01B0CBA0[0].id) == 0) {
        D_01B0CBA0[1].id = D_01B0CBA0[0].id + 1;
        D_01B0CBA0[2].id = D_01B0CBA0[0].id + 2;
    } else {
        D_01B0CBA0[1].id = D_01B0CBA0[0].id - 1;
        D_01B0CBA0[2].id = D_01B0CBA0[0].id - 2;
    }
    for (i = 0; i < 3; i++) {
        BattleActorSlot *p = &D_01B0CBA0[i];
        scene_actor_init_from_chr(p);
        D_01B0CB30[0] += p->pos1[0];
        D_01B0CB30[2] += p->pos1[2];
    }
    D_01B0CB30[0] /= 3.0f;
    D_01B0CB30[2] /= 3.0f;
    D_01B0CB30[1] = MsGetChrGround(D_01B0CBA0[0].id);
    D_01B0CB30[3] = 1.0f;
    sceVu0CopyVector(D_01B0CB40, D_01B0CB30);

    tlist = MsGetTargetList(D_01B0B400, &D_01B0CB80);
    for (i = 0; i < D_01B0CB80; i++) {
        D_01B0CE10[i].id = tlist[i];
        scene_actor_init_from_chr(&D_01B0CE10[i]);
    }
    if (MsGetRamChrMonster(D_01B0CBA0[0].id) == 0) {
        D_01B0EDC0.id = MsGetSummonerNum(D_01B0CBA0[0].id);
    } else {
        D_01B0EDC0.id = 255;
    }
    scene_actor_init_from_chr(&D_01B0EDC0);

    blist = MsGetBattleList(16, &cnt);
    D_01B0CB84 = 0;
    for (i = 0; i < cnt; i++) {
        u8 id = blist[i];
        if (!scene_actor_find_by_id(D_01B0CBA0, 3, id) &&
            !scene_actor_find_by_id(D_01B0CE10, D_01B0CB80, id) &&
            !scene_actor_find_by_id(&D_01B0EDC0, 1, id)) {
            BattleActorSlot *q = &D_01B0D490[D_01B0CB84++];
            q->id = id;
            scene_actor_init_from_chr(q);
        }
    }
    scene_cue_dual_oef2_textures();
    D_01B0C114 = D_01C07760;
    op_oef2_set2(D_01C07760);
    D_01B0C118 = D_01BE9720;
    op_oef2_set2(D_01BE9720);
    D_01B0C0E4 = op_oef2_a_get(D_01B0C118, 6, 0);
    D_01B0C0E8 = op_oef2_a_get(D_01B0C118, 6, 1);
    D_01B0C0EC = op_oef2_a_get(D_01B0C118, 6, 2);
    D_01B0C0F0 = op_oef2_a_get(D_01B0C118, 6, 3);
    D_01B0C0F4 = op_oef2_a_get(D_01B0C118, 6, 4);
    D_01B0C0F8 = op_oef2_a_get(D_01B0C118, 6, 5);
    D_01B0C0FC = op_oef2_a_get(D_01B0C118, 6, 6);
    D_01B0C100 = op_oef2_a_get(D_01B0C118, 6, 7);
    D_01B0C104 = op_oef2_a_get(D_01B0C118, 6, 8);
    D_01B0C108 = op_oef2_a_get(D_01B0C118, 6, 9);
    D_01B0C10C = op_oef2_a_get(D_01B0C118, 6, 10);
    op_oef2_sound_cue_multi(D_01B0C118, 0, 10, 256);
    D_01B0C110 = op_oef2_a_get(D_01B0C118, 5, 1);

    D_01B0CADC = D_01B0CADE = D_01B0CAE0 = D_01B0CAE2 =
    D_01B0CAE4 = D_01B0CAE6 = D_01B0CAE8 = D_01B0CAEA =
    D_01B0CAEC = D_01B0CAEE = D_01B0CAF0 = D_01B0CAF2 =
    D_01B0CAF4 = D_01B0CAF6 = D_01B0CAF8 = D_01B0CAFA =
    D_01B0CAFC = D_01B0CAFE = D_01B0CB00 = D_01B0CB02 =
    D_01B0CB04 = D_01B0CB06 = D_01B0CB08 = D_01B0CB0A =
    D_01B0CB0C = D_01B0CB0E = D_01B0CB10 = D_01B0CB12 =
    D_01B0CB14 = D_01B0CB16 = D_01B0CB18 = D_01B0CB1A =
    D_01B0CB1C = 0;
    D_01B0CB1E = 0x7FFF;
    MsGetDamageInfo(D_01B0B400, D_01B0CE10[0].id, 0, 0, 0);
    {
        int n = D_01B0CB80;
        D_01B0CB20 = n * 5;
        D_01B0CB22 = 0;
    }

    D_01B0C120.slotIndex = D_01B0C1A0.slotIndex = D_01B0C220.slotIndex =
    D_01B0C2A0[0].slotIndex = D_01B0C2A0[1].slotIndex = D_01B0C2A0[2].slotIndex =
    D_01B0C420.slotIndex = D_01B0C4A0.slotIndex = D_01B0C520.slotIndex =
    D_01B0C5A0.slotIndex = D_01B0C620.slotIndex = D_01B0C6A0[0].slotIndex =
    D_01B0C6A0[1].slotIndex = D_01B0C6A0[2].slotIndex = D_01B0C820.slotIndex =
    D_01B0C8A0.slotIndex = D_01B0C920.slotIndex = D_01B0C9A0.slotIndex = 0;

    D_01B0CAD4 = 0;
    D_01B0CB88 = 0;
    effect_camera_init_prio8(0);
    effect_camera_set_active(0);
    scene_slot80_pool_clear();
    scene_curve_pool_init();
    scene_slot64_pool_clear();
    D_01B0CB8C = op_func_after_ot3d_set(scene_after_ot3d_draw_pools, 0, 0, 0);
    return 0;
}
