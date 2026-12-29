/* tu_181 0x1b15c8-0x1b3388: medium; ~Ms (config/tu_map.tsv) */
/* Connects the battle to the Atel script engine. It registers three groups of scripts (battle scene, monsters, camera
 * script of the running effect), runs them through one update callback each, and finds the script actor that belongs
 * to a tag of a scene or monster. The request functions start camera and system scripts: they collect candidates
 * (battle scene, monster, effect, common scene) and run the first one that exists. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_excel.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/battle_party_stats.h"
#include "ffx/yi_snd_req.h"

#ifdef FFX_TARGET_SEP28
extern char g_MsAtelRequestSpaceFmt[], g_MsAtelRequestActorFmt[], g_MsAtelWeaponFmt[];
extern char g_MsAtelRequestCameraFmt[], g_MsAtelRequestMagicCameraFmt[], g_MsAtelBindCameraFmt[];
extern char g_MsAtelCamRegistFmt[];
#endif

void MsAtelBindCamera(int unused, int a, int b, int c);

void MsAtelRegistInit(void) {
    int i;

    for (i = 0; i < 2; i++) {
        g_MsAtelRegistry[i].count = 0;
        g_MsAtelRegistry[i].actorWork = 0;
        g_MsAtelRegistry[i].actorBytes = 0;
        g_MsAtelRegistry[i].localWork = 0;
        g_MsAtelRegistry[i].localBytes = 0;
    }
    MsStructClear(g_MsAtelBattleWorkBuf, 0x1000);
    MsStructClear(g_MsAtelActorWorkBuf, 0x800);
    MsAtelRequestInit();
}

void MsAtelRegistFree(void) {
    int i;

    for (i = 0; i < 2; i++) {
        if (g_MsAtelRegistry[i].actorWork) {
            user_free(g_MsAtelRegistry[i].actorWork, MEM_OWNER_MASA);
        }
        if (g_MsAtelRegistry[i].localWork) {
            user_free(g_MsAtelRegistry[i].localWork, MEM_OWNER_MASA);
        }
    }
    MsAtelCamFree();
    AtelCtrlRemove(2);
    AtelCtrlRemove(3);
    MsAtelRegistInit();
}

int MsAtelRegist(int a, const void *name, ScrBlobQ *script) {
    int n = g_MsAtelRegistry[a].count;

    if (n < 8) {
        g_MsAtelRegistry[a].count = n + 1;
        g_MsAtelRegistry[a].scriptFlags[n] = 0;
        g_MsAtelRegistry[a].scripts[n] = script;
        return 0;
    }
    return -1;
}

void MsAtelSetUp(int n) {
    int i;
    int kind;
    AtelCtrlHook cb;
    int work;
    int local;

    for (i = 0; i < g_MsAtelRegistry[n].count; i++) {
        g_MsAtelRegistry[n].actorBytes += AtelGetActorBufferSize(g_MsAtelRegistry[n].scripts[i]);
        g_MsAtelRegistry[n].localBytes += AtelGetMyBufferSize(g_MsAtelRegistry[n].scripts[i]);
    }
    if (n != 2) {
        g_MsAtelRegistry[n].actorWork = user_malloc(g_MsAtelRegistry[n].actorBytes, MEM_OWNER_MASA, g_MsAtelActorWorkMemLabel, -1);
        g_MsAtelRegistry[n].localWork = user_malloc(g_MsAtelRegistry[n].localBytes, MEM_OWNER_MASA, g_MsAtelLocalWorkMemLabel, -1);
    } else {
        g_MsAtelRegistry[2].actorWork = g_MsAtelActorWorkBuf;
        work = (g_MsAtelRegistry[2].actorBytes + 15) / 16 * 16;
        g_MsAtelRegistry[2].localWork = g_MsAtelActorWorkBuf + work;
        local = (g_MsAtelRegistry[2].localBytes + 15) / 16 * 16;
        if (work + local > 0x800) {
            MsBattleError(g_MsAtelCamWorkErrMsg);
        }
    }
    kind = 0;
    cb = 0;
    switch (n) {
    case 0:
        kind = 2;
        cb = MsAtelUpdate0;
        break;
    case 1:
        kind = 3;
        cb = MsAtelUpdate1;
        break;
    case 2:
        kind = 4;
        cb = MsAtelUpdate2;
        break;
    }
    if (cb) {
        AtelBattleSetUp(g_MsAtelRegistry[n].scripts, g_MsAtelRegistry[n].scriptFlags, g_MsAtelRegistry[n].count, g_MsAtelBattleWorkBuf, g_MsAtelRegistry[n].localWork, g_MsAtelRegistry[n].actorWork, kind, cb);
    }
}

void MsAtelUpdate0(EvGameState *ctrl) {
    int i;
    int n = AtelGetCtrlworkActorTotal(ctrl);
    for (i = 0; i < n; i++) {
        AtelDecodeSignal(i, -1);
    }
    for (i = 0; i < n; i++) {
        AtelDecodeCommand(i, 0);
    }
    MsMotionProcess();
    MsBattleSpecial();
    for (i = 0; i < n; i++) {
        AtelDecodeSignal(i, -1);
    }
}

void MsAtelUpdate1(EvGameState *ctrl) {
    int i;
    int n = AtelGetCtrlworkActorTotal(ctrl);
    for (i = 0; i < n; i++) {
        AtelDecodeSignal(i, -1);
    }
    for (i = 0; i < n; i++) {
        AtelDecodeCommand(i, 0);
    }
    for (i = 0; i < n; i++) {
        AtelDecodeSignal(i, -1);
    }
}

void MsAtelUpdate2(EvGameState *ctrl) {
    int i;
    int n = AtelGetCtrlworkActorTotal(ctrl);
    for (i = 0; i < n; i++) {
        AtelDecodeSignal(i, -1);
    }
    for (i = 0; i < n; i++) {
        AtelDecodeCommand(i, 0);
    }
    for (i = 0; i < n; i++) {
        AtelDecodeSignal(i, -1);
    }
}

void MsAtelRequestInit(void) {
    g_MsAtelRequestCount = 0;
}

void MsAtelRequestAdd(int a, int b, int c, int d) {
    int n = g_MsAtelRequestCount;
    if (n < 16) {
        g_MsAtelRequestCandidates[n].controller = a;
        g_MsAtelRequestCandidates[n].source = b;
        g_MsAtelRequestCandidates[n].tag = c;
        g_MsAtelRequestCandidates[n].index = d;
        g_MsAtelRequestCount = n + 1;
    }
}

MsAtelTarget *MsAtelFindTarget(MsAtelRequestTable *p, int idx, int *out) {
    if (p != 0) {
        int entry = *out;
        u8 *map = p->map;
        int count = p->count;

        if (map[idx] != 0xFF && idx < count) {
            MsAtelTarget *target = (MsAtelTarget *)((u8 *)p + ((count + 1) & ~1) + offsetof(MsAtelRequestTable, map));
            u16 *entries;

            target += map[idx];
            entries = (u16 *)((u8 *)p + target->listOffset);
            if (entry < *entries++ && entries[entry] != 0xFFFF) {
                *out = entries[entry];
                return target;
            }
            *out = -1;
            return target;
        }
    }
    return 0;
}

extern u8 g_BtlChrScriptsReady;

MsAtelTarget *MsAtelGetHandler(int a, int b, int c, int *out) {
    MsAtelTarget *res = 0;
    int off = 0;
    int sp0 = 0;
    int i;

    switch (a) {
    case 2:
        if ((u32)b >= 2) {
            return 0;
        }
        res = MsAtelFindTarget(btl.sceneBanks[b].requests, c, &sp0);
        for (i = 0; i < b; i++) {
            off += btl.sceneBanks[i].actorCount;
        }
        break;
    case 3:
        if (g_BtlChrScriptsReady == 0) {
            return 0;
        }
        {
            BtlChr *chr = MsGetChr(b);
            if (MsBtlChrNumCheck(b) == 0 || chr->file.buffer == 0) {
                return 0;
            }
            res = MsAtelFindTarget(chr->requests, c, &sp0);
            for (i = 0; i < b; i++) {
                off += MsGetChr(i)->scriptActorCount;
            }
        }
        break;
    case 4:
        if (b != 0 || g_MsAtelCamActive == 0) {
            return 0;
        }
        off = 0;
        res = MsAtelFindTarget(g_MsAtelCamRequestTable, c, &sp0);
        break;
    }
    if (out != 0) {
        *out = off;
    }
    return res;
}

void MsAtelBlur(void);

int MsAtelRequestExe(int controller, int source, int tag, int flags, Actor *caller, int *out_same)
{
    AtelScriptSignal sig;
    int off;
    int req_val;
    int res;
    int kind = 0;
    EvGameState *save;
    int same = 0;
    MsAtelTarget *ent;
    MsAtelTarget *found;
    int i;
    int bin = 0;

    save = AtelChangeCurrentCtrl(controller);
    ent = MsAtelGetHandler(controller, source, tag, &off);
    res = -1;
    if (ent != 0) {
        found = 0;
        for (i = 0; i < g_MsAtelRequestCount; i++) {
            req_val = g_MsAtelRequestCandidates[i].index;
            switch (g_MsAtelRequestCandidates[i].controller) {
            case 2:
                bin = g_MsAtelRequestCandidates[i].source;
                kind = 0;
                found = MsAtelFindTarget(btl.sceneBanks[bin].requests, g_MsAtelRequestCandidates[i].tag, &req_val);
                break;
            case 3:
                {
                    BtlChr *chr;
                    kind = 1;
                    chr = MsGetChr(g_MsAtelRequestCandidates[i].source);
                    bin = chr->scriptBin;
                    found = MsAtelFindTarget(chr->requests, g_MsAtelRequestCandidates[i].tag, &req_val);
                }
                break;
            case 4:
                kind = 2;
                bin = 0;
                found = MsAtelFindTarget(g_MsAtelCamRequestTable, g_MsAtelRequestCandidates[i].tag, &req_val);
                break;
            }
            if (found != 0 && req_val >= 0) {
                break;
            }
        }
        if (found != 0 && req_val >= 0) {
            int mode = flags & 3;
            if (caller != 0) {
                int c0 = AtelGetActorController(caller);
                int c1 = AtelGetActorId(caller);
                if (controller == c0) {
                    int id = ent->actor + off;
                    int eq = (id == c1);
                    same = eq;
                }
            }
            if (mode == 2) {
                if (same == 1) {
                    mode = 0;
                } else {
                    mode = 1;
                }
            }
            AtelGetBattleIdAdrs(ent->actor + off)[1] = 0;
            AtelSkipReqLevel2(ent->actor + off, 0);
            {
                int id2 = ent->actor;
                AtelExecReturn2(id2 + off, 0, 0);
            }
#ifdef FFX_TARGET_SEP28
            if (g_BtlDebugTrace != 0) {
                printf(g_MsAtelRequestSpaceFmt, controller, source, ent->actor, off, source, tag);
                printf(g_MsAtelRequestActorFmt, g_MsAtelRequestCandidates[i].controller, g_MsAtelRequestCandidates[i].source,
                       found->actor, req_val, g_MsAtelRequestCandidates[i].tag, g_MsAtelRequestCandidates[i].index);
            }
#endif
            res = kind;
            sig.request.sender = 0xFFFF;
            sig.request.receiver = ent->actor + off;
            sig.request.kind = 0;
            sig.request.level = 7;
            sig.request.entry = req_val;
            sig.controller = g_MsAtelRequestCandidates[i].controller;
            sig.bin = bin;
            sig.index = found->actor;
            AtelRegistSignal2(&sig.request);
            if (flags & 4) {
                MsAtelBlur();
            }
            if (mode == 1) {
                AtelDecodeSignal(ent->actor + off, -1);
                AtelDecodeCommand(ent->actor + off, 0);
            }
        }
    }
    if (out_same != 0) {
        *out_same = same;
    }
    MsAtelRequestInit();
    AtelSetCurrentCtrl(save);
    return res;
}

int MsAtelParseSysTag(int a, int b, int c) {
    int r = -1;
    EvGameState *save = AtelChangeCurrentCtrl(a);
    int off;
    MsAtelTarget *p = MsAtelGetHandler(a, b, c, &off);

    if (p) {
        int id = p->actor + off;
        do {
            AtelDecodeCommand(id, 0);
            AtelDecodeSignal(id, -1);
        } while (AtelGetRequestLevel(id) >= 7);
        r = 0;
    }
    AtelSetCurrentCtrl(save);
    return r;
}

int MsAtelGetSysReq(int a, int b, int c) {
    int r = -1;
    EvGameState *save = AtelChangeCurrentCtrl(a);
    int off;
    MsAtelTarget *p = MsAtelGetHandler(a, b, c, &off);

    if (p) {
        if (AtelGetRequestLevel(p->actor + off) == 7) {
            r = 0;
        }
    }
    AtelSetCurrentCtrl(save);
    return r;
}

u8 *MsAtelGetID(int a, int b, int c) {
    u8 *r = 0;
    EvGameState *save = AtelChangeCurrentCtrl(a);
    int off;
    MsAtelTarget *p = MsAtelGetHandler(a, b, c, &off);

    if (p) {
        r = AtelGetBattleIdAdrs(p->actor + off);
    }
    AtelSetCurrentCtrl(save);
    return r;
}

int MsAtelSetHandlerByte(int a, int b, int c, int v) {
    int off;
    MsAtelTarget *p = MsAtelGetHandler(a, b, c, &off);

    if (p) {
        *AtelGetBattleIdAdrs(p->actor + off) = v;
#ifdef FFX_TARGET_SEP28
        printf(g_MsAtelWeaponFmt, v, p->actor + off);
#endif
        return 1;
    }
    return 0;
}

int MsAtelChrInit(int ctrl)
{
    EvGameState *save = AtelChangeCurrentCtrl(ctrl);
    int total = AtelGetCurrentActorTotal();
    int i;
    int j;
    int off;
    MsAtelTarget *p;

    for (i = 0; i < total; i++) {
        *AtelGetBattleIdAdrs(i) = 0xFF;
    }
    switch (ctrl) {
    case 2:
        MsSetCameraMatrix(0, 0, 0, 0, 0, 0);
        MsAtelBindCamera(0, 2, 1, 0x3E);
        MsAtelBindCamera(0, 2, 0, 0);
        for (i = 0x29, j = 0; i < 0x38; i++, j++) {
            p = MsAtelGetHandler(ctrl, 1, i, &off);
            if (p != 0) {
                *AtelGetBattleIdAdrs(p->actor + off) = j;
            }
        }
        for (i = 5, j = 0; i < 0x21; i++, j++) {
            p = MsAtelGetHandler(ctrl, 0, i, &off);
            if (p != 0) {
                *AtelGetBattleIdAdrs(p->actor + off) = j;
            }
        }
        for (i = 0x4F, j = 0; i < 0x6B; i++, j++) {
            p = MsAtelGetHandler(ctrl, 0, i, &off);
            if (p != 0) {
                *AtelGetBattleIdAdrs(p->actor + off) = j;
            }
        }
        for (i = 0x6D, j = 0; i < 0x89; i++, j++) {
            p = MsAtelGetHandler(ctrl, 0, i, &off);
            if (p != 0) {
                *AtelGetBattleIdAdrs(p->actor + off) = j;
            }
        }
        MsAtelSetHandlerByte(ctrl, 0, 0x21, 0x1C);
        MsAtelSetHandlerByte(ctrl, 0, 0x22, 0x1D);
        MsAtelSetHandlerByte(ctrl, 0, 0x23, 0x1E);
        MsAtelSetHandlerByte(ctrl, 0, 0x25, 0x0E);
        MsAtelSetHandlerByte(ctrl, 0, 0x26, 0x0F);
        MsAtelSetHandlerByte(ctrl, 0, 0x27, 0x10);
        MsAtelSetHandlerByte(ctrl, 0, 0x28, 0x11);
        break;
    case 3:
        for (i = 0; i < 8; i++) {
            p = MsAtelGetHandler(ctrl, i + 0x14, 0x3D, &off);
            if (p != 0) {
                *AtelGetBattleIdAdrs(p->actor + off) = i + 0x14;
            }
        }
        for (i = 0; i < 8; i++) {
            p = MsAtelGetHandler(ctrl, i + 0x14, 4, &off);
            if (p != 0) {
                *AtelGetBattleIdAdrs(p->actor + off) = i + 0x14;
            }
        }
        for (i = 0; i < 8; i++) {
            p = MsAtelGetHandler(ctrl, i + 0x14, 0x40, &off);
            if (p != 0) {
                *AtelGetBattleIdAdrs(p->actor + off) = i + 0x14;
            }
        }
        break;
    }
    AtelSetCurrentCtrl(save);
    return total;
}

void MsAtelChrInfoOne(int arg, int kind, float *out) {
    u8 id = arg;
    float v[3];

    switch (kind) {
    case 1:
    case 8:
    case 9:
        Atel_GetEventActorPos(id, &v[0], &v[1], &v[2]);
        break;
    case 2:
        v[0] = AtelGetRotYawFromID(id);
        break;
    case 7:
        v[0] = AtelGetRotYawFromID(id) + 3.14159274f;
        break;
    case 3:
    case 10:
        v[0] = 18.0f;
        break;
    case 4:
    case 11:
        v[0] = 10.0f;
        break;
    }
    if (out) {
        out[0] += v[0];
        out[1] += v[1];
        out[2] += v[2];
    }
}

int AtelGetTotalActorNumber2(void);
int AtelIsBind(int id);
int AtelGetNowCtrlTopId(void);

int MsAtelChrInfo(int id, int kind, float *out) {
    int res = 0;
    int count = 0;
    int total = AtelGetTotalActorNumber2();
    float sp0[3];

    sp0[0] = 0.0f;
    sp0[1] = 0.0f;
    sp0[2] = 0.0f;
    switch (id) {
    case -21:
    case -5:
        for (id = 0; id < total; id++) {
            if (AtelIsBind(id) != 0) {
                MsAtelChrInfoOne(id, kind, sp0);
                count++;
            }
        }
        break;
    case -2:
        id = AtelGetNowCtrlTopId();
    default:
        if (id >= 0 && id < total) {
            MsAtelChrInfoOne(id, kind, sp0);
            count = 1;
        }
        break;
    }
    if (count > 0 && out != 0) {
        res = 1;
        out[0] = sp0[0] / (float)count;
        out[1] = sp0[1] / (float)count;
        out[2] = sp0[2] / (float)count;
        out[3] = 0.0f;
    }
    return res;
}

void MsAtelBlur(void) {
    EvGameState *h;

    Sg_Blur(0);
    h = AtelChangeCurrentCtrl(2);
    MsAtelCameraPriority(2, 1, 0x3E, 0);
    MsAtelCameraPriority(2, 0, 0, 0);
    MsAtelCameraPriority(2, 0, 1, 0);
    MsAtelCameraPriority(2, 0, 2, 0);
    AtelSetCurrentCtrl(h);
}

int MsAtelRequestCamera(int a, int b, int c, int d, int e, int f, Actor *g, int *h) {
    int ret;
    if (btl.cameraRequestsOff != 0 || (g == 0 && (btl.cameraState == 2 || btl.effectCameraOn != 0))) {
        return -1;
    }
    if (e != 0) {
        MsReturnCameraVisible();
    }
    MsAtelRequestInit();
    if (c != 0xFFFF) {
        MsAtelRequestAdd(2, 1, a, c);
    }
    if (d != 0xFFFF) {
        MsAtelRequestAdd(2, 1, a, d);
    }
    if (b != 0xFF && MsGetRamChrMonster(b) != 0) {
        if (c != 0xFFFF) {
            MsAtelRequestAdd(3, b, a, c);
        }
        if (d != 0xFFFF) {
            MsAtelRequestAdd(3, b, a, d);
        }
    }
    if (c != 0xFFFF) {
        MsAtelRequestAdd(2, 0, a, c);
    }
    if (d != 0xFFFF) {
        MsAtelRequestAdd(2, 0, a, d);
    }
    ret = MsAtelRequestExe(2, 0, a, f | 4, g, h);
#ifdef FFX_TARGET_SEP28
    if (btl.debugTrace != 0) {
        printf(g_MsAtelRequestCameraFmt, ret, c, d);
    }
#endif
    return ret;
}

int MsAtelRequestMagicCamera(int a, int b, int c, int d, int e, int f, int g, Actor *h, int *k) {
    int id;
    int type;
    int base;
    int ret;

    if (btl.cameraRequestsOff != 0) {
        return -1;
    }
    if (h == 0 && (btl.cameraState == 2 || btl.effectCameraOn != 0)) {
        return -1;
    }
    if (f != 0) {
        MsReturnCameraVisible();
    }
    id = c & 0xFFF;
    type = c >> 12;
    base = 0xFF;
    switch (type) {
    case 2:
        base = 0x44;
        break;
    case 3:
        base = 0x41;
        break;
    case 4:
        base = 0x47;
        break;
    case 6:
        base = 0x4A;
        break;
    }
    MsAtelRequestInit();
    if (base != 0xFF) {
        MsAtelRequestAdd(2, 1, base + a, id);
    }
    if (d != 0xFFFF) {
        MsAtelRequestAdd(2, 1, a, d);
    }
    if (e != 0xFFFF) {
        MsAtelRequestAdd(2, 1, a, e);
    }
    if (b != 0xFF && MsGetRamChrMonster(b) != 0) {
        if (base != 0xFF) {
            MsAtelRequestAdd(3, b, base + a, id);
        }
        if (d != 0xFFFF) {
            MsAtelRequestAdd(3, b, a, d);
        }
        if (e != 0xFFFF) {
            MsAtelRequestAdd(3, b, a, e);
        }
    }
    if (d != 0xFFFF) {
        MsAtelRequestAdd(4, 0, a, d);
    }
    if (e != 0xFFFF) {
        MsAtelRequestAdd(4, 0, a, e);
    }
    if (base != 0xFF) {
        MsAtelRequestAdd(2, 0, base + a, id);
    }
    if (d != 0xFFFF) {
        MsAtelRequestAdd(2, 0, a, d);
    }
    if (e != 0xFFFF) {
        MsAtelRequestAdd(2, 0, a, e);
    }
    ret = MsAtelRequestExe(2, 0, a, g | 4, h, k);
#ifdef FFX_TARGET_SEP28
    if (btl.debugTrace != 0) {
        printf(g_MsAtelRequestMagicCameraFmt, ret, c, type, id, base, ret, d, e);
    }
#endif
    return ret;
}

s32 MsGetVoiceEventFlag(void) {
    if (btl.sceneBanks[1].scene->flags != 0) {
        if (btl.underwater == 0) {
            return 1;
        }
    }
    return 0;
}

extern u8 g_BtlSystemRequestIsVoice;

int MsAtelRequestSystem(int a, int b, Actor *c, int *d) {
    int res = -1;

    if ((u32)a < 8) {
        g_BtlSystemRequestIsVoice = 0;
        MsAtelRequestInit();
        MsAtelRequestAdd(2, 1, 0x3E, a);
        res = MsAtelRequestExe(2, 1, 0x3E, b, c, d);
    } else if ((u32)(a - 8) < 16) {
        g_BtlSystemRequestIsVoice = 1;
        if (MsGetVoiceEventFlag() != 0) {
            MsAtelRequestInit();
            MsAtelRequestAdd(2, 1, 0x3F, a);
            MsAtelRequestAdd(2, 0, 0x3F, a);
            res = MsAtelRequestExe(2, 0, 0x3F, b, c, d);
        } else {
            MsAtelRequestInit();
            MsAtelRequestAdd(2, 1, 0x3F, a);
            res = MsAtelRequestExe(2, 1, 0x3F, b, c, d);
        }
    }
    return res;
}

s32 MsAtelRequestSystemCheckExe(s32 eventIndex, s32 flags, Actor *caller, int *sameActor)
{
    s32 result;

    MsAtelRequestInit();
    MsAtelRequestAdd(2, 1, 0x6C, eventIndex);
    if (MsAtelRequestExe(2, 1, 0x6C, flags, caller, sameActor) >= 0)
    {
        MsAtelParseSysTag(2, 1, 0x6C);
    }
    if (MsGetVoiceEventFlag() != 0)
    {
        MsAtelRequestInit();
        MsAtelRequestAdd(2, 1, 0x89, eventIndex);
        MsAtelRequestAdd(2, 0, 0x89, eventIndex);
        result = MsAtelRequestExe(2, 0, 0x89, flags, caller, sameActor);
        if (result >= 0)
        {
            MsAtelParseSysTag(2, 0, 0x89);
        }
    }
    else
    {
        MsAtelRequestInit();
        MsAtelRequestAdd(2, 1, 0x89, eventIndex);
        result = MsAtelRequestExe(2, 1, 0x89, flags, caller, sameActor);
        if (result >= 0)
        {
            MsAtelParseSysTag(2, 1, 0x89);
        }
    }
    return result;
}

void MsAtelActorWorkInit(int a, int b, int c) {
    int off;
    EvGameState *save = AtelChangeCurrentCtrl(a);
    MsAtelTarget *p = MsAtelGetHandler(a, b, c, &off);

    if (p) {
        AtelInitInternalActorWork(p->actor + off);
    }
    AtelSetCurrentCtrl(save);
}

void MsAtelBindCamera(int unused, int a, int b, int c) {
    int off;
    MsAtelTarget *p = MsAtelGetHandler(a, b, c, &off);

    if (p) {
        MsBindCamera(AtelGetBasicWork(p->actor + off), 2, 0);
#ifdef FFX_TARGET_SEP28
        printf(g_MsAtelBindCameraFmt, a, b, p->actor, off);
#endif
    }
}

void MsAtelCameraPriority(int a, int b, int c, int v) {
    int off;
    MsAtelTarget *p = MsAtelGetHandler(a, b, c, &off);
    int *q;

    if (p) {
        q = AtelGetCameraWorkAdrs(AtelGetBasicWork(p->actor + off));
        if (*q) {
            MsCameraPriority(*q, v);
        }
    }
}

int MsAtelRequestCancel(s32 a, s32 b, s32 c)
{
    int base;
    int result;
    EvGameState *saved;
    MsAtelTarget *entry;

    result = -1;
    saved = AtelChangeCurrentCtrl(a);
    entry = MsAtelGetHandler(a, b, c, &base);
    if (entry != 0)
    {
        result = 0;
        AtelSkipReqLevel2(entry->actor + base, 0);
        AtelExecReturn2(entry->actor + base, 0, 0);
        AtelDecodeSignal(entry->actor + base, -1);
    }
    AtelSetCurrentCtrl(saved);
    return result;
}

int MsAtelCamRegist(BattleEffectScript *o) {
    if (o != 0) {
        MsAtelActorWorkInit(2, 0, 0);
        MsAtelActorWorkInit(2, 0, 1);
        MsAtelActorWorkInit(2, 0, 2);
        g_MsAtelCamScript = (u8 *)o + o->scriptOffset;
        g_MsAtelCamRequestTable = (MsAtelRequestTable *)((u8 *)o + o->requestTableOffset);
        MsAtelRegist(2, 0, g_MsAtelCamScript);
        MsAtelSetUp(2);
        g_MsAtelCamActive = -1;
#ifdef FFX_TARGET_SEP28
        if (g_BtlDebugTrace != 0) {
            printf(g_MsAtelCamRegistFmt, o);
        }
#endif
        return -1;
    }
    return 0;
}

void MsAtelCamInit(void) {
    g_MsAtelCamActive = 0;
    g_MsAtelCamScript = 0;
    g_MsAtelCamRequestTable = 0;
    g_MsAtelRegistry[2].count = 0;
    g_MsAtelRegistry[2].actorWork = 0;
    g_MsAtelRegistry[2].actorBytes = 0;
    g_MsAtelRegistry[2].localWork = 0;
    g_MsAtelRegistry[2].localBytes = 0;
}

#ifdef FFX_TARGET_SEP28
extern char g_MsCameraFreeFmt[];
#endif

void MsAtelCamFree(void) {
    if (g_MsAtelCamActive != 0) {
#ifdef FFX_TARGET_SEP28
        if (btl.debugTrace != 0) {
            printf(g_MsCameraFreeFmt);
        }
#endif
        MsAtelCamInit();
        AtelCtrlRemove(4);
    }
}
