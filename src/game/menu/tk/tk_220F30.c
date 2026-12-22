/* tu_248 0x220f30-0x224430: medium; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/tk_sprite.h"
#include "ffx/menu_tk_ui_ext.h"

int TkBtlEndCheckLegendWeapon(void)
{
    s32 buf;
    int i;
    u8 *text;
    int n = 0;
    SaveEquipment *e;

    for (i = 0; i < 8; i++) {
        e = MsGetSaveWeapon(btlgetdata.equipmentIds[i], &buf);
        if (e->occupied != 0 && ((e->flags >> 2) & 1 || e->flags & 1 || (e->flags >> 3) & 1)) {
            n++;
            text = MsGetSaveWeaponName(btlgetdata.equipmentIds[i]);
        }
    }
    if (n == 1) {
        TOSetMacroCommandBaseType(7, 0, 0);
        TOSetMacroCommandNumber(7, 0, text);
        func_002040F8(7);
        D_003257A8 = TkBtlEndGetText(0x401B);
    } else {
        D_003257A8 = TkBtlEndGetText(0x401C);
    }
    return n;
}

void TOSetPair(u8 *a, u8 *b)
{
    if (a == 0) {
        D_003257B0 = D_003257AC;
    } else {
        D_003257B0 = a;
    }
    D_003257AC = b;
    if (D_003257B0 == b) {
        D_00693310 = 0x1000;
    } else {
        D_00693310 = 0;
    }
}

void *TkBtlEndGetText(int a)
{
    return MsMenuGetBtlEndText(a, MsGetSaveConfigHiragana());
}

void BtlEnd_SetFlag(void)
{
    D_006932F8 = 1;
}

void TOBtlEndSetFlagMark(int a0, int a1)
{
    Rec0E *r;

    BtlEnd_SetFlag();
    r = D_006930B8 + a1;
    r->b0A = 0xF;
}

int BtlEnd_GetSP(int id)
{
    return func_001BE7B8(id);
}

s32 BtlEnd_GetResult(s32 i)
{
    return btlgetdata.nextAP[i];
}

void BtlEnd_SetResult(s32 i, s32 v)
{
    btlgetdata.nextAP[i] = v;
}

int BtlEnd_AddSaveAP(int id, int ap)
{
    return MsSaveAddAP(id, ap);
}

int BtlEnd_GetNextAP(int a)
{
    return MsGetNextAP(a);
}

s32 BtlEnd_GetSaveNextAP(int id)
{
    return func_001BE5C0(id);
}

s32 BtlEnd_GetGil(void)
{
    return MsGetGIL();
}

void BtlEnd_AddGil(s32 cost)
{
    MsPayGIL(-cost);
}

u32 BtlEnd_ApStep(int a)
{
    u32 r = (u32)BtlEnd_GetNextAP(a) / 0xBD | 1;

    if (r % 5 == 0) {
        r += 2;
    }
    return r;
}

s32 func_00221228(void)
{
    return D_0031FCBC;
}

void BtlEnd_AddAP(s32 id, s32 pos, s32 c)
{
    register s32 sum1 __asm__("$3");
    register s32 cmp __asm__("$2");
    s32 cur = BtlEnd_GetSaveNextAP(id);
    s32 next = BtlEnd_GetNextAP(id);

    sum1 = cur + pos;
    cmp = sum1 < next;
    if (!cmp) {
        s32 r = BtlEnd_GetSP(id);
        s32 diff = next - cur;
        __asm__("");
        if (r == 0x62) {
            pos = diff;
        }
        sum1 = cur + pos;
        cmp = sum1 < next;
        if (!cmp) {
            TOBtlEndSetFlagMark(id, c);
        }
    }
    BtlEnd_AddSaveAP(id, pos);
}

int BtlEnd_CountApStep(int id, int c)
{
    int r = 1;
    int n = BtlEnd_ApStep(id);
    int left = BtlEnd_GetResult(id);

    if (BtlEnd_GetSP(id) >= 0x63) {
        BtlEnd_SetResult(id, 0);
        return 0;
    }
    if (n >= left) {
        n = left;
        r = 0;
    }
    left -= n;
    BtlEnd_AddAP(id, n, c);
    BtlEnd_SetResult(id, left);
    return r;
}

int BtlEnd_CountApSteps(void)
{
    int r = 0;
    int i;

    for (i = 0; i < D_006930B0; i++) {
        r |= BtlEnd_CountApStep(D_006930B8[i].h6, i);
    }
    return r;
}

int BtlEnd_StepGil(void)
{
    u32 a = D_006930A8;
    u32 b = D_006930AC;
    int r = 1;

    if (a >= b) {
        a = b;
        r = 0;
    }
    D_006930AC = b - a;
    BtlEnd_AddGil(a);
    return r;
}

void BtlEnd_SetListState(int v)
{
    int i;
    Rec0E *e;

    for (i = 0; i < D_006930B0; i++) {
        e = &D_006930B8[i];
        e->h4 = v;
        if (v == 3) {
            e->h2 = (D_006930B0 - i - 1) * 2;
        }
    }
}

int BtlEnd_StepEntry(int idx)
{
    Rec0E *r = &D_006930B8[idx];
    int ret = 0;

    switch (r->h4) {
    case 0:
        r->h2 -= 1;
        if ((s16)r->h2 < 0) {
            r->h2 = 0;
            r->h4 = 1;
        }
        return 0;
    case 1:
        r->h2 += 0xE3;
        if ((s16)r->h2 >= 0x1000) {
            r->h2 = 0x1000;
            r->h4 = 2;
        }
        break;
    case 2:
        r->h2 = 0x1000;
        r->h4 = 2;
        ret = 1;
        break;
    case 3:
        r->h2 -= 1;
        if ((s16)r->h2 < 0) {
            r->h2 = 0;
            r->h4 = 4;
        }
        break;
    case 4:
        r->h2 += 0xE3;
        if ((s16)r->h2 >= 0x1000) {
            r->h2 = 0x1000;
            r->h4 = 5;
        }
        break;
    case 5:
        ret = 1;
        break;
    }
    if (BtlEnd_GetSP(r->h6) >= 0x63) {
        BtlEnd_SetResult(r->h6, 0);
    }
    return ret;
}

void MsExchangeSaveWeapon(void)
{
    SwapSaveGear(D_003257B4[D_00693328 + D_00693338[0]], btlgetdata.equipmentIds[D_00693338[1]]);
}

void BtlEnd_SelectedWeapon(void)
{
    s32 pos;
    int id = D_00693334;

    if (D_00693340 != 0) {
        id = !id;
    }
    if (id == 0) {
        id = D_003257B4[D_00693328 + D_00693338[0]];
    } else {
        id = btlgetdata.equipmentIds[D_0069333C];
    }
    MsGetSaveWeapon(id, &pos);
}

void TOMenuFieldMusic(void)
{
    int cur;

    if (func_00147DD0() == 0) {
        if (func_00147E00() != 0) {
            if (AtelGetMusicNumber() >= 0) {
                cur = AtelGetMusicNumber();
                if (cur != SndGetNowPlayMusic()) {
                    SndMusicCrossStart(AtelGetMusicNumber(), 0x78);
                }
            } else {
                SndMusicVolumeFadeOut(SndGetNowPlayMusic(), 0x78);
            }
        } else {
            AtelRegistMusicNumber(-1);
            SndMusicVolumeFadeOut(SndGetNowPlayMusic(), 0x78);
        }
    }
}

typedef struct {
    s32 w0;
    s32 w4;
    int (*fn8)(int);
} CdObj;

extern s16 D_00693300;
extern s16 D_00693302;
extern s16 D_00693304;
extern s16 D_00693306;
extern s16 D_00693308;
extern s16 D_0069330A;
extern s16 D_0069330C;
extern s16 D_0069330E;
extern s32 D_00693314;
extern s32 D_00693318;
extern s32 D_0069331C;
extern s32 D_00693320;
extern s32 D_00693324;
extern s32 D_0069332C;
extern s32 D_00693330;
extern u8 D_006930B1;
extern u32 D_0031FCC0;
extern char D_005711B8[];
extern char D_005711C0[];
extern char D_005711C8[];
void func_0020D530(void);
int AtelGetKeepPlayStatusFanfare(void);
int TkSndReportStatus(void);
int SndSyncMusicStandby(int a);
s8 AtelCheckMenuOtakaraFlag(void);
int func_00147E38(void);
void Sg_FadeIn(int a);

void TkBtlEndCtrl(void)
{
    s32 buf;
    int pad_type;
    int rep;
    int trg;
    s32 *state;
    int st;
    int i;
    int ok;

    pad_type = TOMenuGetControlPad();
    rep = TOMenuGetControlPadRep();
    trg = TOMenuGetControlPadTrg();

    D_00693300 += D_00693302;
    if (D_00693300 > 0x1000) {
        D_00693300 = 0x1000;
    }
    if (D_00693300 < 0) {
        D_00693300 = 0;
    }

    D_00693304 += D_00693306;
    if (D_00693304 > 0x1000) {
        D_00693304 = 0x1000;
    }
    if (D_00693304 < 0) {
        D_00693304 = 0;
    }

    D_00693308 += D_0069330A;
    if (D_00693308 > 0x1000) {
        D_00693308 = 0x1000;
    }
    if (D_00693308 < 0) {
        D_00693308 = 0;
    }

    D_00693310 += 0x100;
    if (D_00693310 > 0x1000) {
        D_00693310 = 0x1000;
    }

    D_0069330C += D_0069330E;
    if (D_0069330C > 0x1000) {
        D_0069330C = 0x1000;
    }
    if (D_0069330C < 0) {
        D_0069330C = 0;
    }

    if (trg == 0x100) {
        func_0020D530();
    }

    st = D_006930A0;
    state = &D_006930A0;
again:
    switch (st) {
    case 0:
        *state = 9;
        st = 9;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 1:
        if (AtelGetKeepPlayStatusFanfare() != 0) {
            *state = 2;
        } else {
            *state = 0;
        }
        break;
    case 2:
        *state = 3;
        break;
    case 3: {
        CdObj *cd = (CdObj *)GetCD();
        if (TkSndReportStatus() == 0 && cd->fn8(1) == 0) {
            *state = 4;
        }
        break;
    }
    case 4:
        if (SndGetNowPlayMusic() != 0x8A) {
            SndMusicRead(0x8A);
            *state = 5;
        } else {
            *state = 0;
        }
        break;
    case 5:
        if (SndSyncMusicStandby(0) == 0) {
            SndMusicStart(0x8A);
            *state = 0;
        }
        break;
    case 9:
        TOSeqStartScene(1, D_005711B8);
        if (D_006930B1 == 0) {
            st = 0x10;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        *state = 0xA;
    case 10:
        ok = 1;
        for (i = 0; i < D_006930B0; i++) {
            ok &= BtlEnd_StepEntry(i);
        }
        if (ok != 0) {
            *state = 0xB;
        }
        break;
    case 11:
        *state = 0xC;
        for (i = 0; i < D_006930B0; i++) {
            if (BtlEnd_GetSP(D_006930B8[i].h6) < 0x63) {
                SndSepPlaySimple(0x80000018);
                break;
            }
        }
    case 12:
        if (BtlEnd_CountApSteps() == 0) {
            *state = 0xD;
        }
        if (rep & 0x20) {
            SndSepPlaySimple(0x80000001);
            while (BtlEnd_CountApSteps() != 0) {
            }
            *state = 0xD;
        }
        break;
    case 13:
        SndSepStop(0x80000018);
        *state = 0xE;
        break;
    case 14:
        if (rep & 0x20) {
            SndSepPlaySimple(0x80000001);
            BtlEnd_SetListState(3);
            *state = 0xF;
        }
        break;
    case 15:
        ok = 1;
        for (i = 0; i < D_006930B0; i++) {
            int r = BtlEnd_StepEntry(i);
            if (i == D_006930B0 - 1) {
                if (r != 0) {
                    D_00693306 = 0x80;
                }
            }
            ok &= r;
        }
        if (ok != 0) {
            *state = 0x14;
        }
        break;
    case 16:
        *state = 0x11;
        break;
    case 17:
        if (D_00693300 == 0x1000) {
            D_0069330E = 0x200;
            *state = 0x12;
        }
        break;
    case 18:
        if (D_0069330C == 0x1000) {
            *state = 0x13;
        }
        break;
    case 19:
        if (rep & 0x20) {
            SndSepPlaySimple(0x80000001);
            D_0069330E = -0x200;
            D_00693306 = 0x80;
            *state = 0x14;
        }
        break;
    case 20:
        *state = 0x15;
        D_00693314 = 0;
        TOSetPair(0, TkBtlEndGetText(0x4006));
        break;
    case 21:
        TOSeqStartScene(1, D_005711C0);
        if (D_0069330C == 0) {
            D_00693314++;
            D_003257A8 = TkBtlEndGetText(0x4014);
            D_00693318 = 0x105;
            if (D_00693314 >= 7) {
                if ((D_0031FCC0 & 0xFF00FF) == 0) {
                    D_0069330E = 0x200;
                }
                *state = 0x16;
            }
        }
        break;
    case 22:
        if (D_00693304 == 0x1000) {
            *state = 0x17;
        }
        break;
    case 23:
        if (D_006930AC != 0) {
            SndSepPlaySimple(0x80000018);
        }
        *state = 0x18;
    case 24:
        if (BtlEnd_StepGil() == 0) {
            *state = 0x19;
            st = 0x19;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (rep & 0x20) {
            SndSepPlaySimple(0x80000001);
            while (BtlEnd_StepGil() != 0) {
            }
            *state = 0x19;
        }
        break;
    case 25:
        SndSepStop(0x80000018);
        if (D_0069331C == 0) {
            D_003257A4 = TkBtlEndGetText(0x4005);
        }
        *state = 0x1A;
        break;
    case 26:
        if (rep & 0x20) {
            SndSepPlaySimple(0x80000001);
            D_0069330E = -0x200;
            D_00693306 = -0x80;
            if (D_0069331C == 0) {
                *state = 0x1B;
                D_00693302 = -0x80;
            } else {
                *state = 0x1C;
            }
        }
        break;
    case 27:
        if (D_00693304 == 0) {
            *state = 6;
        }
        break;
    case 28:
        TOSeqStartScene(1, D_005711C8);
        D_0069330A = 0x80;
        TOSetPair(0, TkBtlEndGetText(0x4009));
        *state = 0x1E;
        break;
    case 29: {
        u8 *t0, *t1;
        TOSeqStartScene(1, D_005711C0);
        TOSeqStartScene(1, D_005711C8);
        D_0069330A = 0x80;
        t0 = TkBtlEndGetText(0x4009);
        t1 = TkBtlEndGetText(0x4009);
        TOSetPair(t0, t1);
        *state = 0x1E;
        break;
    }
    case 30:
        if (D_00693308 == 0x1000) {
            *state = 0x1F;
        }
        break;
    case 31:
        D_003257A4 = TkBtlEndGetText(0x400A);
        *state = 0x20;
        break;
    case 32:
        if (trg & 0x100) {
            if (TkBtlEndCheckLegendWeapon() == 0) {
                SndSepPlaySimple(0x80000001);
                *state = 0x2A;
                st = 0x2A;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            SndSepPlaySimple(0x80000003);
            *state = 0x22;
            st = 0x22;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (trg & 0x20) {
            if (((u8 *(*)(void))BtlEnd_SelectedWeapon)()[6] != 0xFF) {
                SndSepPlaySimple(0x80000003);
            } else {
                SndSepPlaySimple(0x80000001);
                *state = 0x24;
            }
        } else if (trg & 0x40) {
            SndSepPlaySimple(0x80000003);
        } else if (rep & 0x1000) {
            if (D_00693334 == 0) {
                D_00693338[0]--;
                if (D_00693338[0] >= 0) {
                    SndSepPlaySimple(0x80000001);
                } else {
                    D_00693338[0] = 0;
                    if (D_00693328 > 0) {
                        D_00693328--;
                        D_00693324 = -0x1000;
                        D_0069332C = D_00693328;
                        D_00693330 = 0x333;
                        SndSepPlaySimple(0x80000001);
                        *state = 0x21;
                        st = 0x21;
                        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                }
            } else {
                D_00693338[D_00693334]--;
                if (D_00693338[D_00693334] >= 0) {
                    SndSepPlaySimple(0x80000001);
                } else {
                    D_00693338[D_00693334] = 0;
                }
            }
        } else if (rep & 0x4000) {
            if (D_00693334 == 0) {
                D_00693338[0]++;
                if (D_00693338[0] < 6) {
                    SndSepPlaySimple(0x80000001);
                } else {
                    D_00693338[0] = 5;
                    if (D_00693328 <= D_00693320 - 7) {
                        D_00693328++;
                        D_00693324 = 0x1000;
                        D_0069332C = D_00693328;
                        D_00693330 = 0x333;
                        SndSepPlaySimple(0x80000001);
                        *state = 0x21;
                        st = 0x21;
                        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                }
            } else {
                D_00693338[D_00693334]++;
                if (D_00693338[D_00693334] < 8) {
                    SndSepPlaySimple(0x80000001);
                } else {
                    D_00693338[D_00693334] = 7;
                }
            }
        } else if (trg & 0x8000) {
            if (D_00693334 == 1) {
                D_00693334 = 0;
                SndSepPlaySimple(0x80000001);
            }
        } else if (trg & 0x2000) {
            if (D_00693334 == 0) {
                D_00693334 = 1;
                SndSepPlaySimple(0x80000001);
            }
        } else {
            if ((rep & 1) && pad_type == 1 && D_00693334 == 0) {
                D_0069332C = D_00693328 - 6;
                if (D_0069332C < 0) {
                    D_0069332C = 0;
                }
                if (D_0069332C != D_00693328) {
                    SndSepPlaySimple(0x80000001);
                    D_00693324 = -0x1000;
                    D_00693330 = 0x111;
                    *state = 0x21;
                    st = 0x21;
                    goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
            if (rep & 2) {
                if (pad_type != 2) {
                    break;
                }
                if (D_00693334 != 0) {
                    break;
                }
                D_0069332C = D_00693328 + 6;
                if (D_0069332C >= D_00693320 - 6) {
                    D_0069332C = D_00693320 - 6;
                    if (D_0069332C < 0) {
                        D_0069332C = 0;
                    }
                }
                if (D_0069332C != D_00693328) {
                    SndSepPlaySimple(0x80000001);
                    D_00693330 = 0x111;
                    D_00693324 = 0x1000;
                    *state = 0x21;
                    st = 0x21;
                    goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
        }
        break;
    case 33:
        if (D_00693324 > 0) {
            D_00693324 -= D_00693330;
            if (D_00693324 <= 0) {
                D_00693324 = 0;
                D_00693328 = D_0069332C;
                *state = 0x20;
                st = 0x20;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        } else {
            D_00693324 += D_00693330;
            if (D_00693324 >= 0) {
                D_00693324 = 0;
                D_00693328 = D_0069332C;
                *state = 0x20;
                st = 0x20;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        break;
    case 34:
        D_0069330E = 0x200;
        *state = 0x23;
        break;
    case 35:
        if (trg != 0 && D_0069330C == 0x1000) {
            D_0069330E = -0x200;
            D_00693328 = D_0069332C;
            *state = 0x20;
        }
        break;
    case 36:
        D_00693340 = 1;
        *state = 0x25;
    case 37:
        if (trg & 0x100) {
            if (TkBtlEndCheckLegendWeapon() == 0) {
                SndSepPlaySimple(0x80000001);
                *state = 0x2A;
                st = 0x2A;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            SndSepPlaySimple(0x80000003);
            *state = 0x28;
            st = 0x28;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (trg & 0x40) {
            SndSepPlaySimple(0x80000004);
            st = 0x27;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (trg & 0x20) {
            SaveEquipment *w = MsGetSaveWeapon(D_003257B4[D_00693328 + D_00693338[0]], &buf);
            if (w->equippedBy == 0xFF || !w->occupied) {
                SndSepPlaySimple(0x80000001);
                MsExchangeSaveWeapon();
                st = 0x27;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            SndSepPlaySimple(0x80000003);
        } else if (rep & 0x1000) {
            if (D_00693334 != 0) {
                D_00693338[0]--;
                if (D_00693338[0] >= 0) {
                    SndSepPlaySimple(0x80000001);
                } else {
                    D_00693338[0] = 0;
                    if (D_00693328 > 0) {
                        SndSepPlaySimple(0x80000001);
                        D_00693328--;
                        D_00693324 = -0x1000;
                        D_0069332C = D_00693328;
                        D_00693330 = 0x333;
                        *state = 0x26;
                        st = 0x26;
                        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                }
            } else {
                D_00693338[1]--;
                if (D_00693338[1] >= 0) {
                    SndSepPlaySimple(0x80000001);
                } else {
                    D_00693338[1] = 0;
                }
            }
        } else if (rep & 0x4000) {
            if (D_00693334 != 0) {
                D_00693338[0]++;
                if (D_00693338[0] < 6) {
                    SndSepPlaySimple(0x80000001);
                } else {
                    D_00693338[0] = 5;
                    if (D_00693328 <= D_00693320 - 7) {
                        D_00693328++;
                        D_00693324 = 0x1000;
                        D_0069332C = D_00693328;
                        D_00693330 = 0x333;
                        SndSepPlaySimple(0x80000001);
                        *state = 0x26;
                        st = 0x26;
                        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                }
            } else {
                D_00693338[1]++;
                if (D_00693338[1] >= 8) {
                    D_00693338[1] = 7;
                } else {
                    SndSepPlaySimple(0x80000001);
                }
            }
        } else {
            if ((rep & 1) && D_00693334 != 0) {
                D_0069332C = D_00693328 - 6;
                if (D_0069332C < 0) {
                    D_0069332C = 0;
                }
                if (D_0069332C != D_00693328) {
                    SndSepPlaySimple(0x80000001);
                    D_00693324 = -0x1000;
                    D_00693330 = 0x111;
                    *state = 0x26;
                    st = 0x26;
                    goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
            if ((rep & 2) && D_00693334 != 0) {
                D_0069332C = D_00693328 + 6;
                if (D_0069332C >= D_00693320 - 6) {
                    D_0069332C = D_00693320 - 6;
                    if (D_0069332C < 0) {
                        D_0069332C = 0;
                    }
                }
                if (D_0069332C != D_00693328) {
                    SndSepPlaySimple(0x80000001);
                    D_00693330 = 0x111;
                    D_00693324 = 0x1000;
                    *state = 0x26;
                    st = 0x26;
                    goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
        }
        break;
    case 38:
        if (D_00693324 > 0) {
            D_00693324 -= D_00693330;
            if (D_00693324 <= 0) {
                D_00693324 = 0;
                D_00693328 = D_0069332C;
                *state = 0x25;
                st = 0x25;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        } else {
            D_00693324 += D_00693330;
            if (D_00693324 >= 0) {
                D_00693324 = 0;
                D_00693328 = D_0069332C;
                *state = 0x25;
                st = 0x25;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        break;
    case 39:
        *state = 0x20;
        D_00693340 = 0;
        break;
    case 40:
        D_0069330E = 0x200;
        *state = 0x29;
        break;
    case 41:
        if (trg != 0 && D_0069330C == 0x1000) {
            D_0069330E = -0x200;
            *state = 0x25;
        }
        break;
    case 42:
        D_00693302 = -0x80;
        D_0069330A = -0x80;
        *state = 0x2B;
        break;
    case 43:
        if (D_00693308 == 0) {
            *state = 6;
        }
        break;
    case 6:
        *state = 7;
    case 7:
        if (AtelCheckMenuOtakaraFlag() == 0) {
            TOMenuFieldMusic();
            *state = 8;
        }
        break;
    case 8:
        if (D_00693300 == 0) {
            D_006930B2 = 1;
            if (func_00147E38() != 0) {
                Sg_FadeIn(0xF);
            }
        }
        break;
    }
}

void TkBtlEndBGRect(void)
{
    TkMenuDrawRect(0, 0, 0x200, 0x1A0, 0x80BA8C00, 0x80832400);
}

void BtlEnd_TakeSpoils(void)
{
    int i;

    for (i = 0; i < btlgetdata.itemCount; i++) {
        MsSaveItemUse(btlgetdata.itemIds[i], btlgetdata.quantities[i]);
    }
}

int MsAddEquipment(void *a);
void Math_SemicircleTable(void *a, int b, int c);
int MsGetSaveWeaponAmount(s32 *a);
extern s32 D_00693344;
extern s32 D_00693348;
extern s32 D_0069334C;
extern s32 D_00693350;
extern s32 D_00693354;
extern s32 D_00693358;
extern s32 D_0069335C;
extern u8 D_00693128[];
extern u8 D_00693158[];
extern u8 D_00693250[];
extern u8 D_006932B0[];

void TkMenuDrawSp3(int a, int b, int c);
void func_00247300(int a, int b);
void func_00246348(char *s, int x, int y, int a);

void func_00222820(Rec0E *r, int x)
{
    int a;
    int px;
    int y0;
    int py;
    int x2;
    u16 h;

    px = 0xD8;
    x2 = x + px;
    y0 = r->h0;
    h = r->h0;
    if (r->b0A > 0) {
        a = 15 - r->b0A;
        if (a >= 3) {
            a = 2;
        }
        if (a < 0) {
            a = 0;
        }
        TkMenuDrawSp3(x + 0xE0, y0 + 3, 0x10 + a);
        r->b0A--;
        h = r->h0;
    }
    func_00247300(x + 0xB2, (s16)h - 2);
    px = x + 0x26;
    py = r->h0 + 4;
    func_00246348((char *)TOGetSaveChrName(r->h6), px, py, (s8)r->pad8[0]);
    px = x2;
    py = r->h0 + 6;
    func_00246670(func_001BE7B8(r->h6), px, py, 0);
}

void func_00222910(s16 *rec, int y)
{
    int py;
    int px;

    py = y + 0x1C6;
    px = rec[0] + 6;
    func_00246670(BtlEnd_GetResult(rec[3]), py, px, 0);
    py = y + 0x14A;
    px = rec[0] + 6;
    func_00246670(abs(MsGetNextAP(rec[3]) - func_001BE5C0(rec[3])), py, px, 0);
}

void TkBtlEndDrawEntry(int i)
{
    Rec0E *r;
    int s0;
    int s2;
    int s3;
    int n;
    int a;

    r = &D_006930B8[i];
    s3 = 0;
    s2 = 0;
    switch (r->h4) {
    case 0:
    case 5:
        return;
    case 1:
        s0 = -(Math_CosLookup((s16)r->h2) << 9) / 4096;
        s3 = s0 * 2 / 3;
        s2 = s0;
        break;
    case 2:
    case 3:
        s3 = 0;
        s2 = 0;
        break;
    case 4:
        s0 = 0x1000 - Math_SinLookup(0x1000 - (s16)r->h2);
        s0 = -(s0 << 9) / 4096;
        s3 = s0 * 2 / 3;
        s2 = s0;
        break;
    }
    TOMenuOpenPktBuffTmp();
    TODrawMenuPlateXYWC2_Rfix(0xCC, 0xCD, s3, r->h0, D_00324208, D_0032420C, D_00324210);
    TOMkpBaseMesFontPlain(TOGetSaveChrName(r->h6), s3 + D_00324214, r->h0 + D_00324216);
    TOMkpShapeXY(0xEB, s3 + 0x111, r->h0 + 0xB);
    TOMkpValueFont3d80(BtlEnd_GetResult(r->h6), s3 + 0x10C, r->h0 + 0xC, 0x25);
    TOMkpShapeXYWHC2(0xE7, 0, r->h0, 0x200, 0, 0x80808080, 0x80808080);
    TOMkpShapeXY(0x107, s2 + D_00324228 + 0x68, r->h0 + D_0032422A);
    TOMkpValueFontMClutRight(func_00242468(r->h6), s2 + D_00324228 + D_0032422C, r->h0 + D_0032422A + D_0032422E, 0);
    if (BtlEnd_GetSP(r->h6) >= 99) {
        TOMkpFont3d80StringColour(D_00571280, s2 + D_00324228 + 0x59, r->h0 + D_0032422A - 13, 0x25);
    } else {
        s0 = MsGetNextAP(r->h6);
        TOMkpValueFont3d80(s0 - func_001BE5C0(r->h6), s2 + D_00324228 + 0x8B, r->h0 + D_0032422A - 13, 0x25);
    }
    if (r->b0A > 0) {
        a = 15 - r->b0A;
        if (a >= 3) {
            a = 2;
        }
        if (a < 0) {
            a = 0;
        }
        TOMkpShapeXY(0xFA + a, s3 + (D_0032422C + D_00324228) + 3, r->h0 + D_0032422A + D_0032422E - 2);
        r->b0A--;
    }
    TOMenuDrawKickTmp();
}

void func_00222D20(int a)
{
    func_00246CB8(0x10, a, 0x1E0);
}

void BtlEnd_DrawCursor(void)
{
    Rec0E *r;

    r = D_006930B8;
    switch (r->h4) {
    case 0:
    case 5:
        return;
    case 1:
        Math_CosLookup((s16)r->h2);
        break;
    case 2:
    case 3:
        break;
    case 4:
        Math_SinLookup(0x1000 - (s16)r->h2);
        break;
    }
    func_002243C0(10, 0x94, 0x2D);
}

/* DEBT(TYPE): both are void (menu_1F4818 / to_1F5060); this unit was compiled against int-returning declarations */
int TOMkpShapeByKind(int x, int y, int sel);
int TOMkpMenuIconItemName(int a, int x, int y, int d);
void TOMkpMenuIconWeaponName(int id, int x, int y, int d);

void BtlEnd_DrawItemPage(s32 x)
{
    int px = x + 0x1E;
    int py = 0x46;
    int i;

    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMenuDrawKickTmp();
    func_002243C0(0xB, x + 0x1C, 0x2D);
    TOMenuOpenPktBuffTmp();
    for (i = 0; i < btlgetdata.itemCount; i++) {
        TOMkpShapeByKind(px, py, 0xA);
        TOMkpMenuIconItemName(btlgetdata.itemIds[i], px, py, 0);
        TOMkpValueFontMClutRight(btlgetdata.quantities[i], x + 0xF1, py + 6, 0);
        py += 0x20;
    }
    TOMenuDrawKickTmp();
}

void BtlEnd_DrawWeaponPage(int x)
{
    s32 buf[4];
    int i;
    int px = x + 0x118;
    int py = 0x46;
    SaveEquipment *e;

    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMenuDrawKickTmp();
    func_002243C0(6, x + 0x115, 0x2D);
    TOMenuOpenPktBuffTmp();
    for (i = 0; i < 8; i++, py += 0x20) {
        e = MsGetSaveWeapon(btlgetdata.equipmentIds[i], buf);
        if (e->occupied != 0) {
            TOMkpShapeByKind(px, py, 1);
            TOMkpMenuIconWeaponName(btlgetdata.equipmentIds[i], px, py, 0);
        }
    }
    TOMenuDrawKickTmp();
}

void BtlEnd_DrawGilPage(int y)
{
    s32 w[2];

    func_002243C0(12, y + 0x1C, 0x14A);
    TOMenuOpenPktBuffTmp();
    TOSeqGetPoint(1, D_005712C8, (s16 *)&w[0], (s16 *)&w[1]); /* DEBT(CAST): filled as words here */
    TOMkpShapeXY(0xD5, y + 0xB8, 0x163);
    TOMkpShapeXY(0xD6, y + w[0] + 0xB8, 0x163);
    TOMkpValueFont3d80(D_006930AC, y + 0xB8, 0x167, 0x25);
    TOMkpShapeXY(0xD5, y + 0xB8, 0x175);
    TOMkpShapeXY(0xD6, y + w[0] + 0xB8, 0x175);
    TOMkpValueFont3d80(BtlEnd_GetGil(), y + 0xB8, 0x179, 0x25);
    TOMenuDrawKickTmp();
}

void BtlEnd_DrawGilPages(void)
{
    int v;
    int y;

    if (D_00693304 != 0) {
        if (D_00693304 != 0x1000) {
            if (D_00693306 > 0) {
                v = Math_CosLookup(D_00693304);
            } else {
                v = 0x1000 - Math_SinLookup(D_00693304);
                v = (v * 5) / 4;
            }
        } else {
            v = 0;
        }
        y = v / 8;
        BtlEnd_DrawItemPage(-y);
        BtlEnd_DrawWeaponPage(y);
        BtlEnd_DrawGilPage(-y);
    }
}

void BtlEnd_DrawWeaponPlate(s32 idx, s32 x, s32 y, s32 fixed)
{
    s32 buf[4];
    u16 id;
    SaveEquipment *w;

    if (idx < D_00693320 && idx >= 0) {
        id = D_003257B4[idx];
        if (fixed == 0) {
            y += D_00693324 / 128;
        }
        w = MsGetSaveWeapon(id, buf);
        if (w->occupied != 0) {
            TOMkpShapeByKind(x, y, 1);
            if (w->equippedBy != 0xFF) {
                TOMkpMenuIconWeaponName(id, x, y, 1);
                return;
            }
            TOMkpMenuIconWeaponName(id, x, y, 0);
        }
    }
}


void BtlEnd_DrawSpoilListPage(int y)
{
    int x = y + 0x1E;
    int i;
    int py;

    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMenuDrawKickTmp();
    func_002243C0(0xD, x, 0x2D);
    TOMenuOpenPktBuffTmp();
    if (D_00693334 == 0) {
        if (D_00693340 == 0 || ((TkMenuGetFrameCount() / 2) & 1) != 0) {
            func_001FE7F8(0, x, D_00693338[0] * 32 + 0x46);
        }
    } else {
        if (D_00693340 != 0) {
            func_001FE7F8(0, x, D_00693338[0] * 32 + 0x46);
        }
    }
    TODrawScissorXYWH(0x1E, 0x46, 0xDB, 0xC0);
    py = 0x26;
    if (D_00693328 == D_0069332C) {
        for (i = -1; i < 7; i++, py += 0x20) {
            BtlEnd_DrawWeaponPlate(D_00693328 + i, x, py, 0);
        }
    } else {
        py = 0x46;
        for (i = 0; i < 6; i++, py += 0x20) {
            BtlEnd_DrawWeaponPlate(D_00693328 + i, x, py, 2);
        }
        py = (D_00693324 * 0xC0) / 0x1000 + 0x46;
        for (i = 0; i < 6; i++, py += 0x20) {
            BtlEnd_DrawWeaponPlate(D_0069332C + i, x, py, 1);
        }
    }
    if (y == 0) {
        TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
        TODrawScrollBar(0x100, 0x36, 0xA, 0xD0, D_00693328, 6, D_00693320);
    }
    TOMenuDrawKickTmp();
}

void TOMkpMenuIconAbilityName(int, int, int, int);
int TkMenuGetFrameCount(void);
void func_001FE7F8(int, int, int);
void func_002243C0(int, int, int);

void BtlEnd_DrawExchangePage(int x)
{
    register int px __asm__("$18");
    int y;
    int i;
    s32 buf;

    px = x + 0x118;
    y = 0x46;
    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMenuDrawKickTmp();
    {
        int a0 = 0xE;
        __asm__("" : "+r"(a0));
        func_002243C0(a0, x + 0x117, 0x2D);
    }
    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    if (D_00693334 == 1) {
        if (D_00693340 == 0 || ((TkMenuGetFrameCount() / 2) & 1)) {
            func_001FE7F8(0, px, D_0069333C * 32 + 0x46);
        }
    } else if (D_00693340 != 0) {
        func_001FE7F8(0, px, D_0069333C * 32 + 0x46);
    }
    for (i = 0; i < 8; i++, y += 0x20) {
        SaveEquipment *w = MsGetSaveWeapon(btlgetdata.equipmentIds[i], &buf);
        if (w->occupied != 0) {
            int col = 0;
            if (((w->flags >> 2) & 1) || (w->flags & 1) || ((w->flags >> 3) & 1)) {
                col = 1;
            }
            TOMkpShapeByKind(px, y, 1);
            TOMkpMenuIconWeaponName(btlgetdata.equipmentIds[i], px, y, col);
        }
    }
    TOMenuDrawKickTmp();
}

void BtlEnd_DrawWeaponAbilities(int x)
{
    int i;
    int y;
    int px;
    int side;
    int id;
    SaveEquipment *w;
    s32 buf;

    px = x + 0x1E;
    y = 0x123;
    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMenuDrawKickTmp();
    {
        int a0 = 7;
        __asm__("" : "+r"(a0));
        func_002243C0(a0, x + 0x1C, 0x10A);
    }
    TOMenuOpenPktBuffTmp();
    side = D_00693334;
    if (D_00693340 != 0) {
        side = !side;
    }
    if (side == 0) {
        side = D_003257B4[D_00693328 + D_00693338[0]];
    } else {
        side = btlgetdata.equipmentIds[D_0069333C];
    }
    w = MsGetSaveWeapon(side, &buf);
    if (w->occupied != 0) {
        for (i = 0; i < w->slots; i++) {
            u16 ab = w->abilities[i];
            if (ab == 0 || ab == 0xFF) {
                TOMkpShapeByKind(px, y, 0x11);
            } else {
                TOMkpShapeByKind(px, y, 0x11);
                TOMkpMenuIconAbilityName(ab, px, y, 0);
            }
            y += 0x20;
        }
    }
    TOMenuDrawKickTmp();
}

void BtlEnd_DrawSpoilPages(void)
{
    int v;
    int y;

    if (D_00693308 != 0) {
        if (D_00693308 != 0x1000) {
            if (D_0069330A > 0) {
                v = Math_CosLookup(D_00693308);
            } else {
                v = 0x1000 - Math_SinLookup(D_00693308);
                v = (v * 5) / 4;
            }
        } else {
            v = 0;
        }
        y = v / 8;
        BtlEnd_DrawSpoilListPage(-y);
        BtlEnd_DrawExchangePage(y);
        BtlEnd_DrawWeaponAbilities(-y);
    }
}

void func_00223878(void)
{
    TOMenuOpenPktBuffTmp();
    TOMkpWindowPlain(0x10B, 0xC4, 0xE8, 0x16);
    if (D_003257A4 != 0) {
        TOMkpBaseMesFontPlain(D_003257A4, 0x11F, 0xC8);
    }
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    TOMenuDrawKickTmp();
}

void BtlEnd_DrawCaption(void)
{
    s16 w;
    s16 h;
    int y;

    TOMenuOpenPktBuffTmp();
    _TOGetMessageWH(7, D_003257A4, &w, &h, 0, 0);
    w = 0xE8;
    h += 0x10;
    y = 0x198 - h;
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    TOMkpWindowPlain(0x118, y, w, h);
    if (D_003257A4 != 0) {
        TOMkpBaseMesFontPlain(D_003257A4, 0x128, y + 8);
    }
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    TOMenuDrawKickTmp();
}

void TOMkpBaseMesFontL(int font, u8 *text, int x, int y);

void TkBtlEndDrawLegendNotice(void)
{
    s16 size[2];
    int textx, y, x;
    if(D_0069330C && D_003257A8) {
        TOMenuOpenPktBuffTmp();
        size[0]=0;
        size[1]=0;
        _TOGetMessageWH(7,D_003257A8,&size[0],&size[1],0,0);
        size[0]+=36;
        size[1]+=10;
        textx=(512-size[0])/2;
        y=(416-size[1])/2;
        size[0]=size[0]*D_0069330C/4096;
        x=(512-size[0])/2;
        TOMkpWindowPlain(x,y,size[0],size[1]);
        TODrawScissorXYWH(x,y,size[0],size[1]);
        TOMkpBaseMesFontL(7,D_003257A8,textx+18,y+5);
        TODrawScissorXYWH(0,0,511,415);
        TOMenuDrawKickTmp();
    }
}

void BtlEnd_DrawFrame(void)
{
    TOMenuOpenPktBuffTmp();
    ((int (*)())TODrawMenuPlateXYWC2_Rfix)(0x45, 0x46, D_00324248, D_0032424A, D_0032424C, D_00324250, D_00324254); /* DEBT(TYPE): called as returning int */
    TODrawMenuPlateXYWC2_Rfix(6, 7, D_0032425C, D_0032425E, D_00324260, D_00324264, D_00324268);
    TOMkpShapeXY(0x3E, D_00324248 + 0x50, D_0032424A);
    if (D_003257AC != 0) {
        TOMkpBaseMesFontPlain(D_003257AC, D_0032425C + D_0032426C, D_0032425E + D_0032426E);
    }
    TOMenuDrawKickTmp();
}


void TkBtlEndDraw(void)
{
    TkVU1SyncPath();
    TkMenuDrawScissorClear();
    switch (D_006930A4) {
    case 0:
        D_006930A4 = 1;
    case 1: {
        int i;
        for (i = 0; i < D_006930B0; i++) {
            TkBtlEndDrawEntry(i);
        }
        if (D_006930B0 != 0) {
            BtlEnd_DrawCursor();
        }
        BtlEnd_DrawGilPages();
        BtlEnd_DrawSpoilPages();
        break;
    }
    }
    if (D_006932F8 != 0) {
        SndSepStop(0x80000017);
        SndSepPlaySimple(0x80000017);
    }
    D_006932F8 = 0;
    BtlEnd_DrawCaption();
    TkBtlEndDrawLegendNotice();
    BtlEnd_DrawFrame();
    if (D_00693300 != 0x1000) {
        u32 col = (0x1000 - D_00693300) / 32;
        col <<= 24;
        if (func_00147E50() != 0) {
            col |= 0xFFFFFF;
        }
        TkMenuDrawRect(0, 0, 0x200, 0x1A0, col, col);
    }
    TkMenuDrawScissorClear();
    TkMenuDrawKick();
    TkMenuDrawKick();
    if (D_006930B2 != 0) {
        func_00220728(0x10000);
        BtlEnd_TakeSpoils();
        MsBtlGetInit();
        TkMenuMainRemoveMenu(0x11);
    }
}

int BtlEnd_InParty(int v) {
    int a[3];
    int i;

    MsGetSavePartyMember(&a[0], &a[1], &a[2]);
    for (i = 0; i < 3; i++) {
        if (v == a[i] && v != 0xFF) {
            return 1;
        }
    }
    return 0;
}

int TkMenuGetPlayerDamegedColor(int id) { return MenuPlayer_DamageClass(id); }

int func_00223E48(int a0, int a1) {
    return ((140 - a1 * 20) >> 1) + (a0 * 20 + 46);
}

int BtlEnd_RowX(int a0, int a1) {
    return ((308 - a1 * 44) >> 1) + (a0 * 44 + 76);
}

void BtlEnd_BuildList(void)
{
    int total = 0;
    int i;
    int row;
    Rec0E *entry;
    D_006930B1 = 0;
    for (i = 0; i < 8; i++) {
        if (btlgetdata.present[i] != 0) {
            if (btlgetdata.nextAP[i] != 0) {
                D_006930B1 = 1;
            }
            total++;
        }
    }
    row = 0;
    for (i = 0; i < 8; i++) {
        if (btlgetdata.present[i] != 0) {
            entry = &D_006930B8[row];
            entry->h2 = row * 6;
            entry->h4 = 0;
            entry->h6 = i;
            entry->pad8[0] = TkMenuGetPlayerDamegedColor(i);
            entry->pad8[1] = BtlEnd_InParty(i);
            entry->h0 = BtlEnd_RowX(row, total);
            entry->b0A = 0;
            row++;
        }
    }
    D_006930B0 = total;
}

void BtlEnd_InitState(int a)
{
    switch ((u8)a) {
    default:
        AtelSetBattleEndKeepRecoverType(a);
        D_006930A0 = 1;
        break;
    case 1:
        D_006930A0 = 0x1D;
        break;
    case 2:
        D_006930A0 = 0;
        break;
    }
    D_006930A4 = 0;
    D_006932F8 = 0;
    D_006930B2 = 0;
    BtlEnd_BuildList();
}

void BtlEnd_InitGilStep(void)
{
    D_006930AC = func_00221228();
    D_006930A8 = (D_006930AC / 189) | 1;
    if (D_006930A8 % 5 == 0) {
        D_006930A8 += 2;
    }
}

void TkBtlEndInit(int a0, int a1)
{
    s32 buf0;
    s32 amount;
    s32 buf1;
    s32 buf2;
    int i;
    int found = 0;
    int top;
    u8 *t0;
    u8 *t1;

    D_003257A4 = TkBtlEndGetText(0x4004);
    D_003257A8 = TkBtlEndGetText(0x4013);
    D_00693318 = 0xD0;
    D_00693334 = 0;
    D_00693338[1] = 0;
    D_00693338[0] = 0;
    D_00693344 = 0;
    D_00693348 = 0;
    D_0069334C = 0;
    D_00693350 = 0;
    D_00693354 = 0;
    D_00693358 = 0;
    D_0069335C = 0;
    BtlEnd_InitState(a1);
    BtlEnd_InitGilStep();
    D_00693300 = 0;
    D_00693302 = 0x80;
    D_00693304 = 0;
    D_00693306 = 0;
    D_00693308 = 0;
    D_0069330A = 0;
    D_0069330C = 0;
    D_0069330E = 0;
    D_00693324 = 0;
    D_00693340 = 0;
    D_003257B4 = MsGetSaveWeaponList(-1, -1, 0, &D_00693320);
    top = 0;
    for (i = 0; i < D_00693320; i++) {
        if (MsGetSaveWeapon(D_003257B4[i], &buf0)->occupied == 0) {
            found = i;
            top = found - 3;
            break;
        }
    }
    if (top + 6 >= D_00693320) {
        top = D_00693320 - 7;
    }
    if (top < 0) {
        top = 0;
    }
    D_00693328 = top;
    D_0069332C = top;
    D_00693338[0] = found - top;
    if (D_00693338[0] < 0) {
        D_00693338[0] = 0;
    }
    if (D_00693338[0] >= 6) {
        D_00693338[0] = 5;
    }
    MsGetSaveWeaponAmount(&amount);
    for (i = btlgetdata.equipmentCount; i < 8; i++) {
        MsGetSaveWeapon(btlgetdata.equipmentIds[i], &buf1)->occupied = 0;
    }
    if (amount < btlgetdata.equipmentCount) {
        D_0069331C = 1;
    } else {
        D_0069331C = 0;
        for (i = 0; i < btlgetdata.equipmentCount; i++) {
            MsAddEquipment(MsGetSaveWeapon(btlgetdata.equipmentIds[i], &buf2));
        }
    }
    t0 = TkBtlEndGetText(0x4000);
    t1 = TkBtlEndGetText(0x4000);
    TOSetPair(t0, t1);
    Math_SemicircleTable(D_00693128, 0x15, 0xC);
    Math_SemicircleTable(D_00693158, 0x79, 0xC);
    Math_SemicircleTable(D_00693250, 0x2C, 0xC);
    Math_SemicircleTable(D_006932B0, 0x22, 0xC);
}

void func_002243C0(int a0, int a1, int a2) {
    TOMenuOpenPktBuffTmp();
    TOMkpShapePair(0xDA, 0xDB, a1, a2, 0xD5, 0x80000000, 0x80000000);
    TOMkpMenuSheetCell(a0, a1 + 0x15, a2 + 5);
    TOMenuDrawKickTmp();
}
