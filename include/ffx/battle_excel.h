#ifndef FFX_Q4_H
#define FFX_Q4_H

#include "common.h"
#include "ffx/chr_shade.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* q4 area: globals and records first seen in chunks c_1A8850..c_1EC020 */
extern u8 D_0056DFB0[];
extern s32 D_00662628;
extern u8 D_00662CA0[];
extern s32 ZanmatoSep;
extern s32 D_00662E0C;
extern ExcelTable *D_00662E10; /* important-item text table (MsImportantRead) */
extern s32 D_00662E14;
extern ExcelTable *D_00662E18; /* weapon-name text table (MsWeaponNameRead) */
extern s32 D_00662EE4;
extern s32 D_00662FE0;
extern s32 D_00662FE4;
extern void *D_00662FE8;
extern struct Q4Node *D_00662FF0;
extern u8 D_00663000[];
extern s8 D_003193EF;
extern s8 D_00319405;
extern u8 D_00319415;
extern u8 D_00663280;
extern u8 D_00663281;

extern s32 D_00662660[];
extern float D_00663200[];
extern s32 D_00663240[];
extern s32 D_003188A0[];
extern u16 D_006632A8;
extern float D_00318804;

void func_002156C0(s8);
void MsRegMotionDispose(void);
int MsGetVoiceEventFlag(void);

typedef struct BattleExcelFile {
    s8 loading;
    u8 pad1[3];
    s32 size;
    ExcelTable *data;
} BattleExcelFile;
extern BattleExcelFile D_00662D30[17];
extern struct BattleNumberEvent *D_00662D1C;
typedef struct Q4Node { u8 b0; u8 b1; u8 b2; u8 b3; s16 h4; s16 h6; s32 key; struct Q4Node *next; float pos[4]; } Q4Node; /* pos: DEBT(TYPE) length guessed (MsSEP3Dprocess) */ /* DEBT(NAME): list at D_00662FF0 */


typedef struct BattleSoundTransfer {
    void *data;
    int size;
    union {
        struct {
            u8 wave;
            u8 owner;
            u8 state;
            u8 padB;
        } fields;
        u32 flags;
    } status;
} BattleSoundTransfer;

extern BattleSoundTransfer D_00662E20[16];
int MsSEPtransProcess(void);
extern s32 D_00662EE0;
extern u16 D_00663288[];
u32 MsChrSeGet(u32 id, int b);
int MsResetAvoidFlag(int a, int b);
int MsActionRequest(int id, int b, int c, int d, int e, BattleCommand *command);
int MsCheckSummon(int id, BtlChr *chr, int mode, BattleCommand *command);
void TkChPatchM160(Chr *chr, int v);
int MsDetachWeapon(int a, int b);
void func_001B38E8(int a);
typedef struct MagicEffectOverride {
    u16 commandId;
    u16 magicEffect[2];
} MagicEffectOverride;
extern MagicEffectOverride D_00662630[8];
extern SphereGridBonuses D_00662EF0[];
extern s16 D_0031D1DE;
void MsSetRamChr(int a, int b);
int MsGetBasicDivide(int a, int b, int c);
void MsRelife(int a, BtlChr *chr, int on);
void MsAttachWeaponData(int a);
int MsBtlReadWeapon(void);
extern s32 D_00317134;
extern ExcelTable *D_00662E00;
extern ExcelTable *D_00662E08;
int MsRandCheck(int a, int b);
int MsSetChrEffect(int a, int b, int c, int d, int e);
typedef struct MsAtelCandidate {
    s16 controller;
    s16 source;
    s16 tag;
    s16 index;
} MsAtelCandidate;
extern MsAtelCandidate D_00661890[16];
int MsSetChrWeak(int a, int b);
s32 MsCameraGet(s32 a, s32 b, s32 c);
void Ch_SetPos(Chr *chr, float x, float z);
void op_et_bindeff_off_signal(Chr *chr);
int op_et_eff(struct Oef2Hdr *a, int b, int c, int d);
void Ch_SetPos3(Chr *chr, float x, float y, float z);
BtlChr *MsGetWeaponSpecial(int kind, int flag);
extern float D_00318808;
int MsSetChrSpecular(int id, float f, int b);
int MsLimitTidusLearn(int id);
void MsSetChrHeight(int id);
float MsGetChrHeight(int id);
float MsGetChrWidth(int id);
float MsGetChrCamWidth(int id);
float MsGetChrCamHeight(int id);
float MsGetChrBtlPosHeight2(int id);

/* Data used by the newly recovered script/debug helpers. */
extern char D_0056F7E0[];

#endif
