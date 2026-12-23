/* tu_180 0x1af9e8-0x1b15c8: low; ~Ms (config/tu_map.tsv) */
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

s8 func_001AF9E8(int flag) {
    s8 old = D_003172F0.noEffectLoad;
    D_003172F0.noEffectLoad = flag & 1;
    return old;
}

int MsGetAsiaMode(void) {
    return FFXGetAsiaMode();
}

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
    D_003172F0.weaponReadIndex = D_003172F0.monsterReadIndex = 0;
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
int MsAtelRequestCamera(int a, int b, int c, int d, int e, int f, Actor *g, int *h);
int MsSetChrVisibleEvent(int, int);
int MsPlaceMonsters(void);
u8 MsBtlReadCueLevel(void);
void MsBtlReadScene(int arg);
int MsMessageCueRegist(int, int, int, int, int);
int MsSEPtransCheck(void);
int MsCheckHitTerminateAll(void);
void func_0010AE48(void);
s32 MsAtelRequestSystemCheckExe(int, int, Actor *, int *);

extern int g_MsMonIconCount14;
extern int g_MsMonIconCount15;
extern int g_MsMonIconCount16;
void MsBtlReadCueRegist(int a, int b, int c, int d, int e);

void MsBtlReadManage(void)
{
    BattleSceneBank *s;
    int i;
    BtlChr *c;
    int id;

    if (D_003172F0.readDelayOn != 0 && (s8)D_003172F0.readDelay != 0) {
        D_003172F0.readDelay--;
        return;
    }
    s = &D_003172F0.sceneBanks[1];
    switch (D_003172F0.battlePhase) {
    case 4:
        if (AtelIsCallbackQue() != 0) {
            break;
        }
        D_003172F0.battlePhase = 5;
    case 5:
        {
            void *p = s->handle;
            D_003172F0.battlePhase = 6;
            MsBattleExeSetIndex(D_003172F0.f2109, D_003172F0.battleSceneFile);
            GetCD()->readFile(D_003172F0.battleSceneFile, p, MsBtlReadFileDone, 0);
        }
        break;
    case 7:
        FlushCache(0);
        if (MsBtlReadSetScene() != 10) {
        case 8:
            D_003172F0.battlePhase = 9;
            D_003172F0.placeChrsOnRead = 1;
            {
                int fld = (u16)D_003172F0.battleMapNo & 0x3FF;
                if ((u16)D_003172F0.battleMapNo & 0x400) {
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
            D_003172F0.battlePhase = 10;
        case 10:
        }
        D_003172F0.startReady = 1;
        MsCalcChrDirAll();
        D_003172F0.firstAttackMode = MsGetFirstAttack(0x20);
        MsAtelRegist(0, D_003172F0.encounterName, D_003172F0.sceneBanks[0].script);
        MsAtelRegist(0, D_003172F0.encounterName, s->script);
        MsAtelSetUp(0);
        if (D_003172F0.firstAttackSet != 0xFF) {
            D_003172F0.firstAttackMode = D_003172F0.firstAttackSet;
        }
        SndSetReverbPlaySwitch(D_003172F0.sceneBanks[1].scene->b1 == 1);
        if ((u32)g_SaveData.menu.battleCount < 0xFFFFFFFU && D_003172F0.battleType != 2) {
            g_SaveData.menu.battleCount++;
        }
        MsAtelRequestCamera(0, 0xFF, 0x18, 0xFFFF, 0, 1, 0, 0);
        D_003172F0.readDelay = 0x3C;
        for (i = 0; i < 18; i++) {
            c = MsGetChr(i);
            MsSetChrVisibleEvent(i, 0);
            if (c->participation.bytes.active == 0) {
                MsSetChrVisibleAppear(i, 0);
            } else {
                MsSetMotion(i, 0x3F, 0, 0, 1, 0, 0);
            }
        }
        if (D_003172F0.placeChrsOnRead != 0) {
            MsPlaceMonsters();
        }
        D_003172F0.battlePhase = 11;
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
        D_003172F0.battlePhase = 12;
    case 12:
        if (MsBtlReadCueLevel() != 0) {
            break;
        }
        MsAtelRequestCamera(0, 0xFF, 0x75, 0xFFFF, 0, 1, 0, 0);
        D_003172F0.readDelay = 0x3C;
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
                s32 f04 = c->modelId;
                s32 f08 = c->motionGroupId;
                MsBtlReadCueRegist(0, id, id, f04, 0);
                MsBtlReadCueRegist(2, id, id, f08, 3);
            }
        }
        D_003172F0.battlePhase = 15;
        break;
    case 15:
        if (MsBtlReadCueLevel() != 0) {
            break;
        }
        MsAtelRequestCamera(0, 0xFF, 0x76, 0xFFFF, 0, 1, 0, 0);
        D_003172F0.readDelay = 0x3C;
        D_003172F0.battlePhase = 16;
    case 16:
        D_003172F0.battlePhase = 17;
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
        D_003172F0.battlePhase = 20;
    case 20:
        if (MsBtlReadCueLevel() != 0) {
            break;
        }
        D_003172F0.battlePhase = 21;
    case 21:
        switch (D_003172F0.firstAttackMode) {
        case 0:
            break;
        case 1:
            MsMessageCueRegist(BTL_MSG_PREEMPTIVE, 0, 0, 0x11, 0x19);
            break;
        case 2:
            MsMessageCueRegist(BTL_MSG_AMBUSH, 0, 0, 0x11, 0x19);
            break;
        }
        D_003172F0.battlePhase = 22;
    case 22:
        if (D_003172F0.messages.drawResult != 0) {
            break;
        }
        if (MsSEPtransCheck() != 0) {
            break;
        }
        if (MsCheckHitTerminateAll() != 0) {
            break;
        }
        EE_PROTO(int (*)(void), func_0010AE48)();
        D_003172F0.battlePhase = 1;
        D_003172F0.mainPhaseStarted = 1;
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

int MsBtlReadSetScene(void) {
    s8 flag = D_003172F0.f2109;
    BattleSceneBank *s = &D_003172F0.sceneBanks[1];
    MsSceneHeader *p = s->handle;
    int off1;
    int off2;
    int next;

    s->script = (ScrBlobQ *)((u8 *)p + p->scriptOffset);
    s->requests = (MsAtelRequestTable *)((u8 *)p + p->requestOffset);
    s->scene = (BattleSceneConfig *)((u8 *)p + p->flagsOffset);
    s->data = (u8 *)p + p->dataOffset;
    s->messages = 0;
    s->transferData = 0;
    off1 = p->messageOffset;
    off2 = p->transferOffset;
    if (flag == 0 && MsGetSaveConfigEnglish() != 0) {
        off1 = p->alternateMessageOffset;
        off2 = 0;
    }
    if (off1 != 0) {
        s->messages = (BattleTextOffset *)((u8 *)p + off1);
        if (off2 != 0 && flag == 0) {
            u8 *ptr = (u8 *)p + off2;
            s->transferData = ptr;
            TOFTCTransfer(ptr);
        }
    }
    s->actorCount = s->requests->actorCount;
    D_003172F0.underwater = s->scene->mode;
    if (flag == 0 && FFXIsDebug() != 0) {
        func_20471E0();
    }
    next = 0;
    if (flag == 0) {
        MsActionInit();
        MsSetRamChrData();
        MsPushBtlPosAll();
        MsBtlBridgeEvent2Btl();
        AtelEventRemoveForBattle(D_003172F0.battleMapNo);
        Sg_SetPlayer(0);
        Sg_IdSetEffectTableIndex(1);
        if (AtelGetNowEventJumpMapNo() != D_003172F0.battleMapNo) {
            next = 8;
        } else {
            next = 10;
        }
    }
    D_003172F0.battlePhase = next;
    return next;
}

int MsBtlReadMonster(void) {
    int i = (s8)D_003172F0.monsterReadIndex;
    CdReadArgs sp0;

    D_003172F0.battlePhase = 0xD;
    for (; i < 8; i++) {
        BtlChr *m = MsGetMon(i);
        if (m->chrNum != 0xFFFF) {
            int id;
            int sz;
            GetCD()->f10(0x10);
            id = MsGetChrID(m);
            sz = GetCD()->f14(id);
            if (sz != 0) {
                void *buf = 0;
                int j;
                for (j = 0; j < i; j++) {
                    BtlChr *m2 = MsGetMon(j);
                    void *sharedFile;
                    if (m2->chrNum == m->chrNum && (sharedFile = m2->file.buffer) != 0) {
                        m->ownsResources = 0;
                        m->ownerId = j + 20;
                        buf = sharedFile;
                        break;
                    }
                }
                if (buf == 0) {
                    Sg_MemSetAlign(0x40);
                    buf = user_malloc(sz, 5, g_MsMonDataMemLabel, -1);
                    sp0.key = i;
                    m->file.buffer = buf;
                    D_003172F0.monsterReadIndex = i + 1;
                    GetCD()->readFile(id, buf, MsBtlReadMonsterDone, &sp0);
                    return -1;
                } else {
                    m->file.buffer = buf;
                    Mon_AttachData(i);
                }
            }
        }
    }
    Mon_LoadAll();
    D_003172F0.battlePhase = 0xE;
    return 0;
}

void MsBtlReadMonsterDone(CdReadRequest *req) {
    Mon_AttachData(req->user.battle.id);
    MsBtlReadMonster();
}

void Mon_AttachData(int id) {
    BtlChr *c = MsGetMon(id);
    BattleMonsterFile *h = c->file.monsterFile;
    s8 se = c->ownsResources;
    int n = h->sectionCount;

    c->battleScript = (ScrBlobQ *)((u8 *)h + h->scriptOffset);
    c->requests = (MsAtelRequestTable *)((u8 *)h + h->requestsOffset);
    c->monsterData[0] = (MonsterData *)((u8 *)h + h->dataOffset);
    c->monsterData[1] = (MonsterData *)((u8 *)h + h->alternateDataOffset);
    if (se != 0) {
        int off = h->soundOffset;

        if (n >= 7 && off != 0) {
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
    int n = 0;
    int i = 0;

    MsSetRamMonData();
    do {
        BtlChr *c = MsGetMon(i);

        if (c->file.buffer != 0) {
            n++;
            func_002F0008(name, g_MsMonsterNameFmt, c->chrNum & 0x3FF);
            MsAtelRegist(1, name, c->battleScript);
        }
        i++;
    } while (i < 8);
    if (n > 0) {
        D_003172F0.chrScriptsReady = 1;
        MsAtelSetUp(1);
    }
    MsMonShuffleVariants();
    MsSetFirstCTB(D_003172F0.firstAttackMode);
    MsCheckStatus();
}

void MsMonShuffleVariants(void) {
    u8 arr[16];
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
                    arr[j] = j * 8 + (brnd(MsGetRndChr(i, 0)) & 3);
                }
                for (j = i; j < 28; j++) {
                    BtlChr *t = MsGetChr(j);
                    if (i == t->ownerId) {
                        int idx = brnd(MsGetRndChr(j, 0)) % count;
                        int k;
                        count--;
                        t->appearCount = arr[idx];
                        for (k = idx; k < count; k++) {
                            arr[k] = arr[k + 1];
                        }
                    }
                }
            }
        }
    }
}

void MsCDreadWeaponDone(CdReadRequest *req) {
    int m = req->user.battle.mode;
    MsAttachWeaponData(req->user.battle.id);
    switch (m) {
    case 0:
        MsBtlReadWeapon();
        break;
    case 2:
        MsBtlReadCueDone();
        break;
    }
}

int MsCDreadWeapon(int id, BtlChr *c, int mode) {
    CdReadArgs sp0;

    if (c->file.buffer == 0) {
        int file;
        int sz;
        void *buf;

        if (id < 7) {
            int val;
            int q;
            GetCD()->f10(0x28);
            val = (u8)MsGetSaveWeapon(c->params.equipmentIds[0], 0)->model;
            q = (val / 10) * 8 - 1;
            file = q + (val % 10);
        } else {
            file = id - 7;
            GetCD()->f10(0x2B);
        }
        sz = GetCD()->f14(file);
        Sg_MemSetAlign(0x40);
        buf = user_malloc(sz, 5, g_MsReadWeaponMemLabel, id);
        sp0.key = id;
        c->file.buffer = buf;
        sp0.value = mode;
        GetCD()->readFile(file, buf, MsCDreadWeaponDone, &sp0);
        return 0;
    } else {
        MsAttachWeaponData(id);
        return -1;
    }
}

int MsBtlReadWeapon(void) {
    int i = (s8)D_003172F0.weaponReadIndex;
    D_003172F0.battlePhase = 0x12;
    for (; i < 0x12; i++) {
        BtlChr *c = MsGetChr(i);
        if (i < 0x12 && c->participation.bytes.active != 0) {
            if (MsCDreadWeapon(i, c, 0) == 0) {
                D_003172F0.weaponReadIndex = i + 1;
                return -1;
            }
        }
    }
    D_003172F0.battlePhase = 0x13;
    return 0;
}

void MsAttachWeaponData(int id) {
    BtlChr *c = MsGetChr(id);
    BattleSoundBank *p = c->file.soundBank;
    s8 f11 = c->ownsResources;
    int n = p->sectionCount;

    if (f11 != 0) {
        int off;
        if (c->effectResource == 0) {
            off = p->extraOffset;
            if (n < 3 || off == 0) {
                c->effectResource = 0;
            } else {
                struct Oef2Hdr *ptr = (struct Oef2Hdr *)((u8 *)p + off);
                c->effectResource = ptr;
                MsEffectWeaponInit(ptr, id);
            }
        }
        off = p->soundOffset;
        if (n >= 2 && off != 0) {
            MsRegistSEdata(c, (u8 *)p + off);
        }
    }
}

void MsBtlReadSceneDone(CdReadRequest *req);

void MsBtlReadScene(int arg) {
    int sz;

    GetCD()->f10(0x29);
    sz = GetCD()->f14(arg);
    Sg_MemSetAlign(0x40);
    g_MsBtlReadSoundBank = user_malloc(sz, 5, g_MsFootDataMemLabel, -1);
    GetCD()->readFile(arg, g_MsBtlReadSoundBank, MsBtlReadSceneDone, 0);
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
    MsBtlChrRegist(id, MsGetChr(id)->modelId);
    MsStatusEffectCheck(id);
}


void MsBtlReadPlayerProcess(int id, int mode) {
    float pos[4];
    BtlChr *c = MsGetChr(id);
    int mot;
    int f04;
    Chr *chr;

    c->motionReady = 1;
    c->specialWeaponMotionPending = 0;
    c->opacity = 1.0f;
    c->params.shownStatusColor = -1;
    MsEffectResetMotionDisable(c);
    f04 = c->modelId;
    if (mode != 2) {
        MsBtlChrRegist(id, f04);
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
}

void MsBtlReadMonsterProcess(int id, int mode) {
    BtlChr *c = MsGetChr(id);
    int f04 = c->modelId;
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
        MsBtlChrRegist(id, f04);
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
    }
}

int MsCheckHitTerminateAll(void) {
    GameState *g = &D_003172F0;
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
    float v[3];
    for (i = 20; i < 28; i++) {
        c = MsGetChr(i);
        chr = c->chr;
        if (chr != 0) {
            MsGetChrBtlPos(i, v);
            n++;
            Ch_SetHideEvent(chr, 0);
            Ch_SetPos3(chr, v[0], v[1], v[2]);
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

int ChN_ReadSystemMGRPsync(int id, int a1);
void *MsBtlWeaponRegist(int chr_id, int a1, int slot);
int MsGetSaveWeaponModel(int id);
BtlChr *MsGetWeapon(int id, int slot);
int MsBtlReadCueRegistWeapon(int id);
void MsBtlReadCueRegist(int a, int b, int c, int d, int e);

void MsBtlReadCueManage(void)
{
    int cont;

    if (D_003172F0.readCueCount == 0) {
        return;
    }
    cont = 1;
    do {
        int idx = D_003172F0.readCueHead;
        BattleReadCue *q = &D_003172F0.readCues[idx];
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
                BtlChr *c2;
                int mode;
                if (q->type == 2 && q->fileId != 0) {
                    ChN_ReadSystemMGRP(q->fileId, c->systemMotionType);
                }
                mode = q->action;
                c2 = MsGetChr(q->ownerId);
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
                    MsBtlWeaponRegist(q->ownerId, ((s8 *)c2)[0xABD], 0);
                    ((s8 *)c2)[0xABD] = 0;
                    break;
                case 5:
                    MsBtlWeaponRegist(q->ownerId, ((s8 *)c2)[0xABD], 1);
                    ((s8 *)c2)[0xABD] = 0;
                    break;
                case 0:
                case 9:
                    break;
                }
                D_003172F0.readCueHead = (idx + 1) % 32;
                D_003172F0.readCueCount--;
                if (D_003172F0.readCueCount == 0) {
                    cont = 0;
                }
            }
            break;
        }
    } while (cont != 0);
}

void MsBtlReadCueRegist(int a, int b, int c, int d, int e) {
    if (D_003172F0.readCueCount < 0x20) {
        BattleReadCue *q = &D_003172F0.readCues[(D_003172F0.readCueHead + D_003172F0.readCueCount) % 32];

        q->type = a;
        q->chrId = b;
        q->ownerId = c;
        q->fileId = d;
        q->action = e;
        q->state = 0;
        q->w8 = 0;
        D_003172F0.readCueCount++;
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

void MsBtlReadCueRegistChrWeapon(int id, int mask)
{
    u8 *p = (u8 *)MsGetChr(id) + 0x252;
    int i;

    for (i = 0; i < 2; i++) {
        if ((mask >> i) & 1) {
            int model = MsGetSaveWeaponModel(p[i]);
            if (model != 0) {
                u32 *wpn = (u32 *)MsGetWeapon(id, i);
                if (MsBtlReadCueRegistWeapon(model) != 0) {
                    wpn[2] = model;
                    MsBtlReadCueRegist(0, id + 0x1F + i * 0x1F, id, model, 0);
                    MsBtlReadCueRegist(2, id + 0x1F + i * 0x1F, id, model, i + 4);
                } else {
                    wpn[2] = 0;
                    MsBtlReadCueRegist(0, id + 0x1F + i * 0x1F, id, model, i + 4);
                }
            }
        }
    }
}

void MsBtlReadCueDone(void) {
    if (D_003172F0.readCueCount != 0) {
        D_003172F0.readCues[D_003172F0.readCueHead].state = 2;
    }
}
