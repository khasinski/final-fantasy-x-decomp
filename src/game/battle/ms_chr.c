/* tu_183 0x1b4100-0x1b5298: low; ~Ms (config/tu_map.tsv) */
/* Owns the character records of a battle: 31 characters (party, aeons, monsters, special weapons) and two weapon
 * records for each of them. It allocates, clears and frees the records, turns a character id into its record, and
 * creates and frees the character models. The rest creates weapon models and attaches them to the character or
 * detaches them; the weapons of three characters also get a character record of their own. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/field_particle.h"
#include "ffx/battle_party_stats.h"
#include "ffx/yi_snd_req.h"
#include "ffx/battle_fx_ext.h"

#ifdef FFX_TARGET_SEP28
extern char g_MsFreeChrFmt[];
extern char g_MsCreatePacketFmt[];
extern char g_MsCreatedPacketFmt[];
extern char g_MsChrInfoFreeFmt[];
extern char g_MsChrRegistFmt[];
extern char g_MsChrHandleWarningFmt[];
extern char g_MsDetachWeaponFmt[];
#endif

void MsBtlChrInit(void);

void MsBtlChrInitMem(void) {
    g_MsBtlChrMemBase = 0;
    g_MsBtlMonTable = 0;
    g_MsBtlChrWeaponMem = 0;
}

void MsBtlChrGetMem(void) {
    BtlChr *chr = user_malloc(BTL_CHR_MAX * sizeof(BtlChr), MEM_OWNER_MASA, g_MsBtlChrMemLabel, -1);

    g_MsBtlChrMemBase = chr;
    g_MsBtlMonTable = &chr[BTL_MON_TOP];
    g_MsBtlChrWeaponMem = user_malloc(BTL_WEAPON_MAX * sizeof(BtlWeapon), MEM_OWNER_MASA, g_MsBtlWeaponMemLabel, -1);
    MsBtlChrInit();
}

BtlChr *MsGetChrTop(void) {
    return g_MsBtlChrMemBase;
}

void MsBtlChrFreeMem(void) {
    if (g_MsBtlChrMemBase != 0) {
        user_free(g_MsBtlChrMemBase, MEM_OWNER_MASA);
    }
    if (g_MsBtlChrWeaponMem != 0) {
        user_free(g_MsBtlChrWeaponMem, MEM_OWNER_MASA);
    }
    MsBtlChrInitMem();
}

void MsBtlChrInit(void) {
    int i;

    for (i = 0; i < BTL_CHR_MAX; i++) {
        MsStructClear(&g_MsBtlChrMemBase[i], sizeof(BtlChr));
    }
    MsStructClear(&g_MsBtlDummyChr, sizeof(BtlChr));
    for (i = 0; i < BTL_WEAPON_MAX; i++) {
        MsStructClear(&g_MsBtlChrWeaponMem[i], sizeof(BtlWeapon));
    }
}

int MsBtlChrNumCheck(int id) {
    return (u8)id < BTL_CHR_MAX;
}

BtlChr *MsGetChr(int id) {
#if defined(FFX_TARGET_JP) || defined(FFX_TARGET_SEP28)
    if (g_MsBtlChrMemBase == 0) {
#ifdef FFX_TARGET_SEP28
        extern const char g_MsNotBattleMessage[];
        printf(g_MsNotBattleMessage);
#endif
        return 0;
    }
#endif
    id &= 0xFF;
    if (id < BTL_CHR_MAX) {
        return &g_MsBtlChrMemBase[id];
    }
    if (id < BTL_CHR_MAX + BTL_WEAPON_MAX) {
        return (BtlChr *)&g_MsBtlChrWeaponMem[id - BTL_CHR_MAX];
    }
    return &g_MsBtlDummyChr;
}

BtlChr *MsGetMon(int id) {
    return &g_MsBtlMonTable[(u8)id];
}

BtlChr *MsGetWeapon(int id, int flag) {
    id &= 0xFF;
    if (id < BTL_CHR_MAX) {
        if (flag == 0) {
            return (BtlChr *)&g_MsBtlChrWeaponMem[id]; /* DEBT(CAST): a shorter record; MsGetChr returns the same ones for ids 31 to 92 and
                                                              functions take both kinds, so a type of its own needs more casts */
        }
        return (BtlChr *)&g_MsBtlChrWeaponMem[id + BTL_CHR_MAX];
    }
    return 0;
}

#ifdef FFX_TARGET_SEP28
extern char g_MsChrPurgeFmt[], g_MsChrDisposeFmt[], g_MsChrDisposeResourcesFmt[];
#endif

int MsChrDispose(int id, BtlChr *p, int flags) {
    int r = 0;
    Chr *chr = p->chr;
    s32 a;
    int b;
    int m;

    if (chr != 0) {
        if (flags & 8) {
#ifdef FFX_TARGET_SEP28
            printf(g_MsChrPurgeFmt, id);
#endif
            Ch_ModelPurgePacket(chr, 1);
            p->packetPending = 1;
        }
        if (flags & 1) {
#ifdef FFX_TARGET_SEP28
            printf(g_MsChrDisposeFmt, id, chr);
#endif
            Ch_Dispose(chr);
            p->chr = 0;
        }
    }
    if (p->ownsResources != 0 && p->isSpecialWeapon == 0) {
        r = 1;
        MsEffectWeaponFree(id);
        m = p->modelId;
        a = p->motionGroupId;
        b = p->systemMotionType;
#ifdef FFX_TARGET_SEP28
        printf(g_MsChrDisposeResourcesFmt, id, flags, flags & 2, m, flags & 4, a, b);
#endif
#ifdef FFX_BTL_EARLY
        if (a != 0 && (flags & 4)) {
            p->motionReady = 0;
            ChN_DisposeSystemMGRP(a, b);
        }
        if (m != 0 && (flags & 2)) {
#else
        if (a != 0 && (flags & 4) && p->noDispose == 0) {
            ChN_DisposeSystemMGRP(a, b);
            p->motionReady = 0;
        }
        if (m != 0 && (flags & 2) && p->noDispose == 0) {
#endif
            ChN_DataDispose(m, 0);
        }
        if (p->file.buffer != 0) {
            user_free(p->file.buffer, MEM_OWNER_MASA);
            p->file.buffer = 0;
        }
        if (id < 31) {
            MsSEPchrClear(p, 0);
        }
    }
    return r;
}

void MsBtlChrFreeAll(void)
{
    BtlChr *c;
    int flags;
    int i;

    for (i = 0; i < 0x5D; i++) {
        c = MsGetChr(i);
        if (c->chr != 0 && c->isSpecialWeapon == 0) {
            Chr *chr = c->chr;
#ifdef FFX_TARGET_SEP28
            printf(g_MsFreeChrFmt, i, c->modelId, c->motionGroupId, chr);
#endif
            Ch_Dispose(chr);
        }
    }
    for (i = 0; i < 0x5D; i++) {
        c = MsGetChr(i);
        flags = 0;
        if (c->modelDisposeFlag != 0) {
            flags |= 2;
        }
        if (c->motionDisposeFlag != 0) {
            flags |= 4;
        }
#ifndef FFX_BTL_EARLY
        c->noDispose = 0;
#endif
        MsChrDispose(i, c, flags);
    }
}

int MsChrCreatePacket(BtlChr *c) {
    Chr *chr = c->chr;
    int r = 0;

#ifdef FFX_TARGET_SEP28
    printf(g_MsCreatePacketFmt, c->id, chr, c->packetPending);
#endif
    if (c->packetPending != 0 && chr != 0) {
        r = 1;
        Ch_ModelCreatePacket(chr);
    }
#ifdef FFX_TARGET_SEP28
    printf(g_MsCreatedPacketFmt);
#endif
    c->packetPending = 0;
    return r;
}

void MsBtlChrFree(s32 id, s32 v)
{
    BtlChr *chr;
    s32 i;

    i = 0;
    chr = MsGetChr(id);
    MsSetChrVisibleAppear(id, 0);
    MsResetBindEffect(id);
    MsStatusEffectClear(id);
    MsAtelRequestCancel(2, 0, id + 5);
    MsChrDispose(id, chr, v);
    do
    {
        MsWeaponDispose(id, i, v, MsGetWeapon(id, i));
        i += 1;
    } while (i < 2);
    MsBtlChrInfoFree(chr);
}

void MsBtlChrInfoFree(BtlChr *chr) {
#ifdef FFX_TARGET_SEP28
    printf(g_MsChrInfoFreeFmt, chr->id);
#endif
    chr->adjustPos = 0;
    chr->motionPlaying = 0;
    chr->directionFramesLeft = 0;
    chr->directionChangeFlag = 0;
    chr->moveMode = 0;
    chr->effectResource = 0;
}

extern s8 g_BtlPlaceChrsOnRead;
extern void MsSetChrEngine(Chr *chr, BtlChr *c);


Chr *MsBtlChrRegist(int a, s32 model)
{
    u8 id = a;
    float pos[3];
    int created = 0;
    BtlChr *c = MsGetChr(id);
    Chr *chr;
    float weight;
    int show;
    int fd;

    MsChrCreatePacket(c);
    chr = c->chr;
    if (chr == 0) {
        created = 1;
        c->chr = Ch_Allocate(model);
        chr = c->chr;
    }
    Ch_SetBattleChrNum(chr, id);
    MsSetChrHeight(id);
#ifdef FFX_BTL_LEGACY
    if (created != 0 || g_BtlPlaceChrsOnRead != 0) {
#else
    if (created != 0 || g_BtlPlaceChrsOnRead != 0 || c->placeOnRead != 0) {
#endif
        MsGetChrBtlPos(id, pos);
        Ch_SetPos3(chr, pos[0], pos[1], pos[2]);
        Ch_ClothReset(chr);
    } else {
        Ch_GetPos(chr, &pos[0], &pos[1], &pos[2]);
    }
    if (c->thicknessSet == 0) {
        c->thickness = Ch_GetThicknessBtl(chr);
    }
    if (c->damageNumberPosSet == 0) {
        c->damageNumberPos = (MsGetChrHeight(id) * 13.0f) / 14.0f;
    }
    weight = c->weight;
    if (c->condition.bytes.stone != 0) {
        weight = -1.0f;
    }
    Ch_SetMotionSpeed(chr, c->motionSpeedNormal);
    Ch_SetThickness(chr, c->thickness);
    Ch_SetWeight(chr, weight);
    Ch_SetDirF(chr, c->battleDirections[c->battleDirectionIndex]);
    Ch_SetScale(chr, 7, c->scaleX, c->scaleY, c->scaleZ);
    Ch_BindSetScale(chr, c->bindScale);
    Ch_SetSp(chr, 0.0f);
    Ch_SetTransparent(chr, 1.0f, 0);
    Ch_EffectSetEffectLevel(chr, c->effectLevel);
    MsSetNormalCalc(c);
    MsSetMotBinAddress(c, c->motionNumber);
    MsSetChrEngine(chr, c);
    if (c->effectResource == 0) {
        c->effectResource = Ch_EffectGetResidentPtr(chr);
    }
    op_et_chrhd_bind_en();
    show = 1;
    fd = c->appearMotionFlag;
    if (fd & 1) {
        c->appearInvisibleFlag |= 1;
        show = 0;
    }
    if (fd & 4) {
        show = 0;
    }
    if (created != 0 && (fd & 8)) {
        c->appearInvisibleFlag |= 1;
        show = 0;
    }
    if (c->bindEffectPending != 0) {
        c->bindEffectActive = 1;
        op_et_bindeff(chr);
    }
    MsSetChrVisibleAppear(id, show);
#ifdef FFX_TARGET_SEP28
    printf(g_MsChrRegistFmt, id, c->modelId, c->motionGroupId, c->chr, created, c->shown, fd, c->appearInvisibleFlag,
           c->bodyHitRequests[0], c->battlePosition.kind, c->battlePosition.index, pos[0], pos[1], pos[2],
           c->flying, c->battleHeight, c->enMapId);
#endif
    return chr;
}

int MsSetNormalCalc(BtlChr *p) {
#ifdef FFX_TARGET_JP
    int r = 0;
    if (p->normalCalc.bytes.base != 0 || p->normalCalc.bytes.temporary != 0) {
        r = 1;
    }
#else
    int r = p->normalCalc.flags != 0;
#endif
    if (p->chr != 0) {
        Ch_SetCalcNorm2(p->chr, r);
    }
    return r;
}

int MsResetNormalCalc(void) {
    int n = 0;
    int i;
    for (i = 0; i < 31; i++) {
        BtlChr *c = MsGetChr(i);
        if (c->normalCalc.bytes.temporary != 0) {
            n++;
            c->normalCalc.bytes.temporary = 0;
            MsSetNormalCalc(c);
        }
    }
    return n;
}

BtlChr *MsGetWeaponSpecial(int kind, int flag) {
    BtlChr *r = 0;

    if (flag == 0) {
        switch (kind) {
        case 4:
            r = MsGetChr(0x1C);
            break;
        case 5:
            r = MsGetChr(0x1D);
            break;
        case 14:
            r = MsGetChr(0x1E);
            break;
        }
    }
    return r;
}

extern int MsSetChrDirF(int, float);
extern int MsSetWeaponEffectAttribute(int, void *);

void *MsBtlWeaponRegist(int chr_id, int readPending, int slot)
{
    float pos[4];
    BtlChr *chr = MsGetChr(chr_id);
    int f2E;
    int f2B;
    int f175;
    int f34;
    int f32;
    int created = 0;
    BtlChr *wep = MsGetWeapon(chr_id, slot);
    int model = MsGetSaveWeaponModel(chr->params.equipmentIds[slot]);
    Chr *hdl;

    if (wep->modelId != model) {
        wep->modelId = model;
        if (wep->chr != 0) {
            Ch_Dispose(wep->chr);
            ChN_DataDispose(wep->modelId, 0);
            wep->chr = 0;
        }
    }
    hdl = wep->chr;
    MsChrCreatePacket(wep);
    if (model != 0 && hdl == 0) {
        created = 1;
        hdl = Ch_Allocate(model);
        wep->chr = hdl;
    }
    if (hdl != 0) {
        BtlChr *sp = MsGetWeaponSpecial(chr_id, slot);

        f175 = 1;
        f32 = 0;
        f34 = 1;
        f2E = 0;
        f2B = 0;

        if (sp != 0) {
            u8 sp_id = sp->id;
            sp->chr = hdl;
            switch (sp_id) {
            case 0x1C:
                f34 = 0;
                break;
            case 0x1E:
                sp->battlePosition.formation = 0;
                sp->battlePosition.index = chr_id;
                sp->battlePosition.kind = 0xE;
                f175 = 0;
                MsPushBtlPos(sp);
                MsGetChrBtlPos(0x1E, pos);
                MsSetChrPosReset(0x1E, pos);
                sp->battleDirections[0] = chr->battleDirections[0];
                sp->battleDirections[1] = chr->battleDirections[1];
                MsSetChrDirF(0x1E, sp->battleDirections[sp->battleDirectionIndex]);
            case 0x1D:
                f2E = 1;
                f2B = 1;
                f32 = 1;
                break;
            }
            chr->specialWeaponId = sp_id;
            sp->ownerId = chr_id;
            sp->isSpecialWeapon = 1;
            sp->shown = 1;
            sp->shadowModes[1] = f2B;
            sp->bodyHitRequests[0] = f2E;
            sp->enMapId = f32;
            sp->gravityMode = f34;
            MsSetMotBinAddress(sp, sp->motionNumber);
            Ch_SetBattleChrNum(hdl, sp_id);
            Ch_SetWeight(hdl, sp->weight);
            if (wep->motionGroupId != 0) {
                sp->motionReady = 1;
                MsSetMotion(sp_id, 0x27, 0, 0, 1, 0, 0);
                MsSetMotion(sp_id, 0, 0, 0, 1, 0, 0);
            }
        }
        wep->shadowModes[1] = f2B;
        wep->bodyHitRequests[0] = f2E;
        wep->enMapId = f32;
        wep->gravityMode = f34;
        MsSetChrEngine(hdl, wep);
        chr->weaponAttachable = f175;
        if (f175 == 0 || chr->weaponVisible == 0) {
            Ch_SetHideBattle(hdl, 1);
            Ch_SetHideEffect(hdl, 1);
        } else if (created != 0) {
            Ch_SetTransparent(hdl, 0.0f, 0);
            Ch_SetTransparent(hdl, 1.0f, 8);
        }
        MsAttachWeapon(chr_id, slot);
        if (readPending == 0) {
            MsSetWeaponEffectAttribute(chr_id, chr);
        }
    }
    return hdl;
}

void MsSetChrEngine(Chr *chr, BtlChr *c)
{
    Ch_SetOffset(chr, 0, 0, 0);
    Ch_SetHideCalc(chr, c->hideCalc);
    Ch_SetMotionType(chr, c->systemMotionType);
    Ch_SetFieldMode(chr, c->systemMotionType);
    Ch_EnMapID(chr, c->enMapId);
    Ch_SetGravMode(chr, c->gravityMode);
    Ch_SetCalcNorm(chr, c->calcNorm);
    Ch_EngineSetFast(chr, c->fastModelFlag); /* the callee is empty */
    Ch_EnClip(chr, 0);
    Ch_SetClipZ(chr, 5000.0f);
    msSetChrBodyHit(c, 2, 1);
    msSetChrShadowReq(c, 2, -1);
}

s32 MsGetChrModelID(int arg) {
    u8 id = arg;
    if (MsBtlChrNumCheck(id)) {
        return MsGetChr(id)->modelId;
    }
    return 0;
}

Chr *MsGetChrHandle(int arg) {
    Chr *r;
#ifdef FFX_TARGET_SEP28
    int original = arg;
#endif
    r = 0;
    arg &= 0xFF;
    if (MsBtlChrNumCheck(arg)) {
        r = MsGetChr(arg)->chr;
#ifdef FFX_TARGET_SEP28
        if (r == 0 && original != arg) {
            printf(g_MsChrHandleWarningFmt, original, arg);
        }
#endif
    }
    return r;
}

Chr *MsGetWeaponHandle(int id, int n)
{
    BtlChr *s;
    BtlChr *b;
    Chr *chr;
    int cnt;
    int i;

    id &= 0xFF;
    chr = 0;
    s = MsGetWeapon(id, n);
    if (s != 0 && (chr = s->chr) == 0 && s->linkCount != 0) {
        cnt = 0;
        for (i = 0; i < 0x1F; i++) {
            b = MsGetChr(i);
            if (b->linkParent == id) {
                cnt++;
                chr = b->chr;
                if (cnt > n) {
                    break;
                }
            }
        }
    }
    return chr;
}

int MsAttachWeapon(int id, int i)
{
    BtlChr *c;
    BtlChr *s;
    BtlChr *b;
    Chr *chr;
    Chr *t;
#ifndef FFX_TARGET_JP
    int out;
#endif

    id &= 0xFF;
    c = MsGetChr(id);
    s = MsGetWeapon(id, i);
    chr = s->chr;
    t = MsGetChrHandle(id);
    if (chr != 0 && t != 0 && c->weaponAttachable != 0) {
        MsHideArm(id, 1);
        Ch_BindToElem(chr, t, s->bindElement);
        if (c->weaponDetached[i] != 0) {
            c->weaponDetached[i] = 0;
            if (id == 5) {
                b = MsGetWeaponSpecial(5, i);
                if (b != 0) {
#ifdef FFX_TARGET_JP
                    b->motionLevel = 1;
                    MsSetMotion(b->id, 0x14, 0, 0, 1, 0, 0);
#else
                    MsGetChrStatInfo(5, 0xDB, -0xD, &out);
                    MsSetChrDirTarget(5, 1, 0, -1, out, 0);
                    b->motionLevel = 2;
#endif
                }
            }
        }
        return 1;
    }
    return 0;
}

int MsDetachWeapon(int id, int i)
{
    BtlChr *c;
    BtlChr *s;
    Chr *chr;
    Chr *t;
    float pos[4];
    float f;

#ifdef FFX_TARGET_SEP28
    printf(g_MsDetachWeaponFmt, id, i);
#endif
    id &= 0xFF;
    c = MsGetChr(id);
    s = MsGetWeaponSpecial(id, i);
    if (s != 0) {
        s->targetDirection = c->targetDirection;
    }
    s = MsGetWeapon(id, i);
    chr = s->chr;
    t = MsGetChrHandle(id);
    if (chr != 0 && c->weaponAttachable != 0) {
        c->weaponDetached[i] = 1;
        MsHideArm(id, 0);
        Ch_OptposGet(t, s->bindElement, pos);
        f = Ch_GetRot(t);
        Ch_BindToElem(chr, 0, 0);
        Ch_SetPos3(chr, pos[0], pos[1], pos[2]);
        Ch_SetDirF(chr, f);
        return 1;
    }
    return 0;
}

void MsHideArm(int id, int a) {
    Chr *p;

    if (id == 6) {
        if (MsGetChr(6)->modelId == 7) {
            p = MsGetChrHandle(6);
            if (p) {
                Ch_ModelSetHide(p, 1, a);
            }
        }
    }
}

int MsGetChrInBattle(u8 id) {
    BtlChr *c;
    if (MsBtlChrNumCheck(id)) {
        c = MsGetChr(id);
        if (c->inUse != 0) {
            return c->participation.bytes.active;
        }
    }
    return 0;
}

s8 MsGetChrFormation(int arg) {
    u8 id = arg;
    if (MsBtlChrNumCheck(id)) {
        return MsGetChr(id)->battlePosition.formation;
    }
    return 0;
}
