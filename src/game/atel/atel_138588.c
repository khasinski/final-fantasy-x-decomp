/* tu_069 0x138588-0x13a5d8: low; ~Atel (config/tu_map.tsv) */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

void AtelClearLoveParamDisable(void) {
    D_0058E440 = 0;
}

u32 func_00138598(void) {
    return D_0058E440;
}

void AtelSetLoveParamDisable(int bit, int on) {
    if (bit < 8) {
        if (on) {
            D_0058E440 |= 1 << bit;
        } else {
            D_0058E440 &= ~(1 << bit);
        }
    }
}

void func_001385F8(void) {
    int i;

    D_0058E488 = 0;
    for (i = 0; i < 16; i++) {
        D_0058E488 |= D_0058E448[i];
    }
}

u32 func_00138638(void) {
    return D_0058E488;
}

void Atel_SetBindMask(int id)
{
    if (id < 0x200) {
        D_0058E448[id / 32] |= 1 << (id % 32);
        func_001385F8();
    }
}

void Atel_ClearBindMask(int id)
{
    if (id < 0x200) {
        D_0058E448[id / 32] &= ~(1 << (id % 32));
        func_001385F8();
    }
}

void AtelAllClearBindMask(void) {
    int i;

    for (i = 15; i >= 0; i--) {
        D_0058E448[i] = 0;
    }
    func_001385F8();
}

int func_00138738(void) {
    int n = D_00325A34;

    n += D_003258F4;
    n += D_00326404;
    n += D_00325A94;
    n += D_0032586C;
    n += D_00325ABC;
    n += D_00325D54;
    n += D_00326024;
    n += D_0032605C;
    n += D_00326164;
    n += D_0032631C;
    return n;
}

char *func_001387C0(void) {
    return D_0056A688;
}

void func_001387D0(int a, int b, int c) {
    D_0058E434 = a;
    D_0058E438 = b;
    D_0058E43C = c;
}

void func_001387F0(void) {
    D_0058E940 = 0;
}

void func_00138800(int a, int b) {
    int i = D_0058E940;

    D_0058E948[i] = a;
    D_0058E968[i] = b;
    D_0058E940 = i + 1;
}

void Atel_FadeOutQueuedSeps(void) {
    int i;

    for (i = 0; i < D_0058E940; i++) {
        SndSepVolumeFadeOut(D_0058E948[i], D_0058E968[i]);
    }
    func_001387F0();
}

void AtelBindEff2On(Actor *a, int mode) {
    op_et_bindeff2(a->character);
    op_et_bindeff2_draw_on(a->character);
    switch (mode) {
    case 0:
        op_et_bindeff2_walk_on(a->character);
        a->flags38.raw |= 0x20;
        break;
    case 1:
        func_00299A00(a->character);
        a->flags38.raw |= 0x40;
        break;
    case 2:
        op_et_bindeff2_water_on(a->character);
        a->flags38.raw |= 0x80;
        break;
    }
}

void func_00138970(Actor *a, int mode) {
    switch (mode) {
    case 0:
        op_et_bindeff2_walk_off(a->character);
        a->flags38.raw &= ~0x20;
        break;
    case 1:
        func_002999B8(a->character);
        a->flags38.raw &= ~0x40;
        break;
    case 2:
        op_et_bindeff2_water_off(a->character);
        a->flags38.raw &= ~0x80;
        break;
    }
    if ((a->flags38.bits.b5 | a->flags38.bits.b6 | a->flags38.bits.b7) == 0) {
        op_et_bindeff2_draw_off(a->character);
        op_et_bindeff2_off(a->character);
    }
}

void func_00138A48(void) {
    D_0058E424 = 0;
}

void func_00138A58(int bit) {
    D_0058E424 |= 1 << bit;
}

void func_00138A78(int bit) {
    D_0058E424 &= ~(1 << bit);
}

u32 func_00138A98(void) {
    return D_0058E424;
}

void func_00138AA8(void)
{
    SaveData *r = TkGetSaveEventAddress();
    u32 limit;
    int v;

    D_0058E93C++;
    limit = FFXGetVideoMode() ? 50 : 60;
    if (D_0058E93C >= limit) {
        v = r->playSeconds;
        if (v < 0) {
            r->playSeconds = 0;
        } else if (v < 0x36EE7F) {
            v++;
            r->playSeconds = v;
        } else {
            r->playSeconds = 0x36EE7F;
        }
        D_0058E93C = 0;
    }
}

void func_00138B40(AtelEventHook a, AtelEventHook b) {
    D_0058E934 = a;
    D_0058E938 = b;
}

void func_00138B58(void) {
    if (D_0058E934 != 0) {
        D_0058E934();
    }
}

void func_00138B80(void) {
    if (D_0058E938 != 0) {
        D_0058E938();
    }
}

int MsBattleCheck_thunk(void) {
    return MsBattleCheck();
}

int func_00138BC8(void) {
    return D_0058E931;
}

void func_00138BD8(int v) {
    D_0058E931 = v;
}

int func_00138BE8(void) {
    return D_0058E408;
}

void func_00138BF8(int v) {
    D_0058E408 = v;
}

void func_00138C08(void) {
    D_0058E932 = 0;
}

void func_00138C18(int bit) {
    D_0058E932 &= ~(1 << bit);
}

void func_00138C38(int bit) {
    D_0058E932 |= 1 << bit;
}

int func_00138C58(void) {
    return D_0058E932 | 1;
}

int func_00138C68(void) {
    return D_0058E930;
}

void AtelSetMenuExecStatus(int v) {
    D_0058E930 = v;
}

float func_00138C88(void) {
    return 1.0f;
}

int Atel_SetSaveEventBit(int bit) {
    SaveData *r = TkGetSaveEventAddress();
    int i = bit / 32;

    bit -= i * 32;
    if (i >= 2) {
        return 0;
    }
    r->scriptFlags[i] |= 1U << bit;
    return 1;
}

int func_00138D10(int n) {
    int *w = TkGetSaveEventAddress()->scriptFlags;

    return (w[n / 32] >> n) & 1;
}

AtelExpansion *AtelGetBinHdrExpand(ScrBlobQ *p) {
    int off = p->expansionOffset;

    return off ? (AtelExpansion *)((char *)p + off) : 0;
}

AtelExpansionExtra *func_00138D78(ScrBlobQ *p) {
    AtelExpansionExtra *r = 0;
    AtelExpansion *q = AtelGetBinHdrExpand(p);

    if (q != 0) {
        if (q->extraOffset != 0) {
            r = (AtelExpansionExtra *)((char *)p + q->extraOffset);
        }
    }
    return r;
}

int AtelGetBinHdrExpandAddChr(ScrBlobQ *p) {
    AtelExpansion *q = AtelGetBinHdrExpand(p);
    int v = 0;

    if (q != 0) {
        v = q->addChr;
    }
    return v;
}

int func_00138DF0(ScrBlobQ *p) {
    AtelExpansion *q = AtelGetBinHdrExpand(p);
    int v = 0;

    if (q != 0) {
        v = q->music;
    }
    return v;
}

AtelSoundRecord *func_00138E20(ScrBlobQ *p) {
    AtelExpansion *q = AtelGetBinHdrExpand(p);

    if (q == 0) {
        return 0;
    }
    return q->footWorkOffset ? (AtelSoundRecord *)((char *)p + q->footWorkOffset) : 0;
}

int func_00138E60(ScrBlobQ *p) {
    AtelExpansion *q = AtelGetBinHdrExpand(p);
    int v = 0;

    if (q != 0) {
        v = q->w8;
    }
    return v;
}

int Atel_BinTableCount(ScrBlobQ *p) {
    AtelExpansion *f = AtelGetBinHdrExpand(p);

    return f ? (f->actorsOffset ? ((AtelActorTable *)((char *)p + f->actorsOffset))->count : 0) : 0;
}

int Atel_BinTableEntryA(ScrBlobQ *p, int i) {
    AtelExpansion *f = AtelGetBinHdrExpand(p);

    return f ? (f->actorsOffset ? ((AtelActorTable *)((char *)p + f->actorsOffset))->entries[i].id : 0) : 0;
}

int Atel_BinTableEntryB(ScrBlobQ *p, int i) {
    AtelExpansion *f = AtelGetBinHdrExpand(p);

    return f ? (f->actorsOffset ? ((AtelActorTable *)((char *)p + f->actorsOffset))->entries[i].flags : 0) : 0;
}

char *Atel_GetBinHdrExpandName(ScrBlobQ *p) {
    AtelExpansion *q = AtelGetBinHdrExpand(p);

    if (q != 0) {
        if (q->w10 != 0) {
            return (char *)p + q->w10;
        }
    }
    return D_0056A6A0;
}

float func_00138FC8(ScrBlobQ *p) {
    AtelExpansion *q = AtelGetBinHdrExpand(p);

    if (q != 0) {
        return q->guideRotation;
    }
    return 0.0f;
}

float Atel_GetBinHdrFloat(ScrBlobQ *p, int i) {
    AtelExpansionExtra *r = func_00138D78(p);

    if (r == 0) {
        return func_00138FC8(p);
    }
    return r->guideRotations[i];
}

char *func_00139048(ScrBlobQ *p) {
    AtelExpansionExtra *r = func_00138D78(p);
    char *v = 0;

    if (r != 0) {
        v = (char *)p + r->soundEventOffset;
    }
    return v;
}

int func_00139080(ScrBlobQ *p) {
    AtelExpansion *f = AtelGetBinHdrExpand(p);

    return f ? (f->guideActorsOffset ? ((AtelGuideActors *)((char *)p + f->guideActorsOffset))->count : 0) : 0;
}

int func_001390C8(ScrBlobQ *p, int i) {
    AtelExpansion *f = AtelGetBinHdrExpand(p);

    return f ? (f->guideActorsOffset ? ((AtelGuideActors *)((char *)p + f->guideActorsOffset))->entries[i].actorId : 0) : 0;
}

int func_00139120(ScrBlobQ *p, int i) {
    AtelExpansion *f = AtelGetBinHdrExpand(p);

    return f ? (f->guideActorsOffset ? ((AtelGuideActors *)((char *)p + f->guideActorsOffset))->entries[i].flags : 0) : 0;
}

AtelFootTable *func_00139178(ScrBlobQ *p, int kind, int i) {
    AtelExpansion *q = AtelGetBinHdrExpand(p);
    AtelFootTable *r = 0;

    if (q != 0) {
        switch (kind) {
        case 0:
            kind = q->footOffset0;
            break;
        case 1:
            kind = q->footOffset1;
            break;
        case 2:
            kind = q->footOffset2;
            break;
        case 3:
            kind = q->footOffset3;
            break;
        }
        if (kind != 0) {
            u16 *t = (u16 *)((char *)p + kind);
            u16 *e = t + i;
            int h = *e;

            r = (AtelFootTable *)((char *)t + h);
            if (h == 0) {
                r = 0;
            }
        }
    }
    return r;
}

AtelSoundTable *func_00139228(ScrBlobQ *p) {
    AtelExpansion *q = AtelGetBinHdrExpand(p);
    AtelSoundTable *r = 0;

    if (q != 0) {
        if (q->soundTableOffset != 0) {
            r = (AtelSoundTable *)((char *)p + q->soundTableOffset);
        }
    }
    return r;
}

int func_00139268(ScrBlobQ *p) {
    AtelSoundTable *x = func_00139228(p);
    int v = 0;

    if (x != 0) {
        v = x->count;
    }
    return v;
}

typedef struct AtelKeyEntry {
    u16 key, key2;
    int value;
} AtelKeyEntry;

typedef struct AtelKeyTable {
    int count;
    AtelKeyEntry entries[1];
} AtelKeyTable;

int func_00139298(AtelKeyTable *t, int key, int key2) {
    if (key == D_0058E40C && key == D_0058E410) {
        return D_0058E414;
    }
    return -1;
}

AtelKeyTable *func_001392C8(ScrBlobQ *p) {
    AtelExpansionExtra *s = func_00138D78(p);
    AtelKeyTable *r = 0;

    if (s != 0) {
        if (s->keyTableOffset != 0) {
            r = (AtelKeyTable *)((char *)p + s->keyTableOffset);
        }
    }
    return r;
}

void func_00139308(int unused, int key, int key2) {
    AtelKeyTable *tbl;
    AtelKeyEntry *e;
    EvGameState *old;
    int i;
    int j;
    int n;

    if (MsBattleCheck_thunk() == 0) {
        tbl = 0;
        old = AtelChangeCurrentCtrl(0);
        if (D_0058E3D8->script != 0) {
            tbl = func_001392C8(D_0058E3D8->script);
        }
        if (tbl != 0) {
            i = func_00139298(tbl, key, key2);
            n = tbl->count;
            while (i >= 0) {
                j = i + 1;
                if (j >= n) {
                    i = -1;
                } else {
                    e = &tbl->entries[j];
                    i = -1;
                    if (e->key == key && e->key2 == key2) {
                        i = j;
                    }
                }
            }
        }
        AtelSetCurrentCtrl(old);
    }
}

char *func_00139400(ScrBlobQ *p) {
    AtelExpansion *q = AtelGetBinHdrExpand(p);

    if (q != 0) {
        if (q->listOffset != 0) {
            return (char *)p + q->listOffset;
        }
    }
    return D_0030B900;
}

u16 *func_00139440(int dump) {
    EvGameState *old = AtelChangeCurrentCtrl(0);
    u16 *tbl;
    int n;

    if (D_0058E3D8->script != 0) {
        tbl = (u16 *)func_00139400(D_0058E3D8->script);
    } else {
        tbl = (u16 *)D_0030B900;
    }
    AtelSetCurrentCtrl(old);
    if (dump != 0) {
        for (n = *tbl; n != 0; n--) {
        }
    }
    return tbl;
}

void AtelEventRemoveGuideMap(void) {
    EvGameState *v = AtelChangeCurrentCtrl(0);

    if (D_0058E3D8->flags.w & 0x8000) {
        D_0058E3D8->flags.w &= ~0x8000;
        func_0019CD00();
    }
    AtelSetCurrentCtrl(v);
}

void func_00139538(void) {
    EvGameState *v = AtelChangeCurrentCtrl(0);

    if ((D_0058E3D8->flags.w & 0x8000) == 0) {
        D_0058E3D8->flags.w |= 0x8000;
        func_0019CCF8();
    }
    AtelSetCurrentCtrl(v);
}

void AtelEventSetupGuideMap(void) {
    func_00139538();
    Yn_GuideMapSetMode(0);
}

void Atel_AddLoveParam(int id, int b) {
    SaveData *r;
    int add;
    int v;
    int i;
    int bit;

    if (D_0058E3D8->flags.w & 0x400000) {
        if (b != 0) {
            return;
        }
        if (AtelIsBind(id) == 0) {
            return;
        }
        r = TkGetSaveEventAddress();
        id = AtelGetBasicWork(id)->boundPcId;
        if ((u32)id >= 8) {
            return;
        }
        if (((s32)func_00138598() >> id) & 1) {
            return;
        }
        add = 0;
        if (MsGetSaveChrFemale(id) == 1) {
            add = D_0058E3D8->h4;
        }
        if (MsGetSaveChrMan(id) == 1) {
            add = D_0058E3D8->h6;
        }
        v = func_0013A238();
        bit = v % 32;
        i = v / 32;
        if (i < 20) {
            if (((s32)r->loveEventBits[i] >> bit) & 1) {
                return;
            }
            r->loveEventBits[i] |= 1U << bit;
            r->loveParams[id] += add;
            D_0058E3D8->lastLoveParamId = id;
        }
    }
}

void func_00139700(int a, int b, int c) {
    if (a > 0) {
        if (c != 0) {
            if (b != 0) {
                func_00172FC8(a, 0);
            } else {
                func_00172FC8(a, 0);
            }
        } else {
            if (b != 0) {
                func_00172F80(a, 0);
            } else {
                func_00172F80(a, 0);
            }
        }
    }
}

void func_00139748(int a) {
    TkSetEventJumpMapNo(a, 0);
    func_00139700(a, 0, 0);
}

void AtelMapLoadBtl(int a) {
    TkSetEventJumpMapNo(a, 0);
    func_00139700(a, 0, 1);
}

void AtelMapLoadNoCache(int a) {
    TkSetEventJumpMapNo(a, 0);
    func_00139700(a, 1, 0);
}

extern int Atel_AddSepLoad(int, int);
extern void AtelClearSepLoadCount(void);
extern void func_002D7CA0(int, int, int, int, int, int, int, int);

void Atel_LoadEventSeps(ScrBlobQ *unused, int mode, int bit) {
    int arr[16];
    int i;
    EvGameState *old;
    ScrBlobQ *p48;
    int count;
    int n;

    for (i = 15; i >= 0; i--) {
        arr[i] = -1;
    }
    n = 0;
    old = AtelChangeCurrentCtrl(0);
    p48 = D_0058E3D8->script;
    count = Atel_BinTableCount(p48);
    AtelClearSepLoadCount();
    for (i = 0; i < count; i++) {
        int id = Atel_BinTableEntryA(p48, i);
        int skip = 1;
        int flags = Atel_BinTableEntryB(p48, i);
        if (mode != 0) {
            if (bit >= 0 && ((func_00138C58() >> bit) & 1)) {
                if ((flags >> (bit + 16)) & 1) {
                    skip = 1;
                } else {
                    skip = 0;
                }
            } else if (flags & 1) {
                skip = Atel_AddSepLoad(id, flags);
            } else {
                skip = 1;
            }
        } else {
            if (flags & 2) {
                if (!(flags & 4)) {
                    skip = Atel_AddSepLoad(id, flags);
                }
            } else if (flags & 8) {
                skip = Atel_AddSepLoad(id, flags);
            }
        }
        if (skip != 1 && !(id & 0x80000000)) {
            arr[n] = id;
            if (n <= 14) {
                n++;
            }
        }
    }
    if (bit >= 0) {
        func_00138C18(bit);
    }
    AtelSetCurrentCtrl(old);
    if (arr[0] != -1) {
        func_002D7CA0(arr[0], arr[1], arr[2], arr[3], arr[4], arr[5], arr[6], arr[7]);
    } else {
        SndSepClearAll();
    }
    func_00138C08();
}

void func_00139A00(ScrBlobQ *p, int b) {
    Atel_LoadEventSeps(p, b, -1);
}

void func_00139A08(ScrBlobQ *p) {
    func_002D64A0(func_00138E20(p));
}

void AtelEventSetUpSep(ScrBlobQ *a, AtelSepHeader *b, int c) {
    EvGameState *v = AtelChangeCurrentCtrl(0);

    if (c == 1) {
        D_0058E3D8->sepHeader = b;
    }
    func_00149080(a, b, c, -1, 0);
    SndSyncTrans(1);
    AtelSetCurrentCtrl(v);
    AtelSetSnd3dVolumeTotalRatio(0.0f);
    AtelSetSnd3dVolumeDiffRatio(0.016666668f);
}

void AtelEventRemoveSep(int a) {
    EvGameState *v;

    SndStopStream();
    v = AtelChangeCurrentCtrl(0);
    if (D_0058E3D8->script != 0) {
        func_00139A00(D_0058E3D8->script, a);
        AtelSetCurrentCtrl(v);
    }
}

int func_00139B30(int n) {
    if (TkGetSaveEventAddress()->effectMode != 0) {
        n = n / 2;
    }
    return n;
}

extern s32 D_0030B8C4;
typedef struct {
    s32 id;
    u32 flags;
} BgSepEntry;
extern BgSepEntry D_0058E8F0[];

void AtelEventKickBGSep(ScrBlobQ *p, int flag)
{
    int n = Atel_BinTableCount(p);
    int i;

    if (flag != 0) {
        Atel_FadeOutQueuedSeps();
    }
    for (i = 0; i < n; i++) {
        int id = Atel_BinTableEntryA(p, i);
        int bits = Atel_BinTableEntryB(p, i);
        int ok;

        if (!(bits & 2)) {
            continue;
        }
        if (flag != 0) {
            if (bits & 0x80) {
                ok = 0;
            } else {
                ok = 1;
            }
        } else {
            if (bits & 4) {
                ok = 1;
            } else {
                ok = 0;
            }
        }
        if (bits & 0x300) {
            ok = 0;
        }
        if (ok != 0) {
            int vol;
            int playVol;
            int j;

            if (bits & 0x30) {
                vol = 0;
            } else {
                vol = func_00139B30(0x7F);
            }
            playVol = (bits & 0x1C00) ? 0 : vol;
            for (j = 0; j < D_0030B8C4; j++) {
                if (D_0058E8F0[j].flags & 0x8000) {
                    if (id != D_0058E8F0[j].id) {
                        ok = 1;
                    } else {
                        ok = 0;
                        break;
                    }
                }
            }
            if (ok != 0) {
                int fade;

                SndSepPlay(id, 0x3F, playVol);
                fade = 0;
                if (bits & 0x400) {
                    fade = 0xF0;
                }
                if (bits & 0x800) {
                    fade = 0x78;
                }
                if (bits & 0x1000) {
                    fade = 0x168;
                }
                if (fade != 0) {
                    SndSepVolumeTranslate(id, fade, vol);
                }
            }
        }
    }
}

void Atel_TranslateBGSeps(int a, int b, int c) {
    SaveData *r = TkGetSaveEventAddress();
    EvGameState *old = AtelChangeCurrentCtrl(0);

    if (D_0058E3D8->flags.w & 1) {
        int i = 0;
        ScrBlobQ *p = D_0058E3D8->script;
        int n = Atel_BinTableCount(p);

        for (; i < n; i++) {
            int id = Atel_BinTableEntryA(p, i);
            int flags = Atel_BinTableEntryB(p, i);

            if ((flags & 0x30) == 0) {
                int mask = flags & 2;

                if (c != 0) {
                    mask = flags & 0xA;
                }
                if (mask != 0) {
                    int vol;

                    if (flags & 0x80) {
                        if (r->effectMode != 0) {
                            vol = (flags & 0x40) ? b : func_00139B30(b);
                        } else {
                            vol = 0;
                        }
                    } else {
                        vol = func_00139B30(b);
                    }
                    SndSepVolumeTranslate(id, a, vol);
                }
            }
        }
    }
    AtelSetCurrentCtrl(old);
}

void func_00139E98(int a, int b) {
    Atel_TranslateBGSeps(a, b, 0);
}

void func_00139EA0(int id) {
    EvGameState *v = AtelChangeCurrentCtrl(id);

    D_0058E3D8->sepHeader = 0;
    AtelSetCurrentCtrl(v);
}

int AtelGetMapIndex(ScrBlobQ *p, int i) {
    int v = p->cameraOffset;
    AtelExpansionExtra *s;

    if (v == 0) {
        func_002EF240(D_0056A6A8);
        return -1;
    }
    v = ((CamInfo *)((char *)p + v))[i].mapIndex;
    s = func_00138D78(p);
    if (s != 0) {
        if (s->localizedMapsOffset != 0) {
            int lang = FFXGetLang();

            if (func_00138240() != 0) {
                lang = 1;
            }
            if (lang >= 16) {
                lang = 0;
            }
            if (lang < 0) {
                lang = 0;
            }
            v = ((int *)((char *)p + s->localizedMapsOffset))[lang];
            func_002EF240(D_0056A6C0, v, lang);
        } else {
            func_002EF240(D_0056A6E0, v);
        }
    } else {
        func_002EF240(D_0056A6E0, v);
    }
    return v;
}

int func_00139FC8(int n) {
    return (n << 1) | 1;
}

int func_00139FD8(int n) {
    return n << 1;
}

void AtelSetMapFadeFrames(int v) {
    TkGetSaveEventAddress()->control10.bytes[2] = v;
}

void AtelSetMapFadeType(int v) {
    TkGetSaveEventAddress()->control10.bytes[1] = v;
}

int func_0013A030(void) {
    return TkGetSaveEventAddress()->control10.bytes[2];
}

int func_0013A050(void) {
    return TkGetSaveEventAddress()->control10.bytes[1];
}

void AtelSetEventJump2(int a, int b, int c) {
    int s;

    if (D_0058E3D8->flags.w & 0x80) {
        AtelUcOff();
        TkSetEventJump(a, b);
        func_00138B58();
        MsBattleExeClear();
        D_0058E3D8->flags.w &= ~0x80;
        D_0058E3D8->f210.w |= 2;
        AtelSetSnd3dVolumeDiffRatio(-0.06666667f);
        if (c != 0) {
            s = func_0013A030();
            func_00124848(s);
            switch (func_0013A050()) {
            case 0:
                Sg_FadeOut(s);
                break;
            case 1:
                Sg_FadeOutW(s);
                break;
            }
        } else {
            func_00124848(0);
        }
    }
}

void func_0013A1B0(int a, int b) {
    AtelSetEventJump2(a, b, 0);
}

int func_0013A1B8(void) {
    return TkGetLastEventJumpId();
}

int func_0013A1D8(void) {
    return TkGetLastEventJumpMapNo();
}

int func_0013A1F8(void) {
    return TkGetLastEventJumpMapIdNo();
}

int func_0013A218(void) {
    return TkGetLastEventJumpIndex();
}

int func_0013A238(void) {
    return TkGetNowEventJumpId();
}

int func_0013A258(void) {
    return TkGetNowEventJumpIndex();
}

int func_0013A278(void) {
    return TkGetNowEventJumpMapNo();
}

int func_0013A298(void) {
    return func_00124C88();
}

void func_0013A2B8(int a) {
    TkSetEventJumpMapNo(a, func_00124C88());
}

CamInfo *func_0013A2E8(ScrBlobQ *p, int k) {
    int base = p->cameraOffset;
    int end = p->cameraEnd;
    CamInfo *r;

    if (k < 0) {
        k = func_0013A258();
    }
    k = k * (int)sizeof(CamInfo);
    if (base != 0) {
        k += base;
        if (!(k < end)) {
            k = base;
        }
        r = (CamInfo *)((char *)p + k);
    } else {
        r = (CamInfo *)D_0030B908;
    }
    return r;
}

CamInfo *func_0013A358(Actor *a) {
    return func_0013A2E8(a->blob, -1);
}

CamInfo *func_0013A378(Actor *a, int id) {
    return func_0013A2E8(a->blob, id);
}

int func_0013A398(void) {
    return MsGetSaveConfigHiragana();
}

void func_0013A3B8(Actor *a, int operand, int event, int entry) {
    AtelSystemEntries *entries = AtelGetRealVarAdrs(a, operand);

    if (a->systemEntries == 0) {
        AtelSystemEntries *defaults = func_0014B4F8(a->hdr->type);
        int j;

        for (j = 0; j < ATEL_SYSTEM_EVENT_COUNT; j++) {
            entries->entry[j] = defaults->entry[j];
        }
    }
    a->systemEntries = entries;
    if (event >= ATEL_SYSTEM_EVENT_COUNT) {
        event = ATEL_SYSTEM_EVENT_COUNT - 1;
    }
    {
        u16 *table = entries->entry;
        table[event] = entry;
    }
}

int *AtelGetCameraWorkAdrs(Actor *a) {
    return &a->cameraHandle;
}

int *AtelGetCameraWorkAdrsFromID(int id) {
    return &AtelGetBasicWork(id)->cameraHandle;
}

int Atel_GetWorkerBits10_12(int id) {
    Actor *a = AtelGetBasicWork(id);
    int v = (a->flags34.u >> 10) & 7;
    int n;

    if (v >= 0) {
        if (v > 5) {
            n = 5;
        } else {
            n = v;
        }
    } else {
        n = 0;
    }
    return n;
}

int AtelStrLen(const u8 *s) {
    int n = 0;

    while (*s++ != 0) {
        n++;
    }
    return n;
}

void AtelStrCat(u8 *d, const u8 *s) {
    u8 c = *s++;

    while (*d++ != 0) {
    }
    d--;
    for (;;) {
        *d++ = c;
        if (c == 0) {
            break;
        }
        c = *s++;
    }
}

void AtelStrCpy(u8 *d, const u8 *s) {
    d[0] = 0;
    AtelStrCat(d, s);
}

EvGameState *AtelGetCurCtrlWork(void) {
    return D_0058E3D8;
}

EvGameState *AtelGetCtrlWork(int i) {
    return &D_0058D450[i];
}

EvGameState *AtelSetCurrentCtrl(EvGameState *ctrl) {
    EvGameState *old = D_0058E3D8;

    D_0058E3D8 = ctrl;
    return old;
}

EvGameState *AtelChangeCurrentCtrl(int a) {
    return AtelSetCurrentCtrl(AtelGetCtrlWork(a));
}
