/* tu_179 0x1acfd8-0x1af9e8: low; ~Ms (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_fx_ext.h"
void MsBtlBridgeBtl2Event(void);

int MsBtlListFieldNum(int a);
int FFXGetVideoMode(void);
u8 FFXGetAsiaMode(void);
void FFXSetLang(int a);
int func_204CC78(void *a, int *b);
extern u8 g_MsDebugInfoHostPathFmt[];
extern u8 g_MsDebugInfoUserPathFmt[];
extern u8 g_MsBtlEnvPath[];
extern u8 g_MsBtlEnvFileName[];
extern s32 g_MsVideoMode;

void MsBattleMemInit(void) {
    g_MsDebugBattleLabel = 0;
    MsStructClear(&D_003172F0, 0x2148);
    MsEtEffectReadInit();
}

int MsSetCountryName(char *s) {
    int r = 0;
    switch (FFXGetLang()) {
    case 0:
        r = 0;
        if (s != 0) {
            func_002F0008(s, g_MsCountryNameJp);
        }
        break;
    case 1:
        r = 0;
        if (s != 0) {
            func_002F0008(s, g_MsCountryNameUs);
        }
        break;
    case 2:
        r = 1;
        if (s != 0) {
            func_002F0008(s, g_MsCountryNameDe);
        }
        break;
    case 3:
        r = 1;
        if (s != 0) {
            func_002F0008(s, g_MsCountryNameFr);
        }
        break;
    case 4:
        r = 1;
        if (s != 0) {
            func_002F0008(s, g_MsCountryNameIt);
        }
        break;
    case 5:
        r = 1;
        if (s != 0) {
            func_002F0008(s, g_MsCountryNameEs);
        }
        break;
    case 6:
        r = 1;
        if (s != 0) {
            func_002F0008(s, g_MsCountryNameUk);
        }
        break;
    }
    return r;
}

void MsDebugInfoRead(void) {
    int status;
    g_MsVideoMode = FFXGetVideoMode();
    if (FFXIsDebug() != 0) {
        func_002F0008((char *)g_MsBtlEnvPath, (char *)g_MsDebugInfoHostPathFmt, g_MsBtlEnvFileName);
        g_MsDebugBattleLabel = func_204CC78(g_MsBtlEnvPath, &status);
        if (status != 0) {
            func_002F0008((char *)g_MsBtlEnvPath, (char *)g_MsDebugInfoUserPathFmt, Sg_GetUserName(), g_MsBtlEnvFileName);
            g_MsDebugBattleLabel = func_204CC78(g_MsBtlEnvPath, &status);
        }
        if (FFXGetAsiaMode() != 0) {
            FFXSetLang(0);
            MsSetSaveConfigEnglish(1);
        }
        MsSetCountryName(D_00319438);
    }
}

void MsEnvInit(void)
{
    char buf[0x80];

    if (FFXIsDebug()) {
        MsSetCountryName(D_00319438);
        if (g_BtlDebugPcFileTblSelect == 1) {
            func_002F0008(buf, g_MsCdromCdFndPathFmt, D_00319438);
            S2_PcFileTblSet(buf, 0xD);
        } else if (g_BtlDebugPcFileTblSelect == 2) {
            func_002F0008(buf, g_MsCdromLcFndPathFmt, D_00319438);
            S2_PcFileTblSet(buf, 0xD);
        }
    }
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


void MsBattleInit(void)
{
    int i = 0;

    g_MsBattleDataLang = MsGetSaveConfigEnglish();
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
    MsImportantInit();
    MsWeaponNameInit();
    MsEffectEnvInit();
    MsBtlGetInit();
    MsMemCheckInit();

    GetCD()->f10(0xD);
    D_003172F0.btlSceneTableSize = GetCD()->f14(0);
    Sg_MemSetAlign(0x40);
    D_003172F0.btlSceneTable = user_malloc(D_003172F0.btlSceneTableSize, 5, g_MsBtlSceneMemLabel, -1);
    MsMemCheckRegist(D_003172F0.btlSceneTable, D_003172F0.btlSceneTableSize);
    GetCD()->readFile(0, D_003172F0.btlSceneTable, 0, 0);
    GetCD()->f8(0);

    D_003172F0.ctbBaseTableSize = GetCD()->f14(0xB);
    Sg_MemSetAlign(0x40);
    D_003172F0.ctbBaseTable = user_malloc(D_003172F0.ctbBaseTableSize, 5, g_MsCtbBaseMemLabel, -1);
    MsMemCheckRegist(D_003172F0.ctbBaseTable, D_003172F0.ctbBaseTableSize);
    GetCD()->readFile(0xB, D_003172F0.ctbBaseTable, 0, 0);
    GetCD()->f8(0);

    D_003172F0.aeonMinimumTableSize = GetCD()->f14(0xE);
    Sg_MemSetAlign(0x40);
    D_003172F0.aeonMinimumTable = user_malloc(D_003172F0.aeonMinimumTableSize, 5, g_MsSumAssMemLabel, -1);
    MsMemCheckRegist(D_003172F0.aeonMinimumTable, D_003172F0.aeonMinimumTableSize);
    GetCD()->readFile(0xE, D_003172F0.aeonMinimumTable, 0, 0);
    GetCD()->f8(0);

    D_003172F0.effectFilesSize = GetCD()->f14(0x1C);
    Sg_MemSetAlign(0x40);
    D_003172F0.effectFiles = user_malloc(D_003172F0.effectFilesSize, 5, g_MsMagicListMemLabel, -1);
    MsMemCheckRegist(D_003172F0.effectFiles, D_003172F0.effectFilesSize);
    GetCD()->readFile(0x1C, D_003172F0.effectFiles, 0, 0);
    GetCD()->f8(0);

    D_003172F0.statusTableSize = GetCD()->f14(0x1D);
    Sg_MemSetAlign(0x40);
    D_003172F0.statusTable = user_malloc(D_003172F0.statusTableSize, 5, g_MsStNumberMemLabel, -1);
    MsMemCheckRegist(D_003172F0.statusTable, D_003172F0.statusTableSize);
    GetCD()->readFile(0x1D, D_003172F0.statusTable, 0, 0);
    GetCD()->f8(0);

    D_003172F0.motionBinSize = GetCD()->f14(0x1E);
    Sg_MemSetAlign(0x40);
    D_003172F0.motionBin = user_malloc(D_003172F0.motionBinSize, 5, g_MsMotBinMemLabel, -1);
    MsMemCheckRegist(D_003172F0.motionBin, D_003172F0.motionBinSize);
    GetCD()->readFile(0x1E, D_003172F0.motionBin, 0, 0);
    GetCD()->f8(0);

    GetCD()->f10(0x2F);
    D_003172F0.kaizouTableSize = GetCD()->f14(5);
    Sg_MemSetAlign(0x40);
    D_003172F0.kaizouTable = user_malloc(D_003172F0.kaizouTableSize, 5, g_MsKaizouMemLabel, -1);
    MsMemCheckRegist(D_003172F0.kaizouTable, D_003172F0.kaizouTableSize);
    GetCD()->readFile(5, D_003172F0.kaizouTable, 0, 0);
    GetCD()->f8(0);

    D_003172F0.summonGrowTableSize = GetCD()->f14(6);
    Sg_MemSetAlign(0x40);
    D_003172F0.summonGrowTable = user_malloc(D_003172F0.summonGrowTableSize, 5, g_MsSumGrowMemLabel, -1);
    MsMemCheckRegist(D_003172F0.summonGrowTable, D_003172F0.summonGrowTableSize);
    GetCD()->readFile(6, D_003172F0.summonGrowTable, 0, 0);
    GetCD()->f8(0);

    while (Kernel_LoadTables(i) != 0) {
        i++;
        GetCD()->f8(0);
    }

    MsMenuReadText(7, 0);
    MsMenuReadText(9, 0);
    MsMenuReadText(3, 0);
    if (MsGetCheckEnglish() != 0) {
        MsMenuReadText(0xE, 0);
        MsMenuReadText(0xF, 0);
        MsMenuReadText(0x10, 0);
    }

    i = 0;
    while (MsBattlePreloadMenuText(i) != 0) {
        i++;
        GetCD()->f8(0);
    }

    MsImportantRead();
    GetCD()->f8(0);
    MsFieldItemRead();
    GetCD()->f8(0);
    MsWeaponNameRead();
    GetCD()->f8(0);
    MsSetSaveStartGame();
    D_003172F0.commandQueue.ctbInterval = 1;
    D_003172F0.groundHeight = -14.0f;
    D_003172F0.firstAttackSet = 0xFF;
    MsBtlListInit();
    if (FFXIsDebug() != 0) {
        MsSetSaveParty();
        func_20512F0();
    }
    MsBattleExe(-1, 0, 0, 1);
    GetCD()->f8(0);
    MsBtlReadSetScene();
    MsBtlScriptRecordShift();
    MsBattleInitAtEvent(0);
    Sg_EffectRoutineEnable(1);
    if (g_MsDebugBattleLabel != 0) {
        MsBattleLabelExe(g_MsDebugBattleLabel, 0, 0);
        if (FFXIsDebug() != 0) {
            func_204B058(D_003172F0.fieldIndex, D_003172F0.groupIndex, D_003172F0.memberIndex, (u32)g_MsDebugBattleLabel >> 16, g_MsDebugBattleLabel & 0xFFFF);
        }
        D_003172F0.encountRequest = D_003172F0.f25;
    } else {
        D_003172F0.encountRequest = 0;
    }
    MsMemCheckSum(0x70000);
    if (D_003172F0.debugFull != 0) {
        MsDebugFullItem();
        MsDebugFullCommand();
        MsDebugFullMember();
        MsDebugFullGill();
    }
}

void MsEffectInit(void) {
    MsEtEffectRead();
}

void ResetEncountExe(int a) {
    if (a != 0) {
        D_003172F0.startedByScript = 0;
        D_003172F0.encountKind = 0;
    }
    D_003172F0.encounterRemainder = 0;
    D_003172F0.encounterDistance = 0;
    D_003172F0.noEncountChance = 1.0f;
    D_003172F0.noEncountChanceScale = 1.0f;
}

s8 MsBattleWater(void) {
    return g_BtlUnderwater;
}

void Enc_ResetWeights(int a, int b) {
    int fld = MsBtlListFieldNum(a);
    int i;
    int j;
    BattleEncounterTable *enc;
    if (fld >= 0) {
        enc = MsBtlListEncount(fld);
        for (i = 0; i < enc->groupCount; i++) {
            BattleEncounterGroup *p = MsBtlListGroup(fld, i);
            BattleEncounterMember *q = p->members;
            int sum = 0;
            for (j = 0; j < p->memberCount; j++, q++) {
                if (b == 0) {
                    q->weights = (q->weights & 0xF) | ((q->weights & 0xF) << 4);
                }
                sum += q->weights >> 4;
            }
            p->totalWeight = sum;
        }
    }
}

BattleEncounterMember *MsFldGetScene(u32 a, int *out_fld, int *out_i, int *out_j) {
    u16 target = a & 0xFFFF;
    int fld = MsBtlListFieldNum(a >> 16);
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

void MsBattleInitAtEvent(int a) {
    D_003172F0.walkAbilityTime = 0;
    D_003172F0.walkAbilityInterval = 3.0f;
    MsEventEffectInit();
    ResetEncountExe(1);
    Enc_ResetWeights(a, 0);
}

void MsBattleDisposeAtEvent(void) {
}

void Enc_ResetAll(int a) {
    ResetEncountExe(0);
    Enc_ResetWeights(a, 0);
}

/* DEBT(CAST): the allocator accepts resident-table pointers as integer handles. */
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
    MsMenuFreeText(8);
    MsMenuFreeText(0xA);
    MsMenuFreeText(0xB);
    MsMenuFreeText(0xC);
    MsMenuFreeText(7);
    MsMenuFreeText(0xE);
    MsMenuFreeText(9);
    MsMenuFreeText(0xF);
    MsMenuFreeText(0x10);
    MsFieldItemFree();
    MsWeaponNameFree();
    MsMemCheckFree();
    user_free(D_003172F0.btlSceneTable, 5);
    user_free(D_003172F0.commandTable, 5);
    user_free(D_003172F0.monsterCommand1Table, 5);
    user_free(D_003172F0.monsterCommand2Table, 5);
    user_free(D_003172F0.autoAbilityTable, 5);
    user_free(D_003172F0.aeonMinimumTable, 5);
    user_free(D_003172F0.playerTable, 5);
    user_free(D_003172F0.p6C, 5);
    user_free(D_003172F0.itemTable, 5);
    user_free(D_003172F0.effectFiles, 5);
    user_free(D_003172F0.statusTable, 5);
    user_free(D_003172F0.motionBin, 5);
    user_free(D_003172F0.kaizouTable, 5);
    user_free(D_003172F0.summonGrowTable, 5);
}

void MsBattleFree(void) {
    if (D_003172F0.battlePhase != 0) {
        MsSaveEncountCheck();
        Sg_IdSetEffectTableIndex(0);
        func_001ADEF0();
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
        D_003172F0.mainPhaseStarted = 0;
        D_003172F0.battlePhase = 0;
        D_003172F0.pendingUseItem = 0;
    }
}

void MsBtlScriptRecordFree(int i) {
    if (D_003172F0.sceneBanks[i].handle != 0) {
        user_free(D_003172F0.sceneBanks[i].handle, 5);
        D_003172F0.sceneBanks[i].handle = 0;
    }
}

void func_001ADEF0(void) {
    if (D_003172F0.effectMemory != 0) {
        user_free(D_003172F0.effectMemory, 5);
        D_003172F0.effectMemory = 0;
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

void MsBattleExe(int flag, int field, int enc, int grp)
{
    int file;
    int sz;
    void *buf;
    BattleEncounterGroup *p;
    int i;
    int eff;
    int eff_arg;

    if (FFXIsDebug() != 0 && flag == 0) {
        func_002F0008(g_MsSoundProjectBase, g_MsSoundDirPathFmt, D_00319438);
        SsSetProjectBase(g_MsSoundProjectBase);
    }
    MsEventEffectFree();
    D_003172F0.encountRequest = 0;
    file = MsBtlListCDpos(field, &enc, &grp);
    sz = MsBattleExeSetIndex(flag, file);
    if (sz == 0) {
        return;
    }
    {
        BattleEncounterGroup *e = MsBtlListGroup(field, enc);
        D_003172F0.battleMapNo = e->idLow + (e->idHigh << 8);
    }
    if (flag != 0) {
        buf = D_003172F0.sceneBanks[0].handle;
        if (buf == 0) {
            Sg_MemSetAlign(0x40);
            buf = user_malloc(sz, 5, g_MsBtlBinMemLabel, -1);
            MsMemCheckRegist(buf, sz);
        }
    } else {
        Sg_Blur(0);
        MsScreenFocusResetAll();
        Sg_FadeIn(0);
        Sg_SetExecFrames(1);
        Sg_SetPlayer(0);
        MsBattleFree();
        Sg_MemSetAlign(0x40);
        buf = user_malloc(sz, 5, g_MsBtlBinMemLabel, -1);
    }
    {
        BattleSceneBank *bank = &D_003172F0.sceneBanks[1];
        bank->bufferSize = sz;
        bank->handle = buf;
    }
    MsBtlReadInit();
    MsSEPtransInit();
    MsSEP3Dinit();
    ResetEncountExe(0);
    MsMessageCueInit();
    MsEffectCameraClearHandles();
    MsCameraPriorityMask(D_003172F0.cameraPriorityMask);
    MsInitMimic();
    MsComBufInit();
    MsStoneInit();

    D_003172F0.turnActor = -1;
    D_003172F0.dyingChr = -1;
    D_003172F0.latestActor = 0xFF;
    D_003172F0.commandActor = 0xFF;
    D_003172F0.effectActor = 0xFF;
    D_003172F0.turnEndActor = -1;
    D_003172F0.groupIndex = enc;
    D_003172F0.memberIndex = grp;
    D_003172F0.battleSceneFile = file;
    D_003172F0.mainPhaseStarted = 0;
    D_003172F0.pendingUseItem = 0;
    D_003172F0.effectMemory = 0;
    D_003172F0.effectMemorySize = 0;
    D_003172F0.commandEndPending = 0;
    D_003172F0.pendingOverdriveUnlocks = 0;
    D_003172F0.startReady = 0;
    D_003172F0.f2109 = flag;
    D_003172F0.firstAttackMode = 0;
    D_003172F0.effectWait = 0;
    D_003172F0.effectOverlayBusy = 0;
    D_003172F0.commandQueue.ctbTicks = 0;
    D_003172F0.battleResult = 0;
    D_003172F0.ending.bytes.result = 0;
    D_003172F0.cameraState = 0;
    D_003172F0.battleType = 0;
    D_003172F0.defenseState = 0;
    D_003172F0.chrScriptsReady = 0;
    D_003172F0.commandQueue.inputCount = 0;
    D_003172F0.commandQueue.count = 0;
    D_003172F0.fieldIndex = field;
    D_003172F0.specialKind = 0;
    D_003172F0.specialCameraPaused = 0;
    D_003172F0.centerScale = 0.5f;
    D_003172F0.parsedCommandId = 0xFF;
    D_003172F0.pendingSystemMessage = -1;
    D_003172F0.debugFrameCounter = -1;
    D_003172F0.exchangedForSummonId = -1;
    D_003172F0.useDeathPosition = 1;
    D_003172F0.menuSkipOn = 1;
    D_003172F0.specialCameraPauseSaved = 0;
    D_003172F0.selectedFormation = 0;
    D_003172F0.f151C = 0;
    D_003172F0.f151D = 0;
    D_003172F0.requestedTargets = 0;
    D_003172F0.facedTargets = 0;
    D_003172F0.scriptTargets = 0;
    D_003172F0.touchIgnoredChrs = 0;
    D_003172F0.effectTitle = 0;
    D_003172F0.voiceStreamId = 0;
    D_003172F0.nextEffectCount = 0;
    D_003172F0.framesSinceAction = 0;
    D_003172F0.retargetDuringCommand = 0;
    D_003172F0.cameraRequestsOff = 0;
    D_003172F0.readDelay = 0;
    D_003172F0.sep3dOff = 0;
    D_003172F0.placeChrsOnRead = 0;
    D_003172F0.hasPreviewCommand = 0;
    D_003172F0.summonExchanged = 0;
    D_003172F0.summoner = 0;
    D_003172F0.summonLimit = 0;
    D_003172F0.musicLowered = 0;
    D_003172F0.suppressInputCue = 0;
    D_003172F0.animaChainOff = 0;
    D_003172F0.effects.bytes.actorId = 0;
    D_003172F0.effects.bytes.effectId = 0;
    D_003172F0.effects.bytes.cursorActive = 0;
    D_003172F0.counterOn = 1;
    D_003172F0.chrMotionOutStarted = 0;
    D_003172F0.noSummonReturn = 0;
    D_003172F0.forceActionEndCamera = 0;
    D_003172F0.waitPartyDying = 0;
    D_003172F0.doublecastActions = 0;
    D_003172F0.pendingCameraRequest = 0;
    D_003172F0.limitCommand = 0;
    if (FFXGetLang() == 5) {
        D_003172F0.gameOverEffect = 0x2C8;
    } else {
        D_003172F0.gameOverEffect = 0x29E;
    }
    D_003172F0.readEffectId = -1;
    D_003172F0.summonCameraOn = 1;
    D_003172F0.pauseCount = 0;
    D_003172F0.hitMotionActive = 0;
    D_003172F0.defeatedMonsters = 0;
    D_003172F0.phaseDelay = 0;
    D_003172F0.endDelay = 0;
    D_003172F0.gameOverPhase = 0;
    D_003172F0.ending.bytes.result = 0;
    D_003172F0.ending.bytes.checkPartyPosition = 0;
    D_003172F0.effectCameraOn = 0;
    D_003172F0.effectCameraKey = 0;
    D_003172F0.ending.bytes.fanfare = 0;
    D_003172F0.lastChrSound = 0;
    D_003172F0.lastRegSound = 0;
    D_003172F0.lastMagic2 = 0;
    D_003172F0.ending.bytes.waitForEffects = 0;
    D_003172F0.ending.bytes.gameOver = 0;
    D_003172F0.cursorType = 0;
    D_003172F0.f212D = 0;
    D_003172F0.f58 = 0;
    D_003172F0.weaponReadIndex = 0;
    D_003172F0.f5B = 0;
    D_003172F0.ending.bytes.partyMoving = 0;
    D_003172F0.titleWindowFrames = 0;
    D_003172F0.titleWindowDuration = 0;
    D_003172F0.f2103 = 0;
    D_003172F0.f2104 = 0;
    D_003172F0.numberCount = 0;
    D_003172F0.ending.bytes.f2127 = 0;
    D_003172F0.reflected = 0;
    D_003172F0.cameraVisibleChanged = 0;
    D_003172F0.escapeRule = 0;

    D_003172F0.currentField = MsBtlListField(field);
    D_003172F0.encounterTable = MsBtlListEncount(field);
    p = MsBtlListGroup(field, enc);
    D_003172F0.currentEncounter = p;
    D_003172F0.currentMember = p->members;
    D_003172F0.currentMember += grp;
    if (flag == 0 && FFXIsDebug() != 0) {
        func_204B058(field, enc, grp, D_003172F0.currentField->id, D_003172F0.currentMember->sceneId);
    }
    for (i = 0; i < 8; i++) {
        D_003172F0.encounterName[i] = D_003172F0.currentField->name[i];
    }
    D_003172F0.encounterName[i] = 0;
    func_002F0008(D_003172F0.encounterName, g_MsEncounterNameFmt, D_003172F0.encounterName, D_003172F0.currentMember->sceneId);
    if (flag != 0) {
        D_003172F0.battlePhase = 5;
    } else {
        D_003172F0.savedKeepFps = Sg_SetKeepFps(0);
        MsBtlChrGetMem();
        MsBtlGetItemMem();
        MsNumberGetMem();
        MsBtlStartAP();
        MsSetItemWindow();
        TOInitBtlWindow();
        MsEtEffectSet();
        eff = MsBtlEncountEffect(D_003172F0.encountKind, &eff_arg);
        if (eff >= 0) {
            MsEtEffectEncount(eff, eff_arg);
        }
        AtelEventSetUpForBattle(D_003172F0.battleMapNo);
        D_003172F0.battlePhase = 4;
    }
    MsBtlReadManage();
}

int MsBattleExeSetIndex(int flag, int v) {
    if (flag) {
        return MsGetFileSize(0xE, 0xB, v);
    }
    GetCD()->f10(0xE);
    return GetCD()->f14(v);
}

s8 MsBattleGetStatus(void) {
    return g_BtlStatus;
}

s8 MsBattleIsStartReady(void) {
    return g_BtlStartReady;
}

int MsBtlEncountEffect(int a, int *out) {
    int r = -1;
    int v = 0;
    int x = AtelGetWaterBattleEffect();
    switch (a) {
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
    switch (D_003172F0.encountKind) {
    case 1:
    case 2:
    case 3:
        if (D_003172F0.battlePhase == 21 || D_003172F0.battlePhase == 22 || D_003172F0.battlePhase == 1) {
            return 1;
        }
        break;
    case 0:
    default:
        if (D_003172F0.startReady != 0) {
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

    if (D_003172F0.encountRequest == 2) {
        return 0;
    }
    if (fld < 0) {
        return 0;
    }
    if ((double)dt == 0.0) {
        return 0;
    }
    if (D_003172F0.encountOn == 0) {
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
    D_003172F0.encounterRemainder += dt;
    D_003172F0.encounterDistance += dt;
    D_003172F0.encounterRate = p->rate;
    step = (int)((double)D_003172F0.encounterDistance / 10.0);
    while ((double)D_003172F0.encounterRemainder > 10.0) {
        u8 rate = p->rate;
        if (step > (rate >> 1)) {
            step -= (rate >> 1);
            step = (step << 8) / (rate * 4);
            D_003172F0.noEncountChance *= (float)(256 - step);
            D_003172F0.noEncountChanceScale *= 256.0f;
            if ((brnd(0) & 0xFF) < step) {
                int r = brnd(1) % p->totalWeight;
                int sum = 0;
                BattleEncounterMember *q = p->members;
                int i;
                for (i = 0; i < p->memberCount; i++, q++) {
                    sum += q->weights >> 4;
                    if (r < sum) {
                        if (D_003172F0.encountFade != 0) {
                            EE_PROTO(s32 (*)(int), Sg_FadeInW)(3);
                            g_SaveData.menu.battleCount++;
                        } else {
                            D_003172F0.encountRequest = 1;
                        }
                        D_003172F0.fieldIndex = fld;
                        D_003172F0.groupIndex = enc;
                        D_003172F0.memberIndex = i;
                        ResetEncountExe(1);
                        return -1;
                    }
                }
            }
        }
        D_003172F0.encounterRemainder -= 10.0;
    }
    return 0;
}

void MsWalkAbilityProcess(float dt) {
    int i;
    PartySlot *s;
    D_003172F0.walkAbilityTime = D_003172F0.walkAbilityTime + dt;
    if (D_003172F0.walkAbilityInterval < D_003172F0.walkAbilityTime) {
        D_003172F0.walkAbilityTime = 0;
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

int MsBattleLabelExe(int a, int b, int c) {
    int h;
    int b1;
    int b2;

    if (MsBattleGetStatus() == 0 && MsFldGetScene(a, &h, &b1, &b2) != 0) {
        D_003172F0.encountRequest = 2;
        D_003172F0.fieldIndex = h;
        D_003172F0.groupIndex = b1;
        D_003172F0.memberIndex = b2;
        D_003172F0.startedByScript = b;
        D_003172F0.encountKind = c;
    }
    return -1;
}

int MsBattleExeClear(void) {
    s8 v = D_003172F0.encountRequest;

    if (D_003172F0.f25 == 0) {
        D_003172F0.encountRequest = 0;
    }
    return v;
}

void Enc_ResetSceneWeights(int a) {
    if (MsFldGetScene(a, 0, 0, 0) != 0) {
        Enc_ResetWeights(a >> 16, 0);
    }
}

int MsFldGetSceneHigh(int a) {
    BattleEncounterMember *p = MsFldGetScene(a, 0, 0, 0);
    if (p != 0) {
        return p->weights >> 4;
    }
    return 0;
}

int Enc_SetGroupWeight(int a, int v) {
    int r = 0;
    BattleEncounterMember *p = MsFldGetScene(a, 0, 0, 0);

    if (p) {
        u8 old = p->weights;

        r = old >> 4;
        if (v < 0) {
            v = 0;
        } else if (v >= 16) {
            v = 15;
        }
        p->weights = (old & 0xF) + v * 16;
        Enc_ResetWeights(a >> 16, 1);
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
        return (D_003172F0.fields[D_003172F0.fieldIndex].id << 16) | D_003172F0.currentMember->sceneId;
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

void MsBtlBridgeEvent2Btl(void)
{
    int not_found;
    int n = AtelGetEventActorTotal();
    int i;

    for (i = 0; i < n; i++) {
        int bind_id;
        Chr *handle;
        int chr_idx;
        int char_id;
        int link;
        int pc;

        not_found = -1;
        bind_id = AtelGetEventBindIdFromID(i);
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
                        int ok = 0;
                        int st = AtelGetEventElemPosFromID(i, w);
                        if (wp->chr == 0) {
                            volatile BtlChr *target = wp; /* DEBT(FAKE): forces reloads of the target */
                            target->bindElement = st;
                            ok = 1;
                            target->chr = attachment.character;
                            target->modelId = wid;
                        }
                        if (!ok) {
                            if (w == 0) {
                                link |= ATEL_RELEASE_ATTACHMENT_0;
                            } else {
                                link |= ATEL_RELEASE_ATTACHMENT_1;
                            }
                        }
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
    }
}

void MsBtlBridgeBtl2Event(void) {
    int flag;
    int count;
    int i;
    Chr *handle;

    for (i = 0; i < 0x1F; i++) {
        MsStatusEffectClear(i);
    }
    for (i = 0; i < 0x5D; i++) {
        register BtlChr *c __asm__("$3") = MsGetChr(i); /* DEBT(REG): move the returned battle record to v1 before loading its model. */
        __asm__("" : "+r"(c)); /* DEBT(ORDER): finish the record move before reading the model pointer. */
        handle = c->chr;
        if (handle != 0 && c->isSpecialWeapon == 0) {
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
        int bind_id;
        int chr_idx;
        int char_id;
        int link;
        int pc;
        int hide;
        int keep;

        flag = -1;
        bind_id = AtelGetEventBindIdFromID(i);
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
                        BtlChr *tmp = MsGetChr(pc);
                        Chr *th = tmp->chr;
                        int tid = tmp->modelId;
                        if (th != 0 && tid == char_id) {
                            chr_idx = pc;
                            c = tmp;
                        }
                    }
                }
            }
            if (c == 0) {
                for (j = 0; j < 0x1F; j++) {
                    BtlChr *tmp = MsGetChr(j);
                    Chr *th = tmp->chr;
                    int tid = tmp->modelId;
                    if (th != 0 && tid == char_id) {
                        chr_idx = j;
                        c = tmp;
                        break;
                    }
                }
            }
            if (c != 0) {
                int k;
                if (keep != 0) {
                    char_id = 0;
                    for (j = 0; j < 3; j++) {
                        if (D_003172F0.activeParty[j] == c->id) {
                            char_id = 1;
                            break;
                        }
                    }
                    hide = -2;
                    if (char_id != 0) {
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
                        BtlChr *w = MsGetWeapon(chr_idx, k);
                        ActorAttachment attachment;
                        int wid = w->modelId;
                        int pos = w->bindElement;
                        attachment.character = w->chr;
                        if (attachment.character != 0 && wid != 0) {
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
    }
}

int MsBattleGetChrDisposeFlag(void) {
    return 1;
}

extern void yiGetBattleCenter(float *v);

void MsGetMapCenter(u_long128 *dst)
{
    volatile u_long128 *p = (u_long128 *)&D_003172F0; /* DEBT(CAST) */
    if (*((s8 *)p + 0x212D) != 0) {
        /* DEBT(REG): Copy the battle position through t0. */
        register u_long128 t __asm__("$8") = *p;
        *dst = t;
    } else {
        yiGetBattleCenter((float *)dst);
    }
}

s8 MsBattleCursorType(void) {
    return g_MsBattleCursorType;
}

u8 *MsBattleGetFontAddress(void) {
    if (D_003172F0.battlePhase != 0) {
        return D_003172F0.sceneBanks[1].transferData;
    }
    return 0;
}

u8 MsBattleIsStartedByScript(void) {
    return g_BtlStartedByScript;
}

int MsGetBattleScene(void) {
    int r = 0;
    if (D_003172F0.battlePhase != 0 && D_003172F0.currentField != 0) {
        r = (D_003172F0.currentField->id << 16) + D_003172F0.currentMember->sceneId;
    }
    return r;
}

int MsGetFileSize(int a, int b, int c) {
    int sz2 = 0;
    int sz1;
    GetCD()->f10(a);
    sz1 = GetCD()->f14(c);
    if (MsGetCheckEnglish() != 0) {
        GetCD()->f10(b);
        sz2 = GetCD()->f14(c);
        if (MsGetSaveConfigEnglish() == 0) {
            GetCD()->f10(a);
        }
    }
    return (sz1 > sz2) ? sz1 : sz2;
}

int MsBattleReadData(void) {
    int r = 0;
    int i = 0;
    while (MsBattleReadDataNB(i) != 0) {
        r = -1;
        GetCD()->f8(0);
        i++;
    }
    return r;
}

int MsBattleReadDataNB(int reset) {
    int r = 0;

    if (MsGetCheckEnglish()) {
        int cur = MsGetSaveConfigEnglish();

        if (cur != g_MsBattleDataLang) {
            r = -1;
            if (reset == 0) {
                g_MsBattleReadState = 0;
                g_MsBattleReadStep = 0;
            }
            switch (g_MsBattleReadState) {
            case 0:
                MsBattleExe(-1, 0, 0, 1);
                g_MsBattleReadState = 1;
                break;
            case 1:
                MsBtlReadSetScene();
                MsBtlScriptRecordShift();
                g_MsBattleReadState = 2;
                break;
            case 2:
                if (Kernel_LoadTables(g_MsBattleReadStep)) {
                    g_MsBattleReadStep++;
                } else {
                    g_MsBattleReadStep = 0;
                    g_MsBattleReadState = 3;
                }
                break;
            case 3:
                if (MsBattlePreloadMenuText(g_MsBattleReadStep)) {
                    g_MsBattleReadStep++;
                } else {
                    g_MsBattleReadStep = 0;
                    g_MsBattleReadState = 4;
                }
                break;
            case 4:
                MsImportantRead();
                g_MsBattleReadState = 5;
                break;
            case 5:
                MsWeaponNameRead();
                g_MsBattleReadState = 6;
                break;
            case 6:
                eiAbmSetLang();
                g_MsBattleReadState = 7;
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
        D_003172F0.commandTableSize = MsGetFileSize(13, 7, 2);
        if (D_003172F0.commandTable == 0) {
            Sg_MemSetAlign(0x40);
            D_003172F0.commandTable = user_malloc(D_003172F0.commandTableSize, 5, g_MsCommandMemLabel, -1);
            MsMemCheckRegist(D_003172F0.commandTable, D_003172F0.commandTableSize);
        }
        GetCD()->readFile(2, D_003172F0.commandTable, 0, 0);
        break;
    case 1:
        D_003172F0.playerTableSize = MsGetFileSize(13, 7, 8);
        if (D_003172F0.playerTable == 0) {
            Sg_MemSetAlign(0x40);
            D_003172F0.playerTable = user_malloc(D_003172F0.playerTableSize, 5, g_MsPlyRomMemLabel, -1);
            MsMemCheckRegist(D_003172F0.playerTable, D_003172F0.playerTableSize);
        }
        GetCD()->readFile(8, D_003172F0.playerTable, 0, 0);
        break;
    case 2:
        D_003172F0.autoAbilityTableSize = MsGetFileSize(13, 7, 9);
        if (D_003172F0.autoAbilityTable == 0) {
            Sg_MemSetAlign(0x40);
            D_003172F0.autoAbilityTable = user_malloc(D_003172F0.autoAbilityTableSize, 5, g_MsAutoAbilityMemLabel, -1);
            MsMemCheckRegist(D_003172F0.autoAbilityTable, D_003172F0.autoAbilityTableSize);
        }
        GetCD()->readFile(9, D_003172F0.autoAbilityTable, 0, 0);
        break;
    case 3:
        D_003172F0.itemTableSize = MsGetFileSize(13, 7, 13);
        if (D_003172F0.itemTable == 0) {
            Sg_MemSetAlign(0x40);
            D_003172F0.itemTable = user_malloc(D_003172F0.itemTableSize, 5, g_MsItemMemLabel, -1);
            MsMemCheckRegist(D_003172F0.itemTable, D_003172F0.itemTableSize);
        }
        GetCD()->readFile(13, D_003172F0.itemTable, 0, 0);
        break;
    case 4:
        id = MsGetFileSize(13, 7, 19);
        if (D_003172F0.monsterCommand1Table == 0) {
            Sg_MemSetAlign(0x40);
            D_003172F0.monsterCommand1Table = user_malloc(id, 5, g_MsMonMagic1MemLabel, -1);
            MsMemCheckRegist(D_003172F0.monsterCommand1Table, id);
        }
        GetCD()->readFile(19, D_003172F0.monsterCommand1Table, 0, 0);
        break;
    case 5:
        id = MsGetFileSize(13, 7, 20);
        if (D_003172F0.monsterCommand2Table == 0) {
            Sg_MemSetAlign(0x40);
            D_003172F0.monsterCommand2Table = user_malloc(id, 5, g_MsMonMagic2MemLabel, -1);
            MsMemCheckRegist(D_003172F0.monsterCommand2Table, id);
        }
        GetCD()->readFile(20, D_003172F0.monsterCommand2Table, 0, 0);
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
        MsMenuReadText(v, 1);
    }
    return r;
}

void MsBtlScriptRecordShift(void) {
    D_003172F0.sceneBanks[0] = D_003172F0.sceneBanks[1];
    D_003172F0.battlePhase = 0;
    D_003172F0.sceneBanks[1].handle = 0;
}
