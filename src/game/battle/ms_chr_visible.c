/* tu_184 0x1b5298-0x1b63b8: low; ~Ms (config/tu_map.tsv) */
/* Setters and getters by character id. The larger part sets how a character is shown: visibility, transparency,
 * specular light, shadow and body collision. All but the last also act on its weapons and on characters linked to it.
 * Visibility, shadow and collision keep several requests per character; a character is visible only if all four of
 * its requests allow it. Used by the battle code and by many effect overlays. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/battle_fx_ext.h"

#ifdef FFX_TARGET_SEP28
extern char g_MsTransparentVisibleFmt[];
#endif

int MsSetChrFormation(int arg, int formation) {
    u8 id = arg;
    BtlChr *c;
    if (MsBtlChrNumCheck(id)) {
        c = MsGetChr(id);
        c->movePosition.formation = c->battlePosition.formation = formation;
        return -1;
    }
    return 0;
}

int MsSetChrMoveFlag(int arg, int flag) {
    u8 id = arg;
    if (MsBtlChrNumCheck(id)) {
        MsGetChr(id)->moveFlag = flag;
        return -1;
    }
    return 0;
}

int MsGetChrDist(int arg) {
    u8 id = arg;
    if (MsBtlChrNumCheck(id)) {
        return MsGetChr(id)->distance;
    }
    return 0;
}

u8 MsGetChrGroup(int id) {
    if (MsBtlChrNumCheck((u8)id)) {
        return MsGetChr((u8)id)->group & 7;
    }
    return 0;
}

int MsGetChrFly(int id) {
    if (MsBtlChrNumCheck((u8)id)) {
        return MsGetChr((u8)id)->flying;
    }
    return 0;
}

float MsGetChrGround(int arg) {
    u8 id = arg;
    if (MsBtlChrNumCheck(id) != 0) {
        BtlChr *c = MsGetChr(id);
        if (c->chr != 0) {
            return Ch_GetJimen(c->chr);
        }
    }
    return 0.0f;
}

#ifdef FFX_BTL_LEGACY
int MsGetChrEventFlag(int a) {
    u8 id = a;
    if (MsBtlChrNumCheck(id)) {
        return MsGetChr(id)->eventChr;
    }
    return 0;
}
#else
int MsGetChrEventFlag(int a, int b) {
    int r = 0;
    u8 id = a;
    if (MsBtlChrNumCheck(id) != 0) {
        BtlChr *c = MsGetChr(id);
        u16 v;
        r = c->eventChr;
        v = c->eventFlag;
        if (r != 0 && v != 0xFF && v != b) {
            r = 2;
        }
    }
    return r;
}
#endif

int MsGetChrCursorFlag(int arg) {
    u8 id = arg;
    if (MsBtlChrNumCheck(id)) {
        return MsGetChr(id)->cursorOn;
    }
    return 0;
}

u8 MsGetChrEffectLevel(u8 id) {
    BtlChr *c;
    if (MsBtlChrNumCheck(id)) {
        c = MsGetChr(id);
        if (c->chr != 0) {
            return Ch_EffectGetEffectLevel(c->chr);
        }
    }
    return 0;
}

u8 MsGetChrEffectVariable(int arg) {
    u8 id = arg;
    if (MsBtlChrNumCheck(id)) {
        return MsGetChr(id)->effectVar;
    }
    return 0;
}

u8 MsGetChrLimitType(u8 id) {
    if (MsBtlChrNumCheck(id)) {
        return MsGetChr(id)->params.overdriveMode;
    }
    return 0;
}

int MsGetChrLimitGauge(int arg) {
    u8 id = arg;
    if (MsBtlChrNumCheck(id)) {
        return MsGetChr(id)->params.overdrive;
    }
    return 0;
}

s32 MsGetChrMotionSignal(int arg) {
    u8 id = arg;
    if (MsBtlChrNumCheck(id)) {
        return MsGetChr(id)->motionSignals;
    }
    return 0;
}

int MsGetChrLimitGaugeMax(int arg) {
    u8 id = arg;
    if (MsBtlChrNumCheck(id)) {
        return MsGetChr(id)->params.maxOverdrive;
    }
    return 0;
}

int MsSetAllVisible(int id) {
    return MsSetPlayersVisible(id) + MsSetMonsVisible(id);
}

int MsSetPlayersVisible(int visible) {
    int i;
    for (i = 0; i < 18; i++) {
        MsGetChr(i);
        MsSetChrVisible(i, visible);
    }
    return 18;
}

int MsSetMonsVisible(int visible) {
    int i;
    for (i = 0x14; i < 0x1C; i++) {
        MsGetChr(i);
        MsSetChrVisible(i, visible);
    }
    return 8;
}

void MsSetChrVisibleCameraAll(int visible) {
    int i;
    for (i = 0; i < 0x1F; i++) {
        MsSetChrVisibleCamera(i, visible);
    }
}

int MsSetChrVisibleMain(int id, int visible) {
    return msSetChrVisibleReq(id, 0, visible);
}

int MsSetChrVisibleAppear(int id, int visible) {
    return msSetChrVisibleReq(id, 1, visible);
}

int MsSetChrVisible(int id, int visible) {
    return msSetChrVisibleReq(id, 2, visible);
}

int MsSetChrVisibleCamera(int id, int visible) {
    g_BtlCameraVisibleChanged = 1;
    return msSetChrVisibleReq(id, 3, visible);
}


int msSetChrVisibleReq(int id, int requester, int visible) {
    int r = 0;
    int shown = 1;
    int i;
    BtlChr *c;
    Chr *chr;
    Chr *wchr;

    id &= 0xFF;
    c = MsGetChr(id);

    c->visible[requester] = visible;
    chr = c->chr;
    for (i = 0; i < 4; i++) {
        if (c->visible[i] == 0) {
            shown = 0;
        }
    }
    wchr = chr;
    c->shown = shown;
    if (shown != 0 && (s8)c->bindEffectRequested != 0) {
        if (wchr != 0) {
            c->bindEffectRequested = 0;
            c->bindEffectActive = 1;
            op_et_bindeff(wchr);
        }
    }
    if (wchr != 0) {
        if (shown != 0) {
            Ch_SetHideBattle(chr, 0);
            Ch_SetHideEffect(chr, 0);
            Ch_EnMapID(chr, c->enMapId);
            Ch_SetCalcNorm(chr, c->calcNorm);
            msSetChrShadowReq(c, 1, -1);
        } else {
            Ch_SetHideBattle(chr, 1);
            Ch_SetHideEffect(chr, 1);
            Ch_EnMapID(chr, 0);
            Ch_SetCalcNorm(chr, 0);
            msSetChrShadowReq(c, 1, 0);
        }
        msSetChrBodyHit(c, 1, shown);
        r = 1;
    }
    if (c->specialWeaponId != 0xFF) {
        msSetChrVisibleReq(c->specialWeaponId, requester, visible);
    }
    if (c->linkCount != 0) {
        for (i = 0; i < 0x1F; i++) {
            if (MsGetChr(i)->linkParent == id) {
                msSetChrVisibleReq(i, requester, visible);
            }
        }
    }
    if (c->weaponVisible == 0) {
        shown = 0;
    }
    for (i = 0; i < 2; i++) {
        BtlChr *s = MsGetWeapon(id, i);
        if (s != 0) {
            wchr = s->chr;
            if (wchr != 0) {
                if (shown != 0) {
                    Ch_SetHideBattle(wchr, 0);
                    Ch_SetHideEffect(wchr, 0);
                    Ch_EnMapID(wchr, s->enMapId);
                    Ch_SetCalcNorm(wchr, s->calcNorm);
                    msSetChrShadowReq(s, 1, -1);
                } else {
                    Ch_SetHideBattle(wchr, 1);
                    Ch_SetHideEffect(wchr, 1);
                    Ch_EnMapID(wchr, 0);
                    Ch_SetCalcNorm(wchr, 0);
                    msSetChrShadowReq(s, 1, 0);
                }
                msSetChrBodyHit(s, 1, shown);
            }
        }
    }
    return r;
}

int MsSetChrVisibleBtl2Event(u8 id, int requester, int visible) {
    int r = 0;
    int shown = 1;
    int i;
    BtlChr *c = MsGetChr(id);
    Chr *chr;

    c->visible[requester] = visible;
    for (i = 0; i < 4; i++) {
        if (c->visible[i] == 0) {
            shown = 0;
        }
    }
    chr = c->chr;
    if (chr != 0) {
        Ch_SetHideBattle(chr, 0);
        Ch_SetHideEffect(chr, 0);
        if (shown == 0) {
            c->visibleOut = 0;
            Ch_SetHideEvent(chr, 1);
        }
        r = 1;
    }
    for (i = 0; i < 2; i++) {
        BtlChr *s = MsGetWeapon(id, i);
        if (s != 0) {
            chr = s->chr;
            if (chr != 0) {
                Ch_SetHideBattle(chr, 0);
                Ch_SetHideEffect(chr, 0);
                if (shown == 0) {
                    Ch_SetHideEvent(chr, 1);
                }
            }
        }
    }
    return r;
}

int MsSetChrVisibleEvent(int arg, s32 hide) {
    u8 id = arg;
    int r = 0;
    int i;
    BtlChr *c;
    c = MsGetChr(id);
    if (c->chr != 0) {
        Ch_SetHideEvent(c->chr, hide);
        r = 1;
    }
    for (i = 0; i < 2; i++) {
        c = MsGetWeapon(id, i);
        if (c != 0 && c->chr != 0) {
            Ch_SetHideEvent(c->chr, hide);
        }
    }
    return r;
}

void MsReturnCameraVisible(void) {
    if (btl.cameraVisibleChanged != 0) {
        btl.cameraVisibleChanged = 0;
        MsSetChrVisibleCameraAll(1);
    }
}


int MsSetChrTransparent(int id, float opacity, int frames)
{
    BtlChr *c;
    BtlChr *s;
    int r;
    int i;

    id &= 0xFF;
    r = 0;
    c = MsGetChr(id);
    c->opacity = opacity;
    if (c->chr != 0) {
        Ch_SetTransparent(c->chr, opacity, frames);
        r = 1;
    }
    for (i = 0; i < 2; i++) {
        s = MsGetWeapon(id, i);
        if (s != 0) {
            s->opacity = opacity;
            if (s->chr != 0) {
                Ch_SetTransparent(s->chr, opacity, frames);
            }
        }
    }
    if (c->linkCount != 0) {
        for (i = 0; i < 0x1F; i++) {
            if (MsGetChr(i)->linkParent == id) {
                MsSetChrTransparent(i, opacity, frames);
            }
        }
    }
    return r;
}

int MsSetChrTransparentVisible(int id, float from, float to, int frames, int flags)
{
    BtlChr *c;
    BtlChr *s;
    Chr *chr;
    int r;
    int i;

    id &= 0xFF;
    r = 0;
    c = MsGetChr(id);
    chr = c->chr;
#ifdef FFX_TARGET_SEP28
    printf(g_MsTransparentVisibleFmt, id, from, to, frames, flags, chr);
#endif
    if (chr != 0 && (flags & 1)) {
        c->opacity = to;
        c->appearInvisibleFlag = 0;
        r = 1;
        MsSetChrVisibleAppear(id, 1);
        Ch_SetTransparent(chr, from, 0);
        Ch_SetTransparent(chr, to, frames);
        for (i = 0; i < 2; i++) {
            s = MsGetWeapon(id, i);
            if (s != 0) {
                chr = s->chr;
                s->opacity = to;
                if (chr != 0) {
                    Ch_SetTransparent(chr, from, 0);
                    Ch_SetTransparent(chr, to, frames);
                }
            }
        }
        if (c->linkCount != 0) {
            for (i = 0; i < 0x1F; i++) {
                if (MsGetChr(i)->linkParent == id) {
                    MsSetChrTransparentVisible(i, from, to, frames, flags);
                }
            }
        }
    }
    return r;
}

int MsSetChrSpecular(int id, float alpha, int frames)
{
    BtlChr *c;
    BtlChr *s;
    int r;
    int i;

    id &= 0xFF;
    r = 0;
    c = MsGetChr(id);
    if (c->chr != 0) {
        Ch_SetSpecularAlpha(c->chr, alpha, frames);
        r = 1;
    }
    for (i = 0; i < 2; i++) {
        s = MsGetWeapon(id, i);
        if (s != 0 && s->chr != 0) {
            Ch_SetSpecularAlpha(s->chr, alpha, frames);
        }
    }
    if (c->linkCount != 0) {
        for (i = 0; i < 0x1F; i++) {
            if (MsGetChr(i)->linkParent == id) {
                MsSetChrSpecular(i, alpha, frames);
            }
        }
    }
    return r;
}

void MsSetAllBodyHit(int on) {
    int i;
    for (i = 0; i < 0x1F; i++) {
        msSetChrBodyHit(MsGetChr(i), 2, on);
    }
}

void MsClearBodyHitBits(int mask) {
    int i;
    for (i = 0; i < 0x1F; i++) {
        if ((mask >> i) & 1) {
            msSetChrBodyHit(MsGetChr(i), 2, 0);
        }
    }
}

Chr *MsSetChrBodyHitById(u8 id, int on) {
    return msSetChrBodyHit(MsGetChr(id), 2, on);
}

Chr *msSetChrBodyHit(BtlChr *c, int requester, int on)
{
    Chr *chr = c->chr;
    int k;
    s8 all;

    if (on >= 0 && requester < 4) {
        c->bodyHitRequests[requester] = on;
    }
    all = 1;
    for (k = 0; k < 4; k++) {
        if (c->bodyHitRequests[k] == 0) {
            all = 0;
            break;
        }
    }
    c->bodyHitFlag = all;
    if (chr != 0) {
        Ch_EnBodyHit(chr, all);
    }
    return chr;
}

int MsSetChrShadow(int id, int entry) {
    return MsSetChrShadowMode(id, 2, entry);
}

int MsSetChrShadowMode(int id, int requester, int entry)
{
    BtlChr *c;
    BtlChr *s;
    int k;

    id &= 0xFF;
    c = MsGetChr(id);
    msSetChrShadowReq(c, requester, entry);
    for (k = 0; k < 2; k++) {
        s = MsGetWeapon(id, k);
        if (s != 0) {
            msSetChrShadowReq(s, requester, entry);
        }
    }
    if (c->linkCount != 0) {
        for (k = 0; k < 0x1F; k++) {
            if (MsGetChr(k)->linkParent == id) {
                MsSetChrShadowMode(k, requester, entry);
            }
        }
    }
    return 0;
}

Chr *msSetChrShadowReq(BtlChr *c, int requester, int entry)
{
    Chr *chr = c->chr;
    int k;
    s8 sel;
    s8 mode;

    if (requester < 3) {
        c->shadowRequests[requester] = entry;
    }
    sel = 0;
    for (k = 0; k < 3; k++) {
        if (c->shadowRequests[k] >= 0) {
            sel = c->shadowRequests[k];
            if (sel == 0) {
                break;
            }
        }
    }
    c->shadowEntry = sel;
    mode = c->shadowModes[sel];
    c->shadowMode = mode;
    if (chr != 0) {
        Ch_SetShadowMode(chr, mode);
    }
    return chr;
}
