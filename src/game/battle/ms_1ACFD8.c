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
int func_204CC78(void *a, int *b);
extern u8 g_MsDebugInfoHostPathFmt[];
extern u8 g_MsDebugInfoUserPathFmt[];
extern u8 g_MsBtlEnvPath[];
extern u8 g_MsBtlEnvFileName[];
extern s32 g_MsVideoMode;

void MsBattleMemInit(void) {
    g_MsDebugBattleLabel = 0;
    MsStructClear(&btl, 0x2148);
    MsEtEffectReadInit();
}

int MsSetCountryName(char *s) {
    int r = 0;
    switch (FFXGetLang()) {
    case 0:
        r = 0;
        if (s != 0) {
            sprintf(s, g_MsCountryNameJp);
        }
        break;
    case 1:
        r = 0;
        if (s != 0) {
            sprintf(s, g_MsCountryNameUs);
        }
        break;
    case 2:
        r = 1;
        if (s != 0) {
            sprintf(s, g_MsCountryNameDe);
        }
        break;
    case 3:
        r = 1;
        if (s != 0) {
            sprintf(s, g_MsCountryNameFr);
        }
        break;
    case 4:
        r = 1;
        if (s != 0) {
            sprintf(s, g_MsCountryNameIt);
        }
        break;
    case 5:
        r = 1;
        if (s != 0) {
            sprintf(s, g_MsCountryNameEs);
        }
        break;
    case 6:
        r = 1;
        if (s != 0) {
            sprintf(s, g_MsCountryNameUk);
        }
        break;
    }
    return r;
}

void MsDebugInfoRead(void) {
    int status;
    g_MsVideoMode = FFXGetVideoMode();
    if (FFXIsDebug() != 0) {
        sprintf((char *)g_MsBtlEnvPath, (char *)g_MsDebugInfoHostPathFmt, g_MsBtlEnvFileName);
        g_MsDebugBattleLabel = func_204CC78(g_MsBtlEnvPath, &status);
        if (status != 0) {
            sprintf((char *)g_MsBtlEnvPath, (char *)g_MsDebugInfoUserPathFmt, Sg_GetUserName(), g_MsBtlEnvFileName);
            g_MsDebugBattleLabel = func_204CC78(g_MsBtlEnvPath, &status);
        }
        if (FFXGetAsiaMode() != 0) {
            FFXSetLang(0);
            MsSetSaveConfigEnglish(1);
        }
        MsSetCountryName(g_MsCountryName);
    }
}

void MsEnvInit(void)
{
    char buf[0x80];

    if (FFXIsDebug()) {
        MsSetCountryName(g_MsCountryName);
        if (g_BtlDebugPcFileTblSelect == 1) {
            sprintf(buf, g_MsCdromCdFndPathFmt, g_MsCountryName);
            S2_PcFileTblSet(buf, 0xD);
        } else if (g_BtlDebugPcFileTblSelect == 2) {
            sprintf(buf, g_MsCdromLcFndPathFmt, g_MsCountryName);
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
    btl.btlSceneTableSize = GetCD()->f14(0);
    Sg_MemSetAlign(0x40);
    btl.btlSceneTable = user_malloc(btl.btlSceneTableSize, 5, g_MsBtlSceneMemLabel, -1);
    MsMemCheckRegist(btl.btlSceneTable, btl.btlSceneTableSize);
    GetCD()->readFile(0, btl.btlSceneTable, 0, 0);
    GetCD()->f8(0);

    btl.ctbBaseTableSize = GetCD()->f14(0xB);
    Sg_MemSetAlign(0x40);
    btl.ctbBaseTable = user_malloc(btl.ctbBaseTableSize, 5, g_MsCtbBaseMemLabel, -1);
    MsMemCheckRegist(btl.ctbBaseTable, btl.ctbBaseTableSize);
    GetCD()->readFile(0xB, btl.ctbBaseTable, 0, 0);
    GetCD()->f8(0);

    btl.aeonMinimumTableSize = GetCD()->f14(0xE);
    Sg_MemSetAlign(0x40);
    btl.aeonMinimumTable = user_malloc(btl.aeonMinimumTableSize, 5, g_MsSumAssMemLabel, -1);
    MsMemCheckRegist(btl.aeonMinimumTable, btl.aeonMinimumTableSize);
    GetCD()->readFile(0xE, btl.aeonMinimumTable, 0, 0);
    GetCD()->f8(0);

    btl.effectFilesSize = GetCD()->f14(0x1C);
    Sg_MemSetAlign(0x40);
    btl.effectFiles = user_malloc(btl.effectFilesSize, 5, g_MsMagicListMemLabel, -1);
    MsMemCheckRegist(btl.effectFiles, btl.effectFilesSize);
    GetCD()->readFile(0x1C, btl.effectFiles, 0, 0);
    GetCD()->f8(0);

    btl.statusTableSize = GetCD()->f14(0x1D);
    Sg_MemSetAlign(0x40);
    btl.statusTable = user_malloc(btl.statusTableSize, 5, g_MsStNumberMemLabel, -1);
    MsMemCheckRegist(btl.statusTable, btl.statusTableSize);
    GetCD()->readFile(0x1D, btl.statusTable, 0, 0);
    GetCD()->f8(0);

    btl.motionBinSize = GetCD()->f14(0x1E);
    Sg_MemSetAlign(0x40);
    btl.motionBin = user_malloc(btl.motionBinSize, 5, g_MsMotBinMemLabel, -1);
    MsMemCheckRegist(btl.motionBin, btl.motionBinSize);
    GetCD()->readFile(0x1E, btl.motionBin, 0, 0);
    GetCD()->f8(0);

    GetCD()->f10(0x2F);
    btl.kaizouTableSize = GetCD()->f14(5);
    Sg_MemSetAlign(0x40);
    btl.kaizouTable = user_malloc(btl.kaizouTableSize, 5, g_MsKaizouMemLabel, -1);
    MsMemCheckRegist(btl.kaizouTable, btl.kaizouTableSize);
    GetCD()->readFile(5, btl.kaizouTable, 0, 0);
    GetCD()->f8(0);

    btl.summonGrowTableSize = GetCD()->f14(6);
    Sg_MemSetAlign(0x40);
    btl.summonGrowTable = user_malloc(btl.summonGrowTableSize, 5, g_MsSumGrowMemLabel, -1);
    MsMemCheckRegist(btl.summonGrowTable, btl.summonGrowTableSize);
    GetCD()->readFile(6, btl.summonGrowTable, 0, 0);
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
    btl.commandQueue.ctbInterval = 1;
    btl.groundHeight = -14.0f;
    btl.firstAttackSet = 0xFF;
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
            func_204B058(btl.fieldIndex, btl.groupIndex, btl.memberIndex, (u32)g_MsDebugBattleLabel >> 16, g_MsDebugBattleLabel & 0xFFFF);
        }
        btl.encountRequest = btl.f25;
    } else {
        btl.encountRequest = 0;
    }
    MsMemCheckSum(0x70000);
    if (btl.debugFull != 0) {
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
    btl.walkAbilityTime = 0;
    btl.walkAbilityInterval = 3.0f;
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
    user_free(btl.btlSceneTable, 5);
    user_free(btl.commandTable, 5);
    user_free(btl.monsterCommand1Table, 5);
    user_free(btl.monsterCommand2Table, 5);
    user_free(btl.autoAbilityTable, 5);
    user_free(btl.aeonMinimumTable, 5);
    user_free(btl.playerTable, 5);
    user_free(btl.p6C, 5);
    user_free(btl.itemTable, 5);
    user_free(btl.effectFiles, 5);
    user_free(btl.statusTable, 5);
    user_free(btl.motionBin, 5);
    user_free(btl.kaizouTable, 5);
    user_free(btl.summonGrowTable, 5);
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
        user_free(btl.sceneBanks[i].handle, 5);
        btl.sceneBanks[i].handle = 0;
    }
}

void MsBtlFreeEffectMem(void) {
    if (btl.effectMemory != 0) {
        user_free(btl.effectMemory, 5);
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
        sprintf(g_MsSoundProjectBase, g_MsSoundDirPathFmt, g_MsCountryName);
        SsSetProjectBase(g_MsSoundProjectBase);
    }
    MsEventEffectFree();
    btl.encountRequest = 0;
    file = MsBtlListCDpos(field, &enc, &grp);
    sz = MsBattleExeSetIndex(flag, file);
    if (sz == 0) {
        return;
    }
    {
        BattleEncounterGroup *e = MsBtlListGroup(field, enc);
        btl.battleMapNo = e->idLow + (e->idHigh << 8);
    }
    if (flag != 0) {
        buf = btl.sceneBanks[0].handle;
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
        BattleSceneBank *bank = &btl.sceneBanks[1];
        bank->bufferSize = sz;
        bank->handle = buf;
    }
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
    btl.centerScale = 0.5f;
    btl.parsedCommandId = 0xFF;
    btl.pendingSystemMessage = -1;
    btl.debugFrameCounter = -1;
    btl.exchangedForSummonId = -1;
    btl.useDeathPosition = 1;
    btl.menuSkipOn = 1;
    btl.specialCameraPauseSaved = 0;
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
    btl.counterOn = 1;
    btl.chrMotionOutStarted = 0;
    btl.noSummonReturn = 0;
    btl.forceActionEndCamera = 0;
    btl.waitPartyDying = 0;
    btl.doublecastActions = 0;
    btl.pendingCameraRequest = 0;
    btl.limitCommand = 0;
    if (FFXGetLang() == 5) {
        btl.gameOverEffect = 0x2C8;
    } else {
        btl.gameOverEffect = 0x29E;
    }
    btl.readEffectId = -1;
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
    btl.f2103 = 0;
    btl.f2104 = 0;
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

int MsBattleLabelExe(int a, int b, int c) {
    int h;
    int b1;
    int b2;

    if (MsBattleGetStatus() == 0 && MsFldGetScene(a, &h, &b1, &b2) != 0) {
        btl.encountRequest = 2;
        btl.fieldIndex = h;
        btl.groupIndex = b1;
        btl.memberIndex = b2;
        btl.startedByScript = b;
        btl.encountKind = c;
    }
    return -1;
}

int MsBattleExeClear(void) {
    s8 v = btl.encountRequest;

    if (btl.f25 == 0) {
        btl.encountRequest = 0;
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
                        Chr *th;
                        int tid;

                        tmp = MsGetChr(pc);
                        th = tmp->chr;
                        tid = tmp->modelId;
                        if (th != 0 && tid == char_id) {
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
                        if (btl.activeParty[j] == c->id) {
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
        btl.commandTableSize = MsGetFileSize(13, 7, 2);
        if (btl.commandTable == 0) {
            Sg_MemSetAlign(0x40);
            btl.commandTable = user_malloc(btl.commandTableSize, 5, g_MsCommandMemLabel, -1);
            MsMemCheckRegist(btl.commandTable, btl.commandTableSize);
        }
        GetCD()->readFile(2, btl.commandTable, 0, 0);
        break;
    case 1:
        btl.playerTableSize = MsGetFileSize(13, 7, 8);
        if (btl.playerTable == 0) {
            Sg_MemSetAlign(0x40);
            btl.playerTable = user_malloc(btl.playerTableSize, 5, g_MsPlyRomMemLabel, -1);
            MsMemCheckRegist(btl.playerTable, btl.playerTableSize);
        }
        GetCD()->readFile(8, btl.playerTable, 0, 0);
        break;
    case 2:
        btl.autoAbilityTableSize = MsGetFileSize(13, 7, 9);
        if (btl.autoAbilityTable == 0) {
            Sg_MemSetAlign(0x40);
            btl.autoAbilityTable = user_malloc(btl.autoAbilityTableSize, 5, g_MsAutoAbilityMemLabel, -1);
            MsMemCheckRegist(btl.autoAbilityTable, btl.autoAbilityTableSize);
        }
        GetCD()->readFile(9, btl.autoAbilityTable, 0, 0);
        break;
    case 3:
        btl.itemTableSize = MsGetFileSize(13, 7, 13);
        if (btl.itemTable == 0) {
            Sg_MemSetAlign(0x40);
            btl.itemTable = user_malloc(btl.itemTableSize, 5, g_MsItemMemLabel, -1);
            MsMemCheckRegist(btl.itemTable, btl.itemTableSize);
        }
        GetCD()->readFile(13, btl.itemTable, 0, 0);
        break;
    case 4:
        id = MsGetFileSize(13, 7, 19);
        if (btl.monsterCommand1Table == 0) {
            Sg_MemSetAlign(0x40);
            btl.monsterCommand1Table = user_malloc(id, 5, g_MsMonMagic1MemLabel, -1);
            MsMemCheckRegist(btl.monsterCommand1Table, id);
        }
        GetCD()->readFile(19, btl.monsterCommand1Table, 0, 0);
        break;
    case 5:
        id = MsGetFileSize(13, 7, 20);
        if (btl.monsterCommand2Table == 0) {
            Sg_MemSetAlign(0x40);
            btl.monsterCommand2Table = user_malloc(id, 5, g_MsMonMagic2MemLabel, -1);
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
        MsMenuReadText(v, 1);
    }
    return r;
}

void MsBtlScriptRecordShift(void) {
    btl.sceneBanks[0] = btl.sceneBanks[1];
    btl.battlePhase = 0;
    btl.sceneBanks[1].handle = 0;
}
