/* tu_179 0x1acfd8-0x1af9e8: low; ~Ms (config/tu_map.tsv) */
/* Start, loading and end of a battle. It loads the battle tables at boot, rolls random encounters from the distance
 * walked, resets the battle state and starts reading the scene, and frees everything afterwards. On the way in and
 * out it passes the character models between the event scripts and the battle. It also gives HP and MP for the
 * abilities that heal while walking. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_fx_ext.h"
#include "vu0.h"
void MsBtlBridgeBtl2Event(void);

int MsBtlListFieldNum(int a);
int FFXGetVideoMode(void);
u8 FFXGetAsiaMode(void);
void FFXSetLang(int a);
#if defined(FFX_BTL_EARLY) || defined(FFX_TARGET_OCT26)
int func_204CC78(void *path);
#else
int func_204CC78(void *a, int *b);
#endif
extern u8 g_MsDebugInfoHostPathFmt[];
extern u8 g_MsDebugInfoUserPathFmt[];
extern u8 g_MsBtlEnvPath[];
extern u8 g_MsBtlEnvFileName[];
extern s32 g_MsVideoMode;

#ifdef FFX_TARGET_SEP28
void FFXSetVideoMode(int mode);
extern char g_MsBattleMemInitFmt[], g_MsEffectInitFmt[];
extern char g_MsEncGroupsFmt[], g_MsEncMemberFmt[], g_MsEncTotalFmt[];
extern char g_MsBattleEncountExeFmt[], g_MsBattleLabelExeFmt[], g_MsBattleExeClearFmt[];
#endif

void MsBattleMemInit(void) {
#ifdef FFX_TARGET_SEP28
    printf(g_MsBattleMemInitFmt);
#endif
    g_MsDebugBattleLabel = 0;
#ifdef FFX_TARGET_JP
    MsStructClear(&btl, 0x212C);
#elif defined(FFX_BTL_LEGACY)
    MsStructClear(&btl, 0x2130);
#else
    MsStructClear(&btl, 0x2148);
#endif
    MsEtEffectReadInit();
}

#ifdef FFX_BTL_EARLY
#define MS_SET_COUNTRY_CODE(dst, code) sprintf(dst, code)
#else
#define MS_SET_COUNTRY_CODE(dst, code) ((dst) != 0 ? (void)sprintf(dst, code) : (void)0)
#endif

int MsSetCountryName(char *s) {
#ifdef FFX_BTL_EARLY
    int r HOST_ONLY(= 0);
#else
    int r = 0;
#endif
    int lang = FFXGetLang();
    switch (lang) {
    case 0:
        r = 0;
        MS_SET_COUNTRY_CODE(s, g_MsCountryNameJp);
        break;
    case 1:
        r = 0;
        MS_SET_COUNTRY_CODE(s, g_MsCountryNameUs);
        break;
    case 2:
        r = 1;
        MS_SET_COUNTRY_CODE(s, g_MsCountryNameDe);
        break;
    case 3:
        r = 1;
        MS_SET_COUNTRY_CODE(s, g_MsCountryNameFr);
        break;
    case 4:
        r = 1;
        MS_SET_COUNTRY_CODE(s, g_MsCountryNameIt);
        break;
    case 5:
        r = 1;
        MS_SET_COUNTRY_CODE(s, g_MsCountryNameEs);
        break;
    case 6:
        r = 1;
        MS_SET_COUNTRY_CODE(s, g_MsCountryNameUk);
        break;
    }
#ifdef FFX_TARGET_OPM
    return lang;
#else
    return r;
#endif
}

#undef MS_SET_COUNTRY_CODE

void MsDebugInfoRead(void) {
#if defined(FFX_BTL_EARLY) || defined(FFX_TARGET_OCT26)
#ifdef FFX_TARGET_OCT26
    g_MsVideoMode = FFXGetVideoMode();
#endif
    if (FFXIsDebug()) {
        g_MsDebugBattleLabel = func_204CC78(g_MsBtlEnvFileName);
#ifdef FFX_TARGET_SEP28
        FFXSetVideoMode(MsSetCountryName(g_MsCountryName));
#elif !defined(FFX_TARGET_OPM)
        MsSetCountryName(g_MsCountryName);
#endif
    }
#else
    int status;
    g_MsVideoMode = FFXGetVideoMode();
    if (FFXIsDebug() != 0) {
        sprintf((char *)g_MsBtlEnvPath, (char *)g_MsDebugInfoHostPathFmt, g_MsBtlEnvFileName);
        g_MsDebugBattleLabel = func_204CC78(g_MsBtlEnvPath, &status);
        if (status != 0) {
            sprintf((char *)g_MsBtlEnvPath, (char *)g_MsDebugInfoUserPathFmt, Sg_GetUserName(), g_MsBtlEnvFileName);
            g_MsDebugBattleLabel = func_204CC78(g_MsBtlEnvPath, &status);
        }
#ifndef FFX_TARGET_INTL
    } else {
        return;
#endif
    }
    /* SLPM_675.13 also applies the country settings outside debug mode. */
#if !defined(FFX_NO_ASIA_MODE) && !defined(FFX_TARGET_JP_INTL)
    if (FFXGetAsiaMode() != 0) {
        FFXSetLang(0);
        MsSetSaveConfigEnglish(1);
    }
#endif
    MsSetCountryName(g_MsCountryName);
#endif
}

#ifdef FFX_TARGET_SEP28
extern char g_MsCdFileModeFmt[], g_MsLocalFileModeFmt[];
#endif

#ifdef FFX_TARGET_JP
/* The JP caller passes the table number and tail-calls the loader. */
#if defined(_R5900) || defined(__R5900__)
void MsPcFileTblSet(const char *path, int table) __asm__("PcFileTblSet");
#else
#define MsPcFileTblSet(path, table) PcFileTblSet(path)
#endif
#endif

void MsEnvInit(void)
{
#ifdef FFX_BTL_EARLY
    enum { fileTable = 7 };
#else
    enum { fileTable = 0xD };
#endif
#ifdef FFX_TARGET_JP
    if (FFXIsDebug()) {
        g_MsDebugBattleLabel = func_204CC78(g_MsBtlEnvFileName);
        if (g_BtlDebugPcFileTblSelect == 1) {
            MsPcFileTblSet(g_MsCdromCdFndPathFmt, fileTable);
        } else if (g_BtlDebugPcFileTblSelect == 2) {
            MsPcFileTblSet(g_MsCdromLcFndPathFmt, fileTable);
        }
    }
#else
    char buf[0x80];

    if (FFXIsDebug()) {
        MsSetCountryName(g_MsCountryName);
        if (g_BtlDebugPcFileTblSelect == 1) {
            sprintf(buf, g_MsCdromCdFndPathFmt, g_MsCountryName);
#ifdef FFX_TARGET_SEP28
            printf(g_MsCdFileModeFmt, buf);
#endif
            S2_PcFileTblSet(buf, fileTable);
        } else if (g_BtlDebugPcFileTblSelect == 2) {
            sprintf(buf, g_MsCdromLcFndPathFmt, g_MsCountryName);
#ifdef FFX_TARGET_SEP28
            printf(g_MsLocalFileModeFmt, buf);
#endif
            S2_PcFileTblSet(buf, fileTable);
        }
    }
#endif
}


extern char g_MsBtlSceneMemLabel[], g_MsCtbBaseMemLabel[], g_MsSumAssMemLabel[], g_MsMagicListMemLabel[], g_MsStNumberMemLabel[], g_MsMotBinMemLabel[], g_MsKaizouMemLabel[], g_MsSumGrowMemLabel[];
extern void MsSEPtransInit(void);
extern void MsMenuInitText(void);
extern void MsNumberInit(void);
extern void MsRegMotionInit(void);
extern void MsImportantInit(void);
extern void MsWeaponNameInit(void);
extern void MsMemCheckInit(void);
extern void MsFieldItemRead(void);
extern void MsSetSaveStartGame(void);
extern void func_20512F0(void);
extern void MsBattleInitAtEvent(int);
extern void func_204B058(int, int, int, int, int);
extern void MsMemCheckSum(int);


static __inline__ void loadCtbBase(void)
{
    btl.ctbBaseTableSize = GetCD()->fileSize(0xB);
    Sg_MemSetAlign(0x40);
    btl.ctbBaseTable = user_malloc(btl.ctbBaseTableSize, MEM_OWNER_MASA, g_MsCtbBaseMemLabel, -1);
    MsMemCheckRegist(btl.ctbBaseTable, btl.ctbBaseTableSize);
    GetCD()->readFile(0xB, btl.ctbBaseTable, 0, 0);
    GetCD()->sync(0);
}

#if defined(FFX_TARGET_OPM) || defined(FFX_TARGET_SEP28)
extern char g_MsBattleInitFmt[];
#endif

void MsBattleInit(void)
{
#ifdef FFX_BTL_EARLY
    int size;
#if defined(FFX_TARGET_OPM) || defined(FFX_TARGET_SEP28)
    printf(g_MsBattleInitFmt, sizeof(BtlChr), sizeof(BtlWeapon), 0x1A8, sizeof(BtlDamageEntry));
#endif
#else
    int i = 0;

#ifdef FFX_BTL_US
    g_MsBattleDataLang = 0;
#else
    g_MsBattleDataLang = MsGetSaveConfigEnglish();
#endif
#endif
    MsInitParamData();
    MsBtlReadInit();
    MsBtlInitItemMem();
    MsSEPtransInit();
    MsInitChrAbilityMap();
    MsMenuInitText();
    MsAtelRegistInit();
    MsNumberInit();
    MsEtEffectInit();
    MsBattleSpecialInit(0);
    MsRegMotionInit();
    MsEventEffectInit();
#ifndef FFX_BTL_EARLY
    MsImportantInit();
    MsWeaponNameInit();
#endif
    MsEffectEnvInit();
    MsBtlGetInit();
    MsMemCheckInit();

    GetCD()->selectGroup(0xD);
    btl.btlSceneTableSize = GetCD()->fileSize(0);
    Sg_MemSetAlign(0x40);
    btl.btlSceneTable = user_malloc(btl.btlSceneTableSize, MEM_OWNER_MASA, g_MsBtlSceneMemLabel, -1);
    MsMemCheckRegist(btl.btlSceneTable, btl.btlSceneTableSize);
    GetCD()->readFile(0, btl.btlSceneTable, 0, 0);
    GetCD()->sync(0);

#ifdef FFX_BTL_EARLY
    btl.commandTableSize = GetCD()->fileSize(2);
    Sg_MemSetAlign(0x40);
    btl.commandTable = user_malloc(btl.commandTableSize, MEM_OWNER_MASA, g_MsCommandMemLabel, -1);
    MsMemCheckRegist(btl.commandTable, btl.commandTableSize);
    GetCD()->readFile(2, btl.commandTable, 0, 0);
    GetCD()->sync(0);

    size = GetCD()->fileSize(0x13);
    Sg_MemSetAlign(0x40);
    btl.monsterCommand1Table = user_malloc(size, MEM_OWNER_MASA, g_MsMonMagic1MemLabel, -1);
    MsMemCheckRegist(btl.monsterCommand1Table, size);
    GetCD()->readFile(0x13, btl.monsterCommand1Table, 0, 0);
    GetCD()->sync(0);

    size = GetCD()->fileSize(0x14);
    Sg_MemSetAlign(0x40);
    btl.monsterCommand2Table = user_malloc(size, MEM_OWNER_MASA, g_MsMonMagic2MemLabel, -1);
    MsMemCheckRegist(btl.monsterCommand2Table, size);
    GetCD()->readFile(0x14, btl.monsterCommand2Table, 0, 0);
    GetCD()->sync(0);

    btl.autoAbilityTableSize = GetCD()->fileSize(9);
    Sg_MemSetAlign(0x40);
    btl.autoAbilityTable = user_malloc(btl.autoAbilityTableSize, MEM_OWNER_MASA, g_MsAutoAbilityMemLabel, -1);
    MsMemCheckRegist(btl.autoAbilityTable, btl.autoAbilityTableSize);
    GetCD()->readFile(9, btl.autoAbilityTable, 0, 0);
    GetCD()->sync(0);
#else
    loadCtbBase();
#endif

    btl.aeonMinimumTableSize = GetCD()->fileSize(0xE);
    Sg_MemSetAlign(0x40);
    btl.aeonMinimumTable = user_malloc(btl.aeonMinimumTableSize, MEM_OWNER_MASA, g_MsSumAssMemLabel, -1);
    MsMemCheckRegist(btl.aeonMinimumTable, btl.aeonMinimumTableSize);
    GetCD()->readFile(0xE, btl.aeonMinimumTable, 0, 0);
    GetCD()->sync(0);

#ifdef FFX_BTL_EARLY
    loadCtbBase();

    btl.playerTableSize = GetCD()->fileSize(8);
    Sg_MemSetAlign(0x40);
    btl.playerTable = user_malloc(btl.playerTableSize, MEM_OWNER_MASA, g_MsPlyRomMemLabel, -1);
    MsMemCheckRegist(btl.playerTable, btl.playerTableSize);
    GetCD()->readFile(8, btl.playerTable, 0, 0);
    GetCD()->sync(0);

    btl.itemTableSize = GetCD()->fileSize(0xD);
    Sg_MemSetAlign(0x40);
    btl.itemTable = user_malloc(btl.itemTableSize, MEM_OWNER_MASA, g_MsItemMemLabel, -1);
    MsMemCheckRegist(btl.itemTable, btl.itemTableSize);
    GetCD()->readFile(0xD, btl.itemTable, 0, 0);
    GetCD()->sync(0);
#endif

    btl.effectFilesSize = GetCD()->fileSize(0x1C);
    Sg_MemSetAlign(0x40);
    btl.effectFiles = user_malloc(btl.effectFilesSize, MEM_OWNER_MASA, g_MsMagicListMemLabel, -1);
    MsMemCheckRegist(btl.effectFiles, btl.effectFilesSize);
    GetCD()->readFile(0x1C, btl.effectFiles, 0, 0);
    GetCD()->sync(0);

    btl.statusTableSize = GetCD()->fileSize(0x1D);
    Sg_MemSetAlign(0x40);
    btl.statusTable = user_malloc(btl.statusTableSize, MEM_OWNER_MASA, g_MsStNumberMemLabel, -1);
    MsMemCheckRegist(btl.statusTable, btl.statusTableSize);
    GetCD()->readFile(0x1D, btl.statusTable, 0, 0);
    GetCD()->sync(0);

    btl.motionBinSize = GetCD()->fileSize(0x1E);
    Sg_MemSetAlign(0x40);
    btl.motionBin = user_malloc(btl.motionBinSize, MEM_OWNER_MASA, g_MsMotBinMemLabel, -1);
    MsMemCheckRegist(btl.motionBin, btl.motionBinSize);
    GetCD()->readFile(0x1E, btl.motionBin, 0, 0);
    GetCD()->sync(0);

    GetCD()->selectGroup(0x2F);
    btl.kaizouTableSize = GetCD()->fileSize(5);
    Sg_MemSetAlign(0x40);
    btl.kaizouTable = user_malloc(btl.kaizouTableSize, MEM_OWNER_MASA, g_MsKaizouMemLabel, -1);
    MsMemCheckRegist(btl.kaizouTable, btl.kaizouTableSize);
    GetCD()->readFile(5, btl.kaizouTable, 0, 0);
    GetCD()->sync(0);

    btl.summonGrowTableSize = GetCD()->fileSize(6);
    Sg_MemSetAlign(0x40);
    btl.summonGrowTable = user_malloc(btl.summonGrowTableSize, MEM_OWNER_MASA, g_MsSumGrowMemLabel, -1);
    MsMemCheckRegist(btl.summonGrowTable, btl.summonGrowTableSize);
    GetCD()->readFile(6, btl.summonGrowTable, 0, 0);
    GetCD()->sync(0);

#ifdef FFX_BTL_EARLY
    GetCD()->selectGroup(0xD);
    MsMenuReadText(0);
    MsMenuReadText(1);
    MsMenuReadText(3);
    MsMenuReadText(4);
    MsMenuReadText(5);
    MsMenuReadText(6);
    MsMenuReadText(7);
    MsMenuReadText(8);
    MsMenuReadText(9);
    MsMenuReadText(10);
    MsMenuReadText(11);
    MsMenuReadText(12);
    GetCD()->sync(0);
    MsImportantRead();
    MsFieldItemRead();
    MsWeaponNameRead();
#else
    while (Kernel_LoadTables(i) != 0) {
        i++;
        GetCD()->sync(0);
    }

    MsMenuReadText(7, 0);
    MsMenuReadText(9, 0);
#ifndef FFX_TARGET_OCT26
    MsMenuReadText(3, 0);
#endif
#ifdef FFX_BTL_US
    if (FFXGetLang() == 0) {
#else
    if (MsGetCheckEnglish() != 0) {
#endif
        MsMenuReadText(0xE, 0);
        MsMenuReadText(0xF, 0);
#ifndef FFX_TARGET_OCT26
        MsMenuReadText(0x10, 0);
#endif
    }

    i = 0;
    while (MsBattlePreloadMenuText(i) != 0) {
        i++;
        GetCD()->sync(0);
    }

    MsImportantRead();
    GetCD()->sync(0);
    MsFieldItemRead();
    GetCD()->sync(0);
    MsWeaponNameRead();
    GetCD()->sync(0);
#endif
    MsSetSaveStartGame();
    btl.commandQueue.ctbInterval = 1;
    btl.groundHeight = -14.0f;
    btl.firstAttackSet = 0xFF;
    MsBtlListInit();
    if (FFXIsDebug() != 0) {
        MsSetSaveParty();
        func_20512F0();
    }
    MsBattleExe(-1, 0, 0, 1);
    GetCD()->sync(0);
    MsBtlReadSetScene();
#if defined(FFX_BTL_EARLY) || defined(FFX_TARGET_OCT26)
    btl.sceneBanks[0] = btl.sceneBanks[1];
    btl.battlePhase = 0;
    btl.sceneBanks[1].handle = 0;
#else
    MsBtlScriptRecordShift();
#endif
    MsBattleInitAtEvent(0);
    Sg_EffectRoutineEnable(1);
    if (g_MsDebugBattleLabel != 0) {
        MsBattleLabelExe(g_MsDebugBattleLabel, 0, 0);
        if (FFXIsDebug() != 0) {
            func_204B058(btl.fieldIndex, btl.groupIndex, btl.memberIndex, (u32)g_MsDebugBattleLabel >> 16, g_MsDebugBattleLabel & 0xFFFF);
        }
        btl.encountRequest = btl.keepEncountRequest;
    } else {
        btl.encountRequest = 0;
    }
#ifdef FFX_TARGET_JP
    MsMemCheckSum(0x60000);
#else
    MsMemCheckSum(0x70000);
#endif
    if (btl.debugFull != 0) {
        MsDebugFullItem();
        MsDebugFullCommand();
        MsDebugFullMember();
        MsDebugFullGill();
    }
}

void MsEffectInit(void) {
#ifdef FFX_TARGET_SEP28
    printf(g_MsEffectInitFmt);
#endif
    MsEtEffectRead();
}

void ResetEncountExe(int clearRequest) {
    if (clearRequest != 0) {
        btl.startedByScript = 0;
        btl.encountKind = 0;
    }
    btl.encounterRemainder = 0;
    btl.encounterDistance = 0;
    btl.noEncountChance = 1.0f;
    btl.noEncountChanceScale = 1.0f;
}

s8 MsBattleWater(void) {
    return g_BtlUnderwater;
}

void Enc_ResetWeights(int field, int trace) {
    int fld = MsBtlListFieldNum(field);
    int i;
    int j;
    BattleEncounterTable *enc;
    if (fld >= 0) {
        enc = MsBtlListEncount(fld);
#ifdef FFX_TARGET_SEP28
        if (trace) {
            printf(g_MsEncGroupsFmt, enc->groupCount);
        }
#endif
        for (i = 0; i < enc->groupCount; i++) {
            BattleEncounterGroup *p = MsBtlListGroup(fld, i);
            BattleEncounterMember *q = p->members;
            int sum = 0;
            for (j = 0; j < p->memberCount; j++, q++) {
#ifdef FFX_TARGET_SEP28
                if (trace) {
                    printf(g_MsEncMemberFmt, field, q->sceneId, q->weights >> 4, q->weights & 0xF, i);
                } else
#else
                if (trace == 0)
#endif
                {
                    q->weights = (q->weights & 0xF) | ((q->weights & 0xF) << 4);
                }
                sum += q->weights >> 4;
            }
            p->totalWeight = sum;
#ifdef FFX_TARGET_SEP28
            if (trace) {
                printf(g_MsEncTotalFmt, p->memberCount, p->totalWeight);
            }
#endif
        }
    }
}

BattleEncounterMember *MsFldGetScene(u32 scene, int *out_fld, int *out_i, int *out_j) {
    u16 target = scene & 0xFFFF;
    int fld = MsBtlListFieldNum(scene >> 16);
    int i;
    int j;
    BattleEncounterTable *enc;
    if (fld >= 0) {
        enc = MsBtlListEncount(fld);
        for (i = 0; i < enc->groupCount; i++) {
            BattleEncounterGroup *p = MsBtlListGroup(fld, i);
            BattleEncounterMember *q = p->members;
            for (j = 0; j < p->memberCount; j++, q++) {
                if (target == q->sceneId) {
                    if (out_fld != 0) {
                        *out_fld = fld;
                    }
                    if (out_i != 0) {
                        *out_i = i;
                    }
                    if (out_j != 0) {
                        *out_j = j;
                    }
                    return q;
                }
            }
        }
    }
    return 0;
}

void MsBattleInitAtEvent(int field) {
    btl.walkAbilityTime = 0;
    btl.walkAbilityInterval = 3.0f;
    MsEventEffectInit();
    ResetEncountExe(1);
    Enc_ResetWeights(field, 0);
}

void MsBattleDisposeAtEvent(void) {
}

void Enc_ResetAll(int field) {
    ResetEncountExe(0);
    Enc_ResetWeights(field, 0);
}

void MsBattleAllFree(void)
{
    MsBattleFree();
    MsBtlScriptRecordFree(0);
    MsMenuFreeText(0);
    MsMenuFreeText(1);
    MsMenuFreeText(3);
    MsMenuFreeText(4);
    MsMenuFreeText(5);
    MsMenuFreeText(6);
#ifdef FFX_BTL_EARLY
    MsMenuFreeText(7);
    MsMenuFreeText(8);
    MsMenuFreeText(9);
#else
    MsMenuFreeText(8);
#endif
    MsMenuFreeText(0xA);
    MsMenuFreeText(0xB);
    MsMenuFreeText(0xC);
#ifndef FFX_BTL_EARLY
    MsMenuFreeText(7);
    MsMenuFreeText(0xE);
    MsMenuFreeText(9);
    MsMenuFreeText(0xF);
#ifndef FFX_TARGET_OCT26
    MsMenuFreeText(0x10);
#endif
#endif
    MsFieldItemFree();
    MsWeaponNameFree();
    MsMemCheckFree();
    user_free(btl.btlSceneTable, MEM_OWNER_MASA);
    user_free(btl.commandTable, MEM_OWNER_MASA);
    user_free(btl.monsterCommand1Table, MEM_OWNER_MASA);
    user_free(btl.monsterCommand2Table, MEM_OWNER_MASA);
    user_free(btl.autoAbilityTable, MEM_OWNER_MASA);
    user_free(btl.aeonMinimumTable, MEM_OWNER_MASA);
    user_free(btl.playerTable, MEM_OWNER_MASA);
    user_free(btl.p6C, MEM_OWNER_MASA);
    user_free(btl.itemTable, MEM_OWNER_MASA);
    user_free(btl.effectFiles, MEM_OWNER_MASA);
    user_free(btl.statusTable, MEM_OWNER_MASA);
    user_free(btl.motionBin, MEM_OWNER_MASA);
    user_free(btl.kaizouTable, MEM_OWNER_MASA);
    user_free(btl.summonGrowTable, MEM_OWNER_MASA);
}

void MsBattleFree(void) {
    if (btl.battlePhase != 0) {
        MsSaveEncountCheck();
        Sg_IdSetEffectTableIndex(0);
        MsBtlFreeEffectMem();
        MsNumberFreeMem();
        MsBtlFreeItemMem();
        MsBattleSpecialFree();
        MsSEPbattleClear();
        MsBtlReadSceneFree();
        MsEtEffectStop();
        MsDebugCameraSleepInit();
        TOClearBtlWindow();
        MsBtlBridgeBtl2Event();
        MsBtlScriptRecordFree(1);
        MsBtlChrFreeAll();
        MsAtelRegistFree();
        MsEffectEnvFree();
        MsBtlChrFreeMem();
        btl.mainPhaseStarted = 0;
        btl.battlePhase = 0;
        btl.pendingUseItem = 0;
    }
}

void MsBtlScriptRecordFree(int i) {
    if (btl.sceneBanks[i].handle != 0) {
        user_free(btl.sceneBanks[i].handle, MEM_OWNER_MASA);
        btl.sceneBanks[i].handle = 0;
    }
}

void MsBtlFreeEffectMem(void) {
    if (btl.effectMemory != 0) {
        user_free(btl.effectMemory, MEM_OWNER_MASA);
        btl.effectMemory = 0;
    }
}

void MsBattleDraw(void) {
    if (FFXIsDebug() != 0) {
        func_2038588();
    }
}

void MsBattleCursorCalc(void) {
    if (MsBattleGetStatus()) {
        MsCalcCursorPos();
        MsNumberDrawProcess();
    }
}

extern char g_MsSoundProjectBase[];
extern char g_MsSoundDirPathFmt[];
extern char g_MsBtlBinMemLabel[];
extern char g_MsEncounterNameFmt[];
extern int MsEventEffectFree(void);
extern int MsBtlListCDpos(int, int *, int *);
extern int MsBattleExeSetIndex(int, int);
extern void Sg_FadeIn(int);
extern void Sg_SetExecFrames(int);
extern void MsSEP3Dinit(void);
extern void MsCameraPriorityMask(int);
extern void MsComBufInit(void);
extern void MsBtlGetItemMem(void);
extern void MsNumberGetMem(void);
extern void MsSetItemWindow(void);
extern void TOInitBtlWindow(void);
extern int MsBtlEncountEffect(int, int *);
extern u32 MsEtEffectEncount(int, int);
extern void AtelEventSetUpForBattle(int);
extern void MsBtlReadManage(void);

#if defined(FFX_BTL_EARLY) || defined(FFX_TARGET_OCT26)
#define MS_BATTLE_DIRECT_READ
#endif
#if defined(FFX_TARGET_JP_INTL) || defined(FFX_BTL_LEGACY)
#define MS_BATTLE_FIXED_GAME_OVER
#endif
#ifdef FFX_TARGET_SEP28
extern char g_MsBattleSceneMissingFmt[], g_MsBattleSceneLoadedFmt[];
#endif

void MsBattleExe(int flag, int field, int enc, int grp)
{
    int file;
    int sz;
    void *buf;
    BattleEncounterGroup *p;
    int i;
    int eff;
    int eff_arg;

#ifndef FFX_BTL_LEGACY
    if (FFXIsDebug() != 0 && flag == 0) {
        sprintf(g_MsSoundProjectBase, g_MsSoundDirPathFmt, g_MsCountryName);
        SsSetProjectBase(g_MsSoundProjectBase);
    }
#endif
    MsEventEffectFree();
    btl.encountRequest = 0;
#ifdef MS_BATTLE_DIRECT_READ
    GetCD()->selectGroup(0xE);
#endif
    file = MsBtlListCDpos(field, &enc, &grp);
#ifdef MS_BATTLE_DIRECT_READ
    sz = GetCD()->fileSize(file);
#else
    sz = MsBattleExeSetIndex(flag, file);
#endif
    if (sz == 0) {
#ifdef FFX_TARGET_SEP28
        printf(g_MsBattleSceneMissingFmt, file, GetCD()->fileName.pc(file));
#endif
        return;
    }
#ifdef MS_BATTLE_DIRECT_READ
    Sg_Blur(0);
    Sg_EnFocus(0);
    Sg_FadeIn(0);
    Sg_SetExecFrames(1);
    Sg_SetPlayer(0);
    MsBattleFree();
#endif
    {
        BattleEncounterGroup *e = MsBtlListGroup(field, enc);
        btl.battleMapNo = e->idLow + (e->idHigh << 8);
    }
    if (flag != 0) {
#ifdef MS_BATTLE_DIRECT_READ
        buf = 0;
#else
        buf = btl.sceneBanks[0].handle;
#endif
        if (buf == 0) {
            Sg_MemSetAlign(0x40);
            buf = user_malloc(sz, MEM_OWNER_MASA, g_MsBtlBinMemLabel, -1);
            MsMemCheckRegist(buf, sz);
        }
    } else {
#ifndef MS_BATTLE_DIRECT_READ
        Sg_Blur(0);
        MsScreenFocusResetAll();
        Sg_FadeIn(0);
        Sg_SetExecFrames(1);
        Sg_SetPlayer(0);
        MsBattleFree();
#endif
        Sg_MemSetAlign(0x40);
        buf = user_malloc(sz, MEM_OWNER_MASA, g_MsBtlBinMemLabel, -1);
    }
    {
        BattleSceneBank *bank = &btl.sceneBanks[1];
        bank->bufferSize = sz;
        bank->handle = buf;
    }
#ifdef FFX_TARGET_SEP28
    printf(g_MsBattleSceneLoadedFmt, file, GetCD()->fileName.pc(file), field, enc, grp, btl.battleMapNo, buf);
#endif
    MsBtlReadInit();
    MsSEPtransInit();
    MsSEP3Dinit();
    ResetEncountExe(0);
    MsMessageCueInit();
    MsEffectCameraClearHandles();
    MsCameraPriorityMask(btl.cameraPriorityMask);
    MsInitMimic();
    MsComBufInit();
    MsStoneInit();

    btl.turnActor = -1;
    btl.dyingChr = -1;
    btl.latestActor = 0xFF;
    btl.commandActor = 0xFF;
    btl.effectActor = 0xFF;
    btl.turnEndActor = -1;
    btl.groupIndex = enc;
    btl.memberIndex = grp;
    btl.battleSceneFile = file;
    btl.mainPhaseStarted = 0;
    btl.pendingUseItem = 0;
    btl.effectMemory = 0;
    btl.effectMemorySize = 0;
    btl.commandEndPending = 0;
    btl.pendingOverdriveUnlocks = 0;
    btl.startReady = 0;
    btl.f2109 = flag;
    btl.firstAttackMode = 0;
    btl.effectWait = 0;
    btl.effectOverlayBusy = 0;
    btl.commandQueue.ctbTicks = 0;
    btl.battleResult = 0;
    btl.ending.bytes.result = 0;
    btl.cameraState = 0;
    btl.battleType = 0;
    btl.defenseState = 0;
    btl.chrScriptsReady = 0;
    btl.commandQueue.inputCount = 0;
    btl.commandQueue.count = 0;
    btl.fieldIndex = field;
    btl.specialKind = 0;
    btl.specialCameraPaused = 0;
#ifdef MS_BATTLE_FIXED_GAME_OVER
    btl.specialCameraPauseSaved = 0;
#endif
    btl.centerScale = 0.5f;
    btl.parsedCommandId = 0xFF;
#ifndef FFX_TARGET_JP
    btl.pendingSystemMessage = -1;
#endif
    btl.debugFrameCounter = -1;
#ifdef MS_BATTLE_FIXED_GAME_OVER
    btl.useDeathPosition = 1;
    btl.menuSkipOn = 1;
    btl.exchangedForSummonId = -1;
#else
    btl.exchangedForSummonId = -1;
    btl.useDeathPosition = 1;
    btl.menuSkipOn = 1;
    btl.specialCameraPauseSaved = 0;
#endif
    btl.selectedFormation = 0;
    btl.f151C = 0;
    btl.f151D = 0;
    btl.requestedTargets = 0;
    btl.facedTargets = 0;
    btl.scriptTargets = 0;
    btl.touchIgnoredChrs = 0;
    btl.effectTitle = 0;
    btl.voiceStreamId = 0;
    btl.nextEffectCount = 0;
    btl.framesSinceAction = 0;
    btl.retargetDuringCommand = 0;
    btl.cameraRequestsOff = 0;
    btl.readDelay = 0;
    btl.sep3dOff = 0;
    btl.placeChrsOnRead = 0;
    btl.hasPreviewCommand = 0;
    btl.summonExchanged = 0;
    btl.summoner = 0;
    btl.summonLimit = 0;
    btl.musicLowered = 0;
    btl.suppressInputCue = 0;
    btl.animaChainOff = 0;
    btl.effects.bytes.actorId = 0;
    btl.effects.bytes.effectId = 0;
    btl.effects.bytes.cursorActive = 0;
#ifndef MS_BATTLE_FIXED_GAME_OVER
    btl.counterOn = 1;
#endif
    btl.chrMotionOutStarted = 0;
    btl.noSummonReturn = 0;
    btl.forceActionEndCamera = 0;
    btl.waitPartyDying = 0;
#ifndef FFX_TARGET_JP
    btl.doublecastActions = 0;
    btl.pendingCameraRequest = 0;
#endif
    btl.limitCommand = 0;
#ifdef MS_BATTLE_FIXED_GAME_OVER
    btl.gameOverEffect = 0x29E;
#else
    if (FFXGetLang() == 5) {
        btl.gameOverEffect = 0x2C8;
    } else {
        btl.gameOverEffect = 0x29E;
    }
#endif
    btl.readEffectId = -1;
#ifdef MS_BATTLE_FIXED_GAME_OVER
    btl.counterOn = 1;
#endif
    btl.summonCameraOn = 1;
    btl.pauseCount = 0;
    btl.hitMotionActive = 0;
    btl.defeatedMonsters = 0;
    btl.phaseDelay = 0;
    btl.endDelay = 0;
    btl.gameOverPhase = 0;
    btl.ending.bytes.result = 0;
    btl.ending.bytes.checkPartyPosition = 0;
    btl.effectCameraOn = 0;
    btl.effectCameraKey = 0;
    btl.ending.bytes.fanfare = 0;
    btl.lastChrSound = 0;
    btl.lastRegSound = 0;
    btl.lastMagic2 = 0;
    btl.ending.bytes.waitForEffects = 0;
    btl.ending.bytes.gameOver = 0;
    btl.cursorType = 0;
    btl.mapCenterOn = 0;
    btl.f58 = 0;
    btl.weaponReadIndex = 0;
    btl.f5B = 0;
    btl.ending.bytes.partyMoving = 0;
    btl.titleWindowFrames = 0;
    btl.titleWindowDuration = 0;
    btl.damageNumbersPending = 0;
    btl.endNumbersPending = 0;
    btl.numberCount = 0;
    btl.ending.bytes.f2127 = 0;
    btl.reflected = 0;
    btl.cameraVisibleChanged = 0;
    btl.escapeRule = 0;

    btl.currentField = MsBtlListField(field);
    btl.encounterTable = MsBtlListEncount(field);
    p = MsBtlListGroup(field, enc);
    btl.currentEncounter = p;
    btl.currentMember = p->members;
    btl.currentMember += grp;
    if (flag == 0 && FFXIsDebug() != 0) {
        func_204B058(field, enc, grp, btl.currentField->id, btl.currentMember->sceneId);
    }
    for (i = 0; i < 8; i++) {
        btl.encounterName[i] = btl.currentField->name[i];
    }
    btl.encounterName[i] = 0;
    sprintf(btl.encounterName, g_MsEncounterNameFmt, btl.encounterName, btl.currentMember->sceneId);
    if (flag != 0) {
        btl.battlePhase = 5;
    } else {
        btl.savedKeepFps = Sg_SetKeepFps(0);
        MsBtlChrGetMem();
        MsBtlGetItemMem();
        MsNumberGetMem();
        MsBtlStartAP();
        MsSetItemWindow();
        TOInitBtlWindow();
        MsEtEffectSet();
        eff = MsBtlEncountEffect(btl.encountKind, &eff_arg);
        if (eff >= 0) {
            MsEtEffectEncount(eff, eff_arg);
        }
        AtelEventSetUpForBattle(btl.battleMapNo);
        btl.battlePhase = 4;
    }
    MsBtlReadManage();
}

#undef MS_BATTLE_FIXED_GAME_OVER
#undef MS_BATTLE_DIRECT_READ

int MsBattleExeSetIndex(int flag, int file) {
    if (flag) {
        return MsGetFileSize(0xE, 0xB, file);
    }
    GetCD()->selectGroup(0xE);
    return GetCD()->fileSize(file);
}

s8 MsBattleGetStatus(void) {
    return g_BtlStatus;
}

s8 MsBattleIsStartReady(void) {
    return g_BtlStartReady;
}

int MsBtlEncountEffect(int kind, int *out) {
    int r = -1;
    int v = 0;
    int x = AtelGetWaterBattleEffect();
    switch (kind) {
    case -1:
        break;
    case 1:
    case 2:
    case 3:
        if (x == 0) {
            r = 1;
            v = 0x65;
        } else {
            r = 3;
            v = 0x3F;
        }
        break;
    case 0:
    default:
        if (x == 0) {
            r = 0;
            v = 0x31;
        } else {
            r = 2;
            v = 0x31;
        }
        break;
    }
    if (out != 0) {
        *out = v;
    }
    return r;
}

int MsBattleStartReady(void) {
    switch (btl.encountKind) {
    case 1:
    case 2:
    case 3:
        if (btl.battlePhase == 21 || btl.battlePhase == 22 || btl.battlePhase == 1) {
            return 1;
        }
        break;
    case 0:
    default:
        if (btl.startReady != 0) {
            return 1;
        }
        break;
    }
    return 0;
}

s8 MsBattleGetMapCircleOn(void) {
    return g_BtlMapCircleOn;
}



int MsBattleEncountExe(int field_id, int enc, float dt)
{
    int fld = MsBtlListFieldNum(field_id);
    BattleEncounterTable *enc_tbl;
    BattleEncounterGroup *p;
    int step;

    if (btl.encountRequest == 2) {
        return 0;
    }
    if (fld < 0) {
        return 0;
    }
    if ((double)dt == 0.0) {
        return 0;
    }
    if (btl.encountOn == 0) {
        return 0;
    }
    enc_tbl = MsBtlListEncount(fld);
    if (enc < 0 || enc >= enc_tbl->groupCount) {
        return 0;
    }
    p = MsBtlListGroup(fld, enc);
    if (p->rate == 0) {
        return 0;
    }
    if (p->totalWeight == 0) {
        return 0;
    }
    btl.encounterRemainder += dt;
    btl.encounterDistance += dt;
    btl.encounterRate = p->rate;
    step = (int)((double)btl.encounterDistance / 10.0);
    while ((double)btl.encounterRemainder > 10.0) {
        u8 rate = p->rate;
        if (step > (rate >> 1)) {
            step -= (rate >> 1);
            step = (step << 8) / (rate * 4);
            btl.noEncountChance *= (float)(256 - step);
            btl.noEncountChanceScale *= 256.0f;
            if ((brnd(0) & 0xFF) < step) {
                int r = brnd(1) % p->totalWeight;
                int sum = 0;
                BattleEncounterMember *q = p->members;
                int i;
                for (i = 0; i < p->memberCount; i++, q++) {
                    sum += q->weights >> 4;
                    if (r < sum) {
#ifdef FFX_TARGET_SEP28
                        printf(g_MsBattleEncountExeFmt, field_id, enc, dt);
#endif
                        if (btl.encountFade != 0) {
                            EE_PROTO(s32 (*)(int), Sg_FadeInW)(3); /* an int result is reserved here; overlays declare it void */
                            g_SaveData.menu.battleCount++;
                        } else {
                            btl.encountRequest = 1;
                        }
                        btl.fieldIndex = fld;
                        btl.groupIndex = enc;
                        btl.memberIndex = i;
                        ResetEncountExe(1);
                        return -1;
                    }
                }
            }
        }
        btl.encounterRemainder -= 10.0;
    }
    return 0;
}

void MsWalkAbilityProcess(float dt) {
    int i;
    PartySlot *s;
    btl.walkAbilityTime = btl.walkAbilityTime + dt;
    if (btl.walkAbilityInterval < btl.walkAbilityTime) {
        btl.walkAbilityTime = 0;
        for (i = 0; i < 18; i++) {
            if (MsGetSavePlyJoin(i) != 0) {
                s = MsGetSavePlayerPtr(i);
                if ((s->abilityFlags[1] >> BTL_AB1_HP_STROLL) != 0) {
                    MsSaveAddHP(i, 1);
                }
                if ((s->abilityFlags[2] & 1) != 0) {
                    MsSaveAddMP(i, 1);
                }
            }
        }
    }
}

int MsBattleLabelExe(int scene, int byScript, int kind) {
    int field;
    int group;
    int member;

    if (MsBattleGetStatus() == 0 && MsFldGetScene(scene, &field, &group, &member) != 0) {
#ifdef FFX_TARGET_SEP28
        printf(g_MsBattleLabelExeFmt, field, group, member);
#endif
        btl.encountRequest = 2;
        btl.fieldIndex = field;
        btl.groupIndex = group;
        btl.memberIndex = member;
        btl.startedByScript = byScript;
        btl.encountKind = kind;
    }
    return -1;
}

int MsBattleExeClear(void) {
    s8 v = btl.encountRequest;

    if (btl.keepEncountRequest == 0) {
        btl.encountRequest = 0;
#ifdef FFX_TARGET_SEP28
        if (v != 0) {
            printf(g_MsBattleExeClearFmt, v);
        }
#endif
    }
    return v;
}

void Enc_ResetSceneWeights(int scene) {
    if (MsFldGetScene(scene, 0, 0, 0) != 0) {
        Enc_ResetWeights(scene >> 16, 0);
    }
}

int MsFldGetSceneHigh(int scene) {
    BattleEncounterMember *p = MsFldGetScene(scene, 0, 0, 0);
    if (p != 0) {
        return p->weights >> 4;
    }
    return 0;
}

int Enc_SetGroupWeight(int scene, int weight) {
    int r = 0;
    BattleEncounterMember *p = MsFldGetScene(scene, 0, 0, 0);

    if (p) {
        u8 old = p->weights;

        r = old >> 4;
        if (weight < 0) {
            weight = 0;
        } else if (weight >= 16) {
            weight = 15;
        }
        p->weights = (old & 0xF) + weight * 16;
        Enc_ResetWeights(scene >> 16, 1);
    }
    return r;
}

int MsBattleCheck(void) {
    if (MsBattleGetStatus() != 0 || g_BtlEncountRequest != 0) {
        return 1;
    }
    return 0;
}

int MsBattleChrStart(void) {
    return MsGetChrTop() != 0;
}

int MsBattleGetNum(void) {
    if (MsBattleGetStatus() != 0) {
        return (btl.fields[btl.fieldIndex].id << 16) | btl.currentMember->sceneId;
    }
    return 0;
}

void MsBattleEncountFlag(int flag) {
    g_BtlEncountFade = flag & 1;
}

int AtelGetBindPCFromID(int id);
int AtelGetHideStatusFromID(int id);
int AtelGetKeepBattlePartyFromID(int id);
float Ch_SetThickness(Chr *chr, float v);

#ifdef FFX_TARGET_SEP28
extern char g_MsBindWeapon[], g_MsBindBlank[], g_MsBindParty[], g_MsBindModel[], g_MsBindNewline[];
extern char g_MsIntoWeaponFmt[], g_MsIntoActorFmt[], g_MsIntoIndexFmt[];
extern char g_MsFromWeaponFmt[], g_MsFromActorFmt[], g_MsFromIndexFmt[];
#endif

void MsBtlBridgeEvent2Btl(void)
{
    int not_found;
    int n = AtelGetEventActorTotal();
    int i;

    for (i = 0; i < n; i++) {
        int bind_id;
        int char_id;
        Chr *handle;
        int link;
        int pc;
        int chr_idx;
#ifdef FFX_TARGET_SEP28
        int match;
#endif

        not_found = -1;
        bind_id = AtelGetEventBindIdFromID(i);
#ifdef FFX_TARGET_SEP28
        match = 0;
#endif
        chr_idx = 0xFF;
        char_id = AtelGetEventCharIDFromID(i);
        handle = AtelGetEventCharHandleFromID(i);
        link = AtelGetEventActorLinkWork(i);
        pc = AtelGetBindPCFromID(i);

        if (bind_id == ATEL_BIND_CHARACTER && handle != 0) {
            BtlChr *found;
            link |= ATEL_RELEASE_MOTION_GROUPS;
            found = 0;
            if ((u32)pc != ATEL_PC_NONE) {
                if (pc >= 0) {
                    if (pc < 0x1C) {
                        BtlChr *c = MsGetChr(pc);
                        int cid = c->modelId;
                        if (c->inUse != 0 && c->chr == 0 && cid == char_id) {
#ifdef FFX_TARGET_SEP28
                            match = 1;
#endif
                            chr_idx = pc;
                            found = c;
                        }
                    }
                }
            }
            if (found == 0) {
                int j;
                for (j = 0; j < 0x1F; j++) {
                    BtlChr *c = MsGetChr(j);
                    int cid = c->modelId;
                    if (c->inUse != 0 && c->chr == 0 && cid == char_id) {
#ifdef FFX_TARGET_SEP28
                        match = 2;
#endif
                        chr_idx = j;
                        found = c;
                        break;
                    }
                }
            }
            if (found != 0) {
                int w;
                for (w = 0; w < 2; w++) {
                    BtlChr *wp = MsGetWeapon(chr_idx, w);
                    int wid = AtelGetEventElemCharIDFromID(i, w);
                    ActorAttachment attachment;
                    attachment.value = AtelGetEventElemHandleFromID(i, w);
                    if (wid != 0 && attachment.character != 0) {
#ifdef FFX_TARGET_SEP28
                        int bound = 0;
#endif
                        int ok = 0;
                        int st = AtelGetEventElemPosFromID(i, w);
                        if (wp->chr == 0) {
#ifdef FFX_TARGET_SEP28
                            bound = 1;
#endif
                            ok = 1;
                            wp->chr = attachment.character;
                            wp->modelId = wid;
                            wp->bindElement = st;
                        }
                        if (!ok) {
                            if (w == 0) {
                                link |= ATEL_RELEASE_ATTACHMENT_0;
                            } else {
                                link |= ATEL_RELEASE_ATTACHMENT_1;
                            }
                        }
#ifdef FFX_TARGET_SEP28
                        if (bound == 1) {
                            printf(g_MsBindWeapon);
                        } else {
                            printf(g_MsBindBlank);
                        }
                        printf(g_MsIntoWeaponFmt, i, w, st, wid, attachment.value, link);
#endif
                    }
                }
                not_found = 0;
                found->chr = handle;
            }
            if (not_found != 0) {
                link |= ATEL_RELEASE_CHARACTER;
                link |= ATEL_RELEASE_ATTACHMENT_0;
                link |= ATEL_RELEASE_ATTACHMENT_1;
            }
        }
        AtelSetEventActorLinkWork(i, link & 0xFF);
#ifdef FFX_TARGET_SEP28
        switch (match) {
        case 1:
            printf(g_MsBindParty);
            break;
        case 2:
            printf(g_MsBindModel);
            break;
        default:
            printf(g_MsBindBlank);
            break;
        }
        printf(g_MsIntoActorFmt, i, pc, bind_id, char_id, handle, link);
        if (chr_idx != 0xFF) {
            printf(g_MsIntoIndexFmt, chr_idx);
        } else {
            printf(g_MsBindNewline);
        }
#endif
    }
}

void MsBtlBridgeBtl2Event(void) {
    int flag;
    int count;
    int i;
    int bind_id;
    int char_id;
    Chr *handle;
    BtlChr *tmp;

    for (i = 0; i < 0x1F; i++) {
        MsStatusEffectClear(i);
    }
    for (i = 0; i < 0x5D; i++) {
        tmp = MsGetChr(i);
        handle = tmp->chr;
        if (handle != 0 && tmp->isSpecialWeapon == 0) {
            Ch_SetThickness(handle, -1.0f);
            Ch_TextureSetAnimTimer(handle, 1);
            Ch_ClutEnable(handle, 0);
            Ch_ClutDispose(handle);
            Ch_SetHideBattle(handle, 0);
            Ch_SetHideEffect(handle, 0);
        }
    }
    MsHideArm(6, 0);
    count = AtelGetEventActorTotal();
    for (i = 0; i < count; i++) {
        int link;
        int pc;
        int chr_idx;
#ifdef FFX_TARGET_SEP28
        int match;
#endif
        int hide;
        int keep;

        flag = -1;
        bind_id = AtelGetEventBindIdFromID(i);
#ifdef FFX_TARGET_SEP28
        match = 0;
#endif
        chr_idx = 0xFF;
        char_id = AtelGetEventCharIDFromID(i);
        handle = AtelGetEventCharHandleFromID(i);
        link = AtelGetEventActorLinkWork(i);
        pc = AtelGetBindPCFromID(i);
        hide = AtelGetHideStatusFromID(i);
        keep = AtelGetKeepBattlePartyFromID(i);

        if (bind_id == ATEL_BIND_CHARACTER && handle != 0) {
            BtlChr *c = 0;
            int j;
            if ((u32)pc != ATEL_PC_NONE) {
                if (pc >= 0) {
                    if (pc < 0x1C) {
                        Chr *th;
                        int tid;

                        tmp = MsGetChr(pc);
                        th = tmp->chr;
                        tid = tmp->modelId;
                        if (th != 0 && tid == char_id) {
#ifdef FFX_TARGET_SEP28
                            match = 1;
#endif
                            chr_idx = pc;
                            c = tmp;
                        }
                    }
                }
            }
            if (c == 0) {
                for (j = 0; j < 0x1F; j++) {
                    Chr *th;
                    int tid;

                    tmp = MsGetChr(j);
                    th = tmp->chr;
                    tid = tmp->modelId;
                    if (th != 0 && tid == char_id) {
#ifdef FFX_TARGET_SEP28
                        match = 2;
#endif
                        chr_idx = j;
                        c = tmp;
                        break;
                    }
                }
            }
            if (c != 0) {
                int k;
                if (keep != 0) {
#ifdef FFX_TARGET_SEP28
                    keep = 0;
#else
                    char_id = 0;
#endif
                    for (j = 0; j < 3; j++) {
                        if (btl.activeParty[j] == c->id) {
#ifdef FFX_TARGET_SEP28
                            keep = 1;
#else
                            char_id = 1;
#endif
                            break;
                        }
                    }
                    hide = -2;
#ifdef FFX_TARGET_SEP28
                    if (keep != 0) {
#else
                    if (char_id != 0) {
#endif
                        hide = 0;
                    }
                }
                if (c->visibleOutOn != 0) {
                    hide = 0;
                }
                if (c->visibleOut == 0) {
                    hide = -1;
                }
                for (k = 0; k < 2; k++) {
                    if (AtelGetEventElemStatus(i, k) != 0) {
#ifdef FFX_TARGET_SEP28
                        int bound = 0;
#endif
                        BtlChr *w = MsGetWeapon(chr_idx, k);
                        ActorAttachment attachment;
                        int wid = w->modelId;
                        int pos = w->bindElement;
                        attachment.character = w->chr;
                        if (attachment.character != 0 && wid != 0) {
#ifdef FFX_TARGET_SEP28
                            bound = 1;
#endif
                            AtelSetEventElemHandleFromID(i, k, attachment.value);
                            AtelSetEventElemPosFromID(i, k, pos);
                            AtelSetEventElemCharIDFromID(i, k, wid);
                            AtelSetEventElemStatus(i, k, 1);
                            MsChrCreatePacket(w);
                            if (hide != 0) {
                                Ch_SetHideEvent(attachment.character, 1);
                            } else {
                                Ch_SetHideEvent(attachment.character, 0);
                            }
                            w->chr = 0;
                            w->modelDisposeFlag = 0;
                        } else {
                            AtelSetEventElemHandleFromID(i, k, 0);
                            AtelSetEventElemPosFromID(i, k, 0);
                            AtelSetEventElemCharIDFromID(i, k, 0);
                            AtelSetEventElemStatus(i, k, 0);
                        }
#ifdef FFX_TARGET_SEP28
                        if (bound == 1) {
                            printf(g_MsBindWeapon);
                        } else {
                            printf(g_MsBindBlank);
                        }
                        printf(g_MsFromWeaponFmt, i, k, pos, wid, attachment.value, link);
#endif
                    }
                }
                AtelSetEventCharHandleFromID(i, c->chr);
                MsChrCreatePacket(c);
                {
                    Chr *h = c->chr;
                    c->chr = 0;
                    c->modelDisposeFlag = 0;
                    if (hide != 0) {
                        link |= ATEL_LINK_RESTORE_HIDE;
                        Ch_SetHideEvent(h, 1);
                    } else {
                        Ch_SetHideEvent(h, 0);
                    }
                    flag = 0;
                }
                if (link & 0x80) {
                    c->motionDisposeFlag = 0;
                }
            }
            if (flag != 0) {
                link |= ATEL_LINK_RELOAD_CHARACTER;
            }
        }
        AtelSetEventActorLinkWork(i, link & 0xFF);
#ifdef FFX_TARGET_SEP28
        switch (match) {
        case 1:
            printf(g_MsBindParty);
            break;
        case 2:
            printf(g_MsBindModel);
            break;
        default:
            printf(g_MsBindBlank);
            break;
        }
        printf(g_MsFromActorFmt, i, pc, bind_id, char_id, handle, link, hide);
        if (chr_idx != 0xFF) {
            printf(g_MsFromIndexFmt, chr_idx);
        } else {
            printf(g_MsBindNewline);
        }
#endif
    }
}

int MsBattleGetChrDisposeFlag(void) {
    return 1;
}

extern void yiGetBattleCenter(float *v);

void MsGetMapCenter(float *dst)
{
    if (btl.mapCenterOn != 0) {
        MMI_COPY_VEC_T0(dst, btl.mapCenter);
    } else {
        yiGetBattleCenter(dst);
    }
}

s8 MsBattleCursorType(void) {
    return g_MsBattleCursorType;
}

u8 *MsBattleGetFontAddress(void) {
    if (btl.battlePhase != 0) {
        return btl.sceneBanks[1].transferData;
    }
    return 0;
}

u8 MsBattleIsStartedByScript(void) {
    return g_BtlStartedByScript;
}

int MsGetBattleScene(void) {
    int r = 0;
    if (btl.battlePhase != 0 && btl.currentField != 0) {
        r = (btl.currentField->id << 16) + btl.currentMember->sceneId;
    }
    return r;
}

int MsGetFileSize(int group, int englishGroup, int file) {
    int sz2 = 0;
    int sz1;
    GetCD()->selectGroup(group);
    sz1 = GetCD()->fileSize(file);
#ifdef FFX_BTL_US
    if (TOGetFFXLang() == 0) {
#else
    if (MsGetCheckEnglish() != 0) {
#endif
        GetCD()->selectGroup(englishGroup);
        sz2 = GetCD()->fileSize(file);
        if (MsGetSaveConfigEnglish() == 0) {
            GetCD()->selectGroup(group);
        }
    }
    return (sz1 > sz2) ? sz1 : sz2;
}

int MsBattleReadData(void) {
    int r = 0;
    int i = 0;
    while (MsBattleReadDataNB(i) != 0) {
        r = -1;
        GetCD()->sync(0);
        i++;
    }
    return r;
}

int MsBattleReadDataNB(int reset) {
#ifdef FFX_TARGET_OCT26
    enum { firstTableState = 0 };
#else
    enum { firstTableState = 2 };
#endif
    int r = 0;

#ifdef FFX_BTL_US
    if (TOGetFFXLang() == 0) {
#else
    if (MsGetCheckEnglish()) {
#endif
        int cur = MsGetSaveConfigEnglish();

        if (cur != g_MsBattleDataLang) {
            r = -1;
            if (reset == 0) {
                g_MsBattleReadState = 0;
                g_MsBattleReadStep = 0;
            }
            switch (g_MsBattleReadState) {
#ifndef FFX_TARGET_OCT26
            case 0:
                MsBattleExe(-1, 0, 0, 1);
                g_MsBattleReadState = 1;
                break;
            case 1:
                MsBtlReadSetScene();
                MsBtlScriptRecordShift();
                g_MsBattleReadState = firstTableState;
                break;
#endif
            case firstTableState:
                if (Kernel_LoadTables(g_MsBattleReadStep)) {
                    g_MsBattleReadStep++;
                } else {
                    g_MsBattleReadStep = 0;
                    g_MsBattleReadState = firstTableState + 1;
                }
                break;
            case firstTableState + 1:
                if (MsBattlePreloadMenuText(g_MsBattleReadStep)) {
                    g_MsBattleReadStep++;
                } else {
                    g_MsBattleReadStep = 0;
                    g_MsBattleReadState = firstTableState + 2;
                }
                break;
            case firstTableState + 2:
                MsImportantRead();
                g_MsBattleReadState = firstTableState + 3;
                break;
            case firstTableState + 3:
                MsWeaponNameRead();
                g_MsBattleReadState = firstTableState + 4;
                break;
            case firstTableState + 4:
                eiAbmSetLang();
                g_MsBattleReadState = firstTableState + 5;
                break;
            default:
                g_MsBattleDataLang = cur;
                r = 0;
                break;
            }
        }
    }
    return r;
}

int Kernel_LoadTables(int which) {
    int r = -1;
    int id;

    switch (which) {
    case 0:
        btl.commandTableSize = MsGetFileSize(13, 7, 2);
        if (btl.commandTable == 0) {
            Sg_MemSetAlign(0x40);
            btl.commandTable = user_malloc(btl.commandTableSize, MEM_OWNER_MASA, g_MsCommandMemLabel, -1);
            MsMemCheckRegist(btl.commandTable, btl.commandTableSize);
        }
        GetCD()->readFile(2, btl.commandTable, 0, 0);
        break;
    case 1:
        btl.playerTableSize = MsGetFileSize(13, 7, 8);
        if (btl.playerTable == 0) {
            Sg_MemSetAlign(0x40);
            btl.playerTable = user_malloc(btl.playerTableSize, MEM_OWNER_MASA, g_MsPlyRomMemLabel, -1);
            MsMemCheckRegist(btl.playerTable, btl.playerTableSize);
        }
        GetCD()->readFile(8, btl.playerTable, 0, 0);
        break;
    case 2:
        btl.autoAbilityTableSize = MsGetFileSize(13, 7, 9);
        if (btl.autoAbilityTable == 0) {
            Sg_MemSetAlign(0x40);
            btl.autoAbilityTable = user_malloc(btl.autoAbilityTableSize, MEM_OWNER_MASA, g_MsAutoAbilityMemLabel, -1);
            MsMemCheckRegist(btl.autoAbilityTable, btl.autoAbilityTableSize);
        }
        GetCD()->readFile(9, btl.autoAbilityTable, 0, 0);
        break;
    case 3:
        btl.itemTableSize = MsGetFileSize(13, 7, 13);
        if (btl.itemTable == 0) {
            Sg_MemSetAlign(0x40);
            btl.itemTable = user_malloc(btl.itemTableSize, MEM_OWNER_MASA, g_MsItemMemLabel, -1);
            MsMemCheckRegist(btl.itemTable, btl.itemTableSize);
        }
        GetCD()->readFile(13, btl.itemTable, 0, 0);
        break;
    case 4:
        id = MsGetFileSize(13, 7, 19);
        if (btl.monsterCommand1Table == 0) {
            Sg_MemSetAlign(0x40);
            btl.monsterCommand1Table = user_malloc(id, MEM_OWNER_MASA, g_MsMonMagic1MemLabel, -1);
            MsMemCheckRegist(btl.monsterCommand1Table, id);
        }
        GetCD()->readFile(19, btl.monsterCommand1Table, 0, 0);
        break;
    case 5:
        id = MsGetFileSize(13, 7, 20);
        if (btl.monsterCommand2Table == 0) {
            Sg_MemSetAlign(0x40);
            btl.monsterCommand2Table = user_malloc(id, MEM_OWNER_MASA, g_MsMonMagic2MemLabel, -1);
            MsMemCheckRegist(btl.monsterCommand2Table, id);
        }
        GetCD()->readFile(20, btl.monsterCommand2Table, 0, 0);
        break;
    default:
        r = 0;
        break;
    }
    return r;
}

int MsBattlePreloadMenuText(int idx) {
    s8 v = g_MsMenuTextPreloadIds[idx];
    int r = 0;
    if (v >= 0) {
        r = -1;
#ifdef FFX_BTL_EARLY
        MsMenuReadText(v);
#else
        MsMenuReadText(v, 1);
#endif
    }
    return r;
}

void MsBtlScriptRecordShift(void) {
    btl.sceneBanks[0] = btl.sceneBanks[1];
    btl.battlePhase = 0;
    btl.sceneBanks[1].handle = 0;
}

#ifndef FFX_PARTIAL_EE
/* MsDebugInfoRead tries the host and user paths with this filename. */
u8 g_MsBtlEnvFileName[] PAL_DATA("ms_btl_env_filename") = "btlenv.txt";

/* MsBattlePreloadMenuText stops when it reaches the negative entry. */
s8 g_MsMenuTextPreloadIds[] PAL_DATA("ms_menu_preload") = {
    0, 1, 4, 5, 6, 8, 10, 11, 12, -1,
};

/* MsBattleMemInit clears the entire PAL state, including the input
 * and command queues, selection lists, inventory and party slots.
 * The exported names for individual fields share this allocation. */
GameState btl PAL_DATA("ms_battle_state") = { 0 };

/* MsDebugInfoRead stores the current video mode before checking debug paths. */
s32 g_MsVideoMode PAL_DATA("ms_video_mode") = 0;
#endif
