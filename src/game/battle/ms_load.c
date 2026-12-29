/* tu_180 0x1af9e8-0x1b15c8: low; ~Ms (config/tu_map.tsv) */
/* Loads a battle step by step. A state machine, called every frame by the battle process, reads the scene file, the
 * map, models and weapons, monster files, motions and sounds, places the characters, starts the scripts and shows the
 * Preemptive or Ambush message. The second half is a queue of 32 read requests (model, motion, weapon data) that is
 * also used in the middle of a battle, when a character is exchanged or changes weapon or armor. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/field_particle.h"
#include "ffx/battle_party_stats.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_image.h"

int MsBtlReadWeapon(void);
int MsBtlReadMonster(void);
void Mon_LoadAll(void);
void MsBtlReadCueDone(void);

s8 MsSetNoEffectLoad(int flag) {
    s8 old = btl.noEffectLoad;
    btl.noEffectLoad = flag & 1;
    return old;
}

#ifndef FFX_BTL_LEGACY
int MsGetAsiaMode(void) {
#ifdef FFX_TARGET_JP_INTL
    GetCD()->f10(0xD);
    return GetCD()->f14(0x21) != 0 ? -1 : 0;
#else
    return FFXGetAsiaMode();
#endif
}
#endif

void MsDebugFill(int n) {
    if (TODebugGetPadPrintFlag()) {
        if (n < 0) {
            g_MsDebugFillColor = (g_MsDebugFillColor + 1) & 7;
            n = g_MsDebugFillColor;
        }
        Sg_MemRelinkHeap0();
        Sg_DebugFill(n);
    }
}

void MsBtlReadInit(void) {
    g_BtlMonScriptBinCount = 0;
    btl.weaponReadIndex = btl.monsterReadIndex = 0;
    g_MsBtlReadSoundBank = 0;
}

void MsBtlReadCueManage(void);
void MsBtlReadFileDone(CdReadRequest *req);
int AtelIsCallbackQue(void);
int MsBattleExeSetIndex(int, int);
void FlushCache(int);
void yiBattleMapReadNB(int, int);
void yiFieldMapReadNB(int, int);
int yiGetRenderStatus(void);
void MsCalcChrDirAll(void);
int MsGetFirstAttack(int);
void SndSetReverbPlaySwitch(int);
int MsAtelRequestCamera(int tag, int source, int first, int second, int restore, int flags, Actor *caller, int *same);
int MsSetChrVisibleEvent(int, int);
int MsPlaceMonsters(void);
u8 MsBtlReadCueLevel(void);
void MsBtlReadScene(int soundBank);
int MsMessageCueRegist(int, int, int, int, int);
int MsSEPtransCheck(void);
int MsCheckHitTerminateAll(void);
int func_0010AE48(void);
s32 MsAtelRequestSystemCheckExe(int, int, Actor *, int *);

extern int g_MsMonIconCount14;
extern int g_MsMonIconCount15;
extern int g_MsMonIconCount16;
void MsBtlReadCueRegist(int type, int chrId, int ownerId, int fileId, int action);

void MsBtlReadManage(void)
{
    BattleSceneBank *s;
    int i;
    BtlChr *c;
    int id;

    if (btl.readDelayOn != 0 && (s8)btl.readDelay != 0) {
        btl.readDelay--;
        return;
    }
    s = &btl.sceneBanks[1];
    switch (btl.battlePhase) {
    case 4:
        if (AtelIsCallbackQue() != 0) {
            break;
        }
        btl.battlePhase = 5;
    case 5:
        {
            void *p = s->handle;
            btl.battlePhase = 6;
#if defined(FFX_BTL_EARLY) || defined(FFX_TARGET_OCT26)
            GetCD()->f10(0xE);
#else
            MsBattleExeSetIndex(btl.f2109, btl.battleSceneFile);
#endif
            GetCD()->readFile(btl.battleSceneFile, p, MsBtlReadFileDone, 0);
        }
        break;
    case 7:
        FlushCache(0);
        if (MsBtlReadSetScene() != 10) {
        case 8:
            btl.battlePhase = 9;
            btl.placeChrsOnRead = 1;
            {
                int fld = (u16)btl.battleMapNo & 0x3FF;
                if ((u16)btl.battleMapNo & 0x400) {
                    yiBattleMapReadNB(fld, 0);
                } else {
                    yiFieldMapReadNB(fld, 0);
                }
            }
            break;
        case 9:
            if ((yiGetRenderStatus() & 0x20) != 0) {
                break;
            }
            if ((yiGetRenderStatus() & 0x40) != 0) {
                break;
            }
            btl.battlePhase = 10;
        case 10:
        }
        btl.startReady = 1;
        MsCalcChrDirAll();
        btl.firstAttackMode = MsGetFirstAttack(0x20);
        MsAtelRegist(0, btl.encounterName, btl.sceneBanks[0].script);
        MsAtelRegist(0, btl.encounterName, s->script);
        MsAtelSetUp(0);
        if (btl.firstAttackSet != 0xFF) {
            btl.firstAttackMode = btl.firstAttackSet;
        }
        SndSetReverbPlaySwitch(btl.sceneBanks[1].scene->b1 == 1);
#ifndef FFX_TARGET_JP
        if ((u32)g_SaveData.menu.battleCount < 0xFFFFFFFU && btl.battleType != 2) {
            g_SaveData.menu.battleCount++;
        }
#endif
        MsAtelRequestCamera(0, 0xFF, 0x18, 0xFFFF, 0, 1, 0, 0);
        btl.readDelay = 0x3C;
        for (i = 0; i < 18; i++) {
            c = MsGetChr(i);
            MsSetChrVisibleEvent(i, 0);
            if (c->participation.bytes.active == 0) {
                MsSetChrVisibleAppear(i, 0);
            } else {
                MsSetMotion(i, 0x3F, 0, 0, 1, 0, 0);
            }
        }
        if (btl.placeChrsOnRead != 0) {
            MsPlaceMonsters();
        }
        btl.battlePhase = 11;
    case 11:
        for (i = 0; i < 18; i++) {
            c = MsGetChr(i);
            id = c->id;
            if (c->participation.bytes.active != 0) {
                btlgetdata.present[id] = 1;
                MsBtlReadCueRegist(0, id, id, c->modelId, 1);
            }
        }
        for (i = 0; i < 18; i++) {
            c = MsGetChr(i);
            id = c->id;
            if (c->participation.bytes.active != 0) {
                MsBtlReadCueRegistChrWeapon(id, 3);
            }
        }
        btl.battlePhase = 12;
    case 12:
        if (MsBtlReadCueLevel() != 0) {
            break;
        }
        MsAtelRequestCamera(0, 0xFF, 0x75, 0xFFFF, 0, 1, 0, 0);
        btl.readDelay = 0x3C;
        MsBtlReadMonster();
        break;
    case 14:
        g_MsMonIconCount14 = 0;
        g_MsMonIconCount15 = 0;
        g_MsMonIconCount16 = 0;
        for (i = 0; i < 8; i++) {
            id = i + 20;
            c = MsGetChr(id);
            if (c->chrNum != 0xFFFF && ((s8 *)c)[0x24] != 0) {
                s32 model = c->modelId;
                s32 motionGroup = c->motionGroupId;
                MsBtlReadCueRegist(0, id, id, model, 0);
                MsBtlReadCueRegist(2, id, id, motionGroup, 3);
            }
        }
        btl.battlePhase = 15;
        break;
    case 15:
        if (MsBtlReadCueLevel() != 0) {
            break;
        }
        MsAtelRequestCamera(0, 0xFF, 0x76, 0xFFFF, 0, 1, 0, 0);
        btl.readDelay = 0x3C;
        btl.battlePhase = 16;
    case 16:
        btl.battlePhase = 17;
        MsBtlReadScene(s->scene->soundBank);
        break;
    case 19:
        for (i = 0; i < 18; i++) {
            c = MsGetChr(i);
            id = c->id;
            if (c->participation.bytes.active != 0) {
                MsBtlReadCueRegist(2, id, id, c->motionGroupId, 2);
            }
        }
        btl.battlePhase = 20;
    case 20:
        if (MsBtlReadCueLevel() != 0) {
            break;
        }
        btl.battlePhase = 21;
    case 21:
        switch (btl.firstAttackMode) {
        case 0:
            break;
        case 1:
            MsMessageCueRegist(BTL_MSG_PREEMPTIVE, 0, 0, 0x11, 0x19);
            break;
        case 2:
            MsMessageCueRegist(BTL_MSG_AMBUSH, 0, 0, 0x11, 0x19);
            break;
        }
        btl.battlePhase = 22;
    case 22:
        if (btl.messages.drawResult != 0) {
            break;
        }
        if (MsSEPtransCheck() != 0) {
            break;
        }
        if (MsCheckHitTerminateAll() != 0) {
            break;
        }
        func_0010AE48();
        btl.battlePhase = 1;
        btl.mainPhaseStarted = 1;
        MsAtelRequestSystemCheckExe(5, 1, 0, 0);
        MsAtelRequestCamera(0, 0xFF, 0x7C, 0xFFFF, 0, 1, 0, 0);
        break;
    }
    MsBtlReadCueManage();
}

void MsBtlReadFileDone(CdReadRequest *req) {
    g_BtlStatus = 7;
}

void func_20471E0(void);
void MsActionInit(void);
void MsSetRamChrData(void);
void MsBtlBridgeEvent2Btl(void);
void AtelEventRemoveForBattle(int v);
extern char g_MsMonDataMemLabel[];
void MsBtlReadMonsterDone(CdReadRequest *req);

#ifdef FFX_TARGET_SEP28
extern char g_MsSceneMessageFmt[], g_MsSceneLandFmt[], g_MsSceneWaterFmt[];
#endif

int MsBtlReadSetScene(void) {
    s8 flag = btl.f2109;
    BattleSceneBank *s = &btl.sceneBanks[1];
    MsSceneHeader *p = s->handle;
    int messageOffset;
    int transferOffset;
    int next;

    s->script = (ScrBlobQ *)((u8 *)p + p->scriptOffset);
    s->requests = (MsAtelRequestTable *)((u8 *)p + p->requestOffset);
    s->scene = (BattleSceneConfig *)((u8 *)p + p->flagsOffset);
    s->data = (u8 *)p + p->dataOffset;
    s->messages = 0;
    s->transferData = 0;
    messageOffset = p->messageOffset;
    transferOffset = p->transferOffset;
#ifndef FFX_BTL_EARLY
#ifdef FFX_TARGET_OCT26
    if (MsGetSaveConfigEnglish() != 0) {
#else
    if (flag == 0 && MsGetSaveConfigEnglish() != 0) {
#endif
        messageOffset = p->alternateMessageOffset;
        transferOffset = 0;
    }
#endif
    if (messageOffset != 0) {
        s->messages = (BattleTextOffset *)((u8 *)p + messageOffset);
#ifdef FFX_TARGET_JP
        if (transferOffset != 0) {
#else
        if (transferOffset != 0 && flag == 0) {
#endif
            u8 *ptr = (u8 *)p + transferOffset;
            s->transferData = ptr;
            TOFTCTransfer(ptr);
        }
    }
#ifdef FFX_TARGET_SEP28
    printf(g_MsSceneMessageFmt, messageOffset, transferOffset, btl.sceneBanks[0].messages, flag);
#endif
    s->actorCount = s->requests->actorCount;
    btl.underwater = s->scene->mode;
#ifdef FFX_TARGET_SEP28
    if (btl.underwater == 0) {
        printf(g_MsSceneLandFmt);
    } else {
        printf(g_MsSceneWaterFmt);
    }
#endif
    if (flag == 0 && FFXIsDebug() != 0) {
        func_20471E0();
    }
    next = 0;
    if (flag == 0) {
        MsActionInit();
        MsSetRamChrData();
        MsPushBtlPosAll();
#ifdef FFX_TARGET_JP
        if ((u32)g_SaveData.menu.battleCount < 0xFFFFFFFU) {
            g_SaveData.menu.battleCount++;
        }
#endif
        MsBtlBridgeEvent2Btl();
        AtelEventRemoveForBattle(btl.battleMapNo);
        Sg_SetPlayer(0);
        Sg_IdSetEffectTableIndex(1);
        if (AtelGetNowEventJumpMapNo() != btl.battleMapNo) {
            next = 8;
        } else {
            next = 10;
        }
    }
    btl.battlePhase = next;
    return next;
}

#ifdef FFX_TARGET_SEP28
extern char g_MsMonsterFileMissingFmt[];
extern char g_MsMonsterFileSharedFmt[];
extern char g_MsMonsterFileReadFmt[];
extern char g_MsMonsterAttachFmt[];
extern char g_MsWeaponReadFileFmt[];
extern char g_MsFootReadFileFmt[];
extern char g_MsPlayerReadModelFmt[];
extern char g_MsPlayerReadFmt[];
extern char g_MsMonsterRegistEndFmt[];
#endif

int MsBtlReadMonster(void) {
    int i = (s8)btl.monsterReadIndex;
    CdReadArgs callback;

    btl.battlePhase = 0xD;
    for (; i < 8; i++) {
        BtlChr *m = MsGetMon(i);
        if (m->chrNum != 0xFFFF) {
            int id;
            int sz;
            GetCD()->f10(0x10);
            id = MsGetChrID(m);
            sz = GetCD()->f14(id);
#ifdef FFX_TARGET_SEP28
            if (sz == 0) {
                printf(g_MsMonsterFileMissingFmt, id, GetCD()->fileName.pc(id));
            } else {
#else
            if (sz != 0) {
#endif
                void *buf = 0;
                int j;
                for (j = 0; j < i; j++) {
                    BtlChr *other = MsGetMon(j);
                    void *sharedFile;
                    if (other->chrNum == m->chrNum && (sharedFile = other->file.buffer) != 0) {
                        m->ownsResources = 0;
                        m->ownerId = j + 20;
                        buf = sharedFile;
#ifdef FFX_TARGET_SEP28
                        printf(g_MsMonsterFileSharedFmt, m->chrNum, i, j);
#endif
                        break;
                    }
                }
                if (buf == 0) {
                    Sg_MemSetAlign(0x40);
                    buf = user_malloc(sz, 5, g_MsMonDataMemLabel, -1);
                    callback.key = i;
                    m->file.buffer = buf;
                    btl.monsterReadIndex = i + 1;
#ifdef FFX_TARGET_SEP28
                    printf(g_MsMonsterFileReadFmt, id, GetCD()->fileName.pc(id), m->scriptActorCount, m->scriptBin, m, buf);
#endif
                    GetCD()->readFile(id, buf, MsBtlReadMonsterDone, &callback);
                    return -1;
                } else {
                    m->file.buffer = buf;
                    Mon_AttachData(i);
                }
            }
        }
    }
    Mon_LoadAll();
    btl.battlePhase = 0xE;
    return 0;
}

void MsBtlReadMonsterDone(CdReadRequest *req) {
    Mon_AttachData(req->user.battle.id);
    MsBtlReadMonster();
}

void Mon_AttachData(int id) {
    BtlChr *c = MsGetMon(id);
    BattleMonsterFile *h = c->file.monsterFile;
    int sections = h->sectionCount;

#ifdef FFX_TARGET_SEP28
    printf(g_MsMonsterAttachFmt, c->id, c->modelId);
#endif

    c->battleScript = (ScrBlobQ *)((u8 *)h + h->scriptOffset);
    c->requests = (MsAtelRequestTable *)((u8 *)h + h->requestsOffset);
    c->monsterData[0] = (MonsterData *)((u8 *)h + h->dataOffset);
#ifndef FFX_BTL_EARLY
    c->monsterData[1] = (MonsterData *)((u8 *)h + h->alternateDataOffset);
#endif
    if (c->ownsResources != 0) {
        int off = h->soundOffset;

        if (sections >= 7 && off != 0) {
            MsRegistSEdata(c, (u8 *)h + off);
        }
    }
    c->scriptActorCount = c->requests->actorCount;
    c->scriptBin = g_BtlMonScriptBinCount;
    g_BtlMonScriptBinCount++;
}

extern char g_MsMonsterNameFmt[];
void MsCheckStatus(void);
void MsSetRamMonData(void);
int MsSetFirstCTB(int v);
void MsMonShuffleVariants(void);

void Mon_LoadAll(void) {
    char name[0x10];
    int scripts = 0;
    int i = 0;

    MsSetRamMonData();
    do {
        BtlChr *c = MsGetMon(i);

        if (c->file.buffer != 0) {
            scripts++;
            sprintf(name, g_MsMonsterNameFmt, c->chrNum & 0x3FF);
            MsAtelRegist(1, name, c->battleScript);
        }
        i++;
    } while (i < 8);
    if (scripts > 0) {
        btl.chrScriptsReady = 1;
        MsAtelSetUp(1);
    }
    MsMonShuffleVariants();
    MsSetFirstCTB(btl.firstAttackMode);
    MsCheckStatus();
}

void MsMonShuffleVariants(void) {
    u8 appearanceCounts[16];
    int i;

    for (i = 20; i < 28; i++) {
        BtlChr *c = MsGetChr(i);
        if (c->inUse != 0 && c->ownsResources != 0) {
            int count = 1;
            int j;
            for (j = i + 1; j < 28; j++) {
                if (i == MsGetChr(j)->ownerId) {
                    count++;
                }
            }
            if (count >= 2) {
                for (j = 0; j < count; j++) {
                    appearanceCounts[j] = j * 8 + (brnd(MsGetRndChr(i, 0)) & 3);
                }
                for (j = i; j < 28; j++) {
                    BtlChr *t = MsGetChr(j);
                    if (i == t->ownerId) {
                        int idx = brnd(MsGetRndChr(j, 0)) % count;
                        int k;
                        count--;
                        t->appearCount = appearanceCounts[idx];
                        for (k = idx; k < count; k++) {
                            appearanceCounts[k] = appearanceCounts[k + 1];
                        }
                    }
                }
            }
        }
    }
}

void MsCDreadWeaponDone(CdReadRequest *req) {
    int mode = req->user.battle.mode;
    MsAttachWeaponData(req->user.battle.id);
    switch (mode) {
    case 0:
        MsBtlReadWeapon();
        break;
    case 2:
        MsBtlReadCueDone();
        break;
    }
}

int MsCDreadWeapon(int id, BtlChr *c, int mode) {
    CdReadArgs callback;

    if (c->file.buffer == 0) {
        int file;
        int sz;
        void *buf;

        int group, variant;

        if (id < 7) {
            int base;
            GetCD()->f10(0x28);
            variant = (u8)MsGetSaveWeapon(c->params.equipmentIds[0], 0)->model;
            group = variant / 10;
            variant %= 10;
            base = group * 8 - 1;
            file = base + variant;
        } else {
            group = id - 7;
            variant = 0;
            file = group;
            GetCD()->f10(0x2B);
        }
        sz = GetCD()->f14(file);
        Sg_MemSetAlign(0x40);
        buf = user_malloc(sz, 5, g_MsReadWeaponMemLabel, id);
        callback.key = id;
        c->file.buffer = buf;
        callback.value = mode;
#ifdef FFX_TARGET_SEP28
        printf(g_MsWeaponReadFileFmt, GetCD()->fileName.pc(file), GetCD()->f14(file), id, group, variant);
#endif
        GetCD()->readFile(file, buf, MsCDreadWeaponDone, &callback);
        return 0;
    } else {
        MsAttachWeaponData(id);
        return -1;
    }
}

int MsBtlReadWeapon(void) {
    int i = (s8)btl.weaponReadIndex;
    btl.battlePhase = 0x12;
    for (; i < 0x12; i++) {
        BtlChr *c = MsGetChr(i);
        if (i < 0x12 && c->participation.bytes.active != 0) {
            if (MsCDreadWeapon(i, c, 0) == 0) {
                btl.weaponReadIndex = i + 1;
                return -1;
            }
        }
    }
    btl.battlePhase = 0x13;
    return 0;
}

void MsAttachWeaponData(int id) {
    BtlChr *c = MsGetChr(id);
    BattleSoundBank *p = c->file.soundBank;
    s8 ownsResources = c->ownsResources;
    int sections = p->sectionCount;

    if (ownsResources != 0) {
        int off;
        if (c->effectResource == 0) {
            off = p->extraOffset;
            if (sections < 3 || off == 0) {
                c->effectResource = 0;
            } else {
                struct Oef2Hdr *ptr = (struct Oef2Hdr *)((u8 *)p + off);
                c->effectResource = ptr;
                MsEffectWeaponInit(ptr, id);
            }
        }
        off = p->soundOffset;
        if (sections >= 2 && off != 0) {
            MsRegistSEdata(c, (u8 *)p + off);
        }
    }
}

void MsBtlReadSceneDone(CdReadRequest *req);

void MsBtlReadScene(int soundBank) {
    int sz;

    GetCD()->f10(0x29);
    sz = GetCD()->f14(soundBank);
    Sg_MemSetAlign(0x40);
    g_MsBtlReadSoundBank = user_malloc(sz, 5, g_MsFootDataMemLabel, -1);
    GetCD()->readFile(soundBank, g_MsBtlReadSoundBank, MsBtlReadSceneDone, 0);
#ifdef FFX_TARGET_SEP28
    printf(g_MsFootReadFileFmt, soundBank, GetCD()->fileName.pc(soundBank));
#endif
}

void MsBtlReadSceneDone(CdReadRequest *req) {
    BattleSoundBank *p = g_MsBtlReadSoundBank;
    int off = p->soundOffset;

    if (p->sectionCount >= 2 && off != 0) {
        MsRegistSEdata(0, (u8 *)p + off);
    } else {
        MsBtlReadSceneFree();
    }
    MsBtlReadWeapon();
}

void MsBtlReadSceneFree(void) {
    if (g_MsBtlReadSoundBank != 0) {
        user_free(g_MsBtlReadSoundBank, 5);
        g_MsBtlReadSoundBank = 0;
    }
}

void MsBtlReadPlayerModelProcess(int id) {
    int model = MsGetChr(id)->modelId;
    MsBtlChrRegist(id, model);
    MsStatusEffectCheck(id);
#ifdef FFX_TARGET_SEP28
    printf(g_MsPlayerReadModelFmt, id, model);
#endif
}


void MsBtlReadPlayerProcess(int id, int mode) {
    float pos[4];
    BtlChr *c = MsGetChr(id);
    int mot;
    int model;
    Chr *chr;

    c->motionReady = 1;
    c->specialWeaponMotionPending = 0;
#ifndef FFX_TARGET_JP
    c->opacity = 1.0f;
    c->params.shownStatusColor = -1;
#endif
    MsEffectResetMotionDisable(c);
    model = c->modelId;
    if (mode != 2) {
        MsBtlChrRegist(id, model);
    }
    chr = c->chr;
    if (id < 8) {
        op_et_bindeff2(chr);
    }
    MsActionRequest(id, 0xFF, 5, 0, 2, 0);
    mot = 0x31;
    MsSetMotion(id, 0x27, 0, 0, 1, 0, 0);
    switch (mode) {
    case 10:
        c->currentMotion = 0xFF;
        mot = 0x39;
        c->motionSpeedNormal = 0xFFFF;
        break;
    case 6:
        c->directionChangeFlag = 1;
        c->currentMotion = 0xFF;
        c->motionSpeedNormal = 0xFFFF;
        mot = 0x32;
        MsGetChrEscapePos(id, pos);
        MsSetChrPosReset(id, pos);
        break;
    case 8:
        c->currentMotion = 0xFF;
        mot = 0;
        msSetChrBodyHit(c, 2, 0);
        MsGetChrBtlPos(id, pos);
        MsSetChrPosReset(id, pos);
        break;
    }
    if (mode != 8) {
        MsStatusEffectCheck(id);
    }
    c->weakMotion = 0;
    MsSetChrWeak(id, -1);
    if (c->condition.bytes.stone != 0) {
        c->adjustPos = 0;
        if (mode == 10) {
            MsSetChrVisibleAppear(id, 0);
        }
    } else {
        c->adjustPos = MsCheckBtlPos(id, c, c->gravityMode);
        MsSetMotion(id, mot, 0, 0, 1, 0, 0);
    }
#ifdef FFX_TARGET_SEP28
    printf(g_MsPlayerReadFmt, id, model, c->systemMotionType, c->gravityMode, c->adjustPos);
#endif
}

void MsBtlReadMonsterProcess(int id, int mode) {
    BtlChr *c = MsGetChr(id);
    int model = c->modelId;
#ifdef FFX_TARGET_SEP28
    int motion = c->motionGroupId;
#endif
    if (c->chrNum != 0xFFFF && c->modelOn != 0) {
        int mot;
        c->motionReady = 1;
        MsEffectResetMotionDisable(c);
        if (c->ctbListOn != 0) {
            switch (c->params.iconType) {
            case 0x14:
                c->params.iconNumber = g_MsMonIconCount14;
                g_MsMonIconCount14++;
                break;
            case 0x15:
                c->params.iconNumber = g_MsMonIconCount15;
                g_MsMonIconCount15++;
                break;
            case 0x16:
                c->params.iconNumber = g_MsMonIconCount16;
                g_MsMonIconCount16++;
                break;
            case 0x17:
                c->params.iconNumber = 0;
                break;
            default:
                c->params.iconNumber = 1;
                break;
            }
        }
        MsBtlChrRegist(id, model);
        MsActionRequest(id, 0xFF, 5, 0, 2, 0);
        MsSetMotion(id, 0x27, 0, 0, 1, 0, 0);
        if (c->appearMotionFlag & 2) {
            c->currentMotion = 0xFF;
            c->hitTerminateFlag = 1;
            mot = 0x31;
        } else {
            MsSetChrTransparentVisible(id, 0.0f, 1.0f, 8, c->appearInvisibleFlag);
            mot = 0;
        }
        MsSetMotion(id, mot, 0, 0, 1, 0, 0);
        MsStatusEffectCheck(id);
#ifdef FFX_TARGET_SEP28
        printf(g_MsMonsterRegistEndFmt, id, c->chrNum, (u8)model, (u8)motion);
#endif
    }
}

int MsCheckHitTerminateAll(void) {
    GameState *g = &btl;
    int i;

    for (i = 0; i < 31; i++) {
        if (MsGetChr(i)->hitTerminateFlag != 0) {
            g->effects.bytes.actorId = i;
            g->effects.bytes.effectId = 0xD0;
            return -1;
        }
    }
    return 0;
}

int MsPlaceMonsters(void) {
    int n = 0;
    int i;
    BtlChr *c;
    Chr *chr;
    float position[3];
    for (i = 20; i < 28; i++) {
        c = MsGetChr(i);
        chr = c->chr;
        if (chr != 0) {
            MsGetChrBtlPos(i, position);
            n++;
            Ch_SetHideEvent(chr, 0);
            Ch_SetPos3(chr, position[0], position[1], position[2]);
            if (c->appearSet == 0) {
                MsSetChrVisibleAppear(i, 0);
            }
        }
    }
    return n;
}

u8 MsBtlReadCueLevel(void) {
    return g_BtlReadCueCount;
}

int ChN_ReadSystemMGRPsync(int id, int systemMotionType);
void *MsBtlWeaponRegist(int chr_id, int readPending, int slot);
int MsGetSaveWeaponModel(int id);
BtlChr *MsGetWeapon(int id, int slot);
int MsBtlReadCueRegistWeapon(int id);
void MsBtlReadCueRegist(int type, int chrId, int ownerId, int fileId, int action);

void MsBtlReadCueManage(void)
{
    int cont;

    if (btl.readCueCount == 0) {
        return;
    }
    cont = 1;
    do {
        int idx = btl.readCueHead;
        BattleReadCue *q = &btl.readCues[idx];
        int id = q->chrId;
        BtlChr *c = MsGetChr(id);

        switch (q->state) {
        case 0:
            switch (q->type) {
            case 0:
                if (c->chr != 0) {
                    q->state = 2;
                } else {
                    Ch_DataRead(q->fileId);
                    q->state = 1;
                }
                break;
            case 1:
                break;
            case 2:
                if (c->ownsResources != 0 && q->fileId != 0) {
                    ChN_ReadSystemMGRPstart(q->fileId, c->systemMotionType);
                    q->state = 1;
                } else {
                    q->state = 2;
                }
                break;
            case 3:
                if (MsCDreadWeapon(id, c, 2) == 0) {
                    q->state = 1;
                    cont = 0;
                } else {
                    q->state = 2;
                }
                break;
            }
            break;
        case 1:
            switch (q->type) {
            case 0:
                if (Ch_DataReadSync(q->fileId) != 0) {
                    cont = 0;
                } else {
                    q->state = 2;
                }
                break;
            case 1:
                cont = 0;
                break;
            case 2:
                if (ChN_ReadSystemMGRPsync(q->fileId, c->systemMotionType) != 0) {
                    cont = 0;
                } else {
                    q->state = 2;
                }
                break;
            case 3:
                cont = 0;
                break;
            }
            break;
        case 2:
            {
                BtlChr *owner;
                int mode;
                if (q->type == 2 && q->fileId != 0) {
                    ChN_ReadSystemMGRP(q->fileId, c->systemMotionType);
                }
                mode = q->action;
                owner = MsGetChr(q->ownerId);
                switch (mode) {
                case 1:
                    MsBtlReadPlayerModelProcess(id);
                    break;
                case 2:
                case 6:
                case 8:
                case 10:
                    MsBtlReadPlayerProcess(id, mode);
                    break;
                case 3:
                case 7:
                    MsBtlReadMonsterProcess(id, mode);
                    break;
                case 4:
                    MsBtlWeaponRegist(q->ownerId, owner->readPending, 0);
                    owner->readPending = 0;
                    break;
                case 5:
                    MsBtlWeaponRegist(q->ownerId, owner->readPending, 1);
                    owner->readPending = 0;
                    break;
                case 0:
                case 9:
                    break;
                }
                btl.readCueHead = (idx + 1) % 32;
                btl.readCueCount--;
                if (btl.readCueCount == 0) {
                    cont = 0;
                }
            }
            break;
        }
    } while (cont != 0);
}

void MsBtlReadCueRegist(int type, int chrId, int ownerId, int fileId, int action) {
    if (btl.readCueCount < 0x20) {
        BattleReadCue *q = &btl.readCues[(btl.readCueHead + btl.readCueCount) % 32];

        q->type = type;
        q->chrId = chrId;
        q->ownerId = ownerId;
        q->fileId = fileId;
        q->action = action;
        q->state = 0;
        q->w8 = 0;
        btl.readCueCount++;
        MsBtlReadCueManage();
    }
}

int MsBtlReadCueRegistWeapon(int id) {
    u16 *p;
    u16 v;
    int r = 0;
    for (p = g_MsBtlReadCueWeaponModels; (v = *p) != 0; p++) {
        if (id == v) {
            r = 1;
            break;
        }
    }
    return r;
}

#ifdef FFX_TARGET_SEP28
extern char g_MsWeaponMotionFmt[], g_MsWeaponModelFmt[];
#endif

void MsBtlReadCueRegistChrWeapon(int id, int mask)
{
    u8 *p = MsGetChr(id)->params.equipmentIds;
    int i;

    for (i = 0; i < 2; i++) {
        if ((mask >> i) & 1) {
            int model = MsGetSaveWeaponModel(p[i]);
            if (model != 0) {
                u32 *wpn = (u32 *)MsGetWeapon(id, i);
                if (MsBtlReadCueRegistWeapon(model) != 0) {
#ifdef FFX_TARGET_SEP28
                    printf(g_MsWeaponMotionFmt, id, i, model);
#endif
                    wpn[2] = model;
                    MsBtlReadCueRegist(0, id + 0x1F + i * 0x1F, id, model, 0);
                    MsBtlReadCueRegist(2, id + 0x1F + i * 0x1F, id, model, i + 4);
                } else {
#ifdef FFX_TARGET_SEP28
                    printf(g_MsWeaponModelFmt, id, i, model);
#endif
                    wpn[2] = 0;
                    MsBtlReadCueRegist(0, id + 0x1F + i * 0x1F, id, model, i + 4);
                }
            }
        }
    }
}

void MsBtlReadCueDone(void) {
    if (btl.readCueCount != 0) {
        btl.readCues[btl.readCueHead].state = 2;
    }
}

#ifndef FFX_PARTIAL_EE
/* MsDebugFill cycles through eight fill colors for a negative request. */
s32 g_MsDebugFillColor PAL_DATA("ms_debug_fill_color") = 0;

/* MsBtlReadCueRegistWeapon checks model IDs up to the zero sentinel. */
u16 g_MsBtlReadCueWeaponModels[] PAL_DATA("ms_weapon_models") = {
    0x4033, 0x4034, 0x4035, 0x4036, 0x4037, 0x4038, 0x3017, 0,
};
#endif
