/* tu_110 0x1691c8-0x16cd98: low; ~TOMenuMainHelpSleep (config/tu_map.tsv) */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/tex_anim.h"
#include "ffx/globals.h"

int get_hdd_inst_info_thunk(void) {
    return get_hdd_inst_info();
}

void movie_reset(void)
{
    /* DEBT(ORDER): independent resets preserve original address/store scheduling. */
    g_SaMenuData = 0;
    g_SaMenuTexBuf = 0;
    g_HelpPictureBuf = 0;
    g_SaMenuValueSlots = 0;
    g_SaMenuLists = 0;
    g_SaMenuListCount = 0;
    g_SaMenuShapeRects = 0;
    g_SaMenuTexts = 0;
    g_SaMenuValuePairs = 0;
    g_MsgExpandBuf = 0;
    g_HelpMemUsed = 0;
    g_KernelSlotRecords = 0;
    g_SaMenuPadTrg = 0;
    g_SaMenuPad = 0;
    g_SaMenuPadRep = 0;
}

typedef struct {
    s16 fnIdx;
    s16 arg;
    s8 mode;
    u8 pad5[3];
    s32 off;
} To169278Link;

typedef struct {
    u8 b00;
    u8 b01;
    u8 b02;
    u8 pad03[0x13];
    s16 h16;
    s16 h18;
    s16 h1A;
    u16 h1C;
    s16 h1E;
    u8 pad20[4];
    s16 h24;
    u8 pad26[4];
    u8 b2A;
    u8 pad2B[5];
    To169278Link links[8];
    u8 pad90[0x60];
    s16 hF0;
    s16 hF2;
    s16 hF4;
    s16 hF6;
    s16 hF8;
    s8 bFA;
    s8 bFB;
    s8 bFC;
    u8 padFD;
    s16 hFE;
    s16 h100;
    s16 h102;
    u8 b104;
    s8 b105;
    s8 b106;
    u8 pad107;
    u16 h108;
    u16 h10A;
    s16 h10C;
    u8 pad10E[2];
    s8 b110;
    u8 pad111[5];
    u16 h116;
    u8 pad118[0x20];
} To169278Ent;

typedef struct {
    u8 pad00[0x14];
    s32 w14;
    s32 w18;
    s32 w1C;
    s32 w20;
    s32 w24;
    sptr (**fn)(int); /* number or text address */
    void *p2C;
    s32 w30;
    void *p34;
} To30E070;

extern To169278Ent *g_SaMenuCurRecord;
extern To169278Ent *g_SaMenuShownList;
extern sptr g_SaMenuCurRecordOffset;
typedef union {
    s32 w;
    u16 h;
} ToRegVal;

extern ToRegVal *_to_g_SaMenuValueSlots __asm__("g_SaMenuValueSlots");
extern SaTaskGroup *g_SaMenuTaskGroup;
extern To30E070 _to_g_HddMenuEnterFunc __asm__("g_HddMenuEnterFunc");
extern sptr (**g_SaMenuCondFuncs)(int);
void TOMenuHelpSetExtMode(int, int);
void TOMenuTermHelp(void);
void ResetRecords(void);
u8 *MsgExpandCodes(u8 *, u8 *, int, int *, int *);
u16 TOMenuGetControlPad(void);
u16 TOMenuGetControlPadTrg(void);
u16 TOMenuGetControlPadRep(void);
int SaMenu_loadSbinTextures(sptr);

void MenuCursorBlocked(void)
{
    u16 pad;
    int dir;
    To169278Ent *target;
    int i;

    g_SaMenuMoveAllowed = 0;
    if (g_SaMenuLists == 0) {
        return;
    }
    if (g_SaMenuCurRecord == 0) {
        return;
    }
    pad = 0;
    switch (g_SaMenuCurRecord->b02) {
    case 0:
        pad = g_SaMenuPad;
        break;
    case 1:
        pad = g_SaMenuPadTrg;
        break;
    case 2:
        pad = g_SaMenuPadRep;
        break;
    }
    if (pad == 0) {
        return;
    }
    dir = -1;
    if (pad & 0x1000) dir = 0;
    if (pad & 0x4000) dir = 1;
    if (pad & 0x2000) dir = 3;
    if (pad & 0x8000) dir = 2;
    if (pad & 0x20) dir = 4;
    if (pad & 0x40) dir = 7;
    if (pad & 0x80) dir = 5;
    if (pad & 0x10) dir = 6;
    if (dir < 0) {
        return;
    }
    target = (To169278Ent *)(g_SaMenuData + g_SaMenuCurRecord->links[dir].off);
    if (target == 0) {
        return;
    }
    if (g_SaMenuLists == 0) {
        return;
    }
    for (i = 0; i < g_SaMenuListCount; i++) {
        s32 *hdr = (s32 *)((i * 8) + (sptr)g_SaMenuLists);
        To169278Ent *p = (To169278Ent *)(g_SaMenuData + hdr[0]);
        int n = *(s16 *)(hdr + 1);
        int j;

        for (j = 0; j < n; j++, p++) {
            if (p == target) {
                int blocked = 0;

                if (g_SaMenuCurRecord->links[dir].fnIdx >= 0) {
                    int r = _to_g_HddMenuEnterFunc.fn[g_SaMenuCurRecord->links[dir].fnIdx](g_SaMenuCurRecord->links[dir].arg);

                    if (g_SaMenuCurRecord->links[dir].mode == 0) {
                        if (r == 0) {
                            blocked = 1;
                        }
                    } else {
                        if (r != 0) {
                            blocked = 1;
                        }
                    }
                }
                if (blocked == 0) {
                    g_SaMenuMoveAllowed = 1;
                    return;
                }
            }
        }
    }
}

void MenuCursorStep(ToRegVal *arg0)
{
    s32 oldIdx = g_SaMenuCurList;
    u16 pad;
    int dir;
    To169278Ent *target;
    int i;
    int played;
    int r;

    arg0->w = 0;
    if (g_SaMenuRequest != 0) {
        if (g_SaMenuRequest == 1) {
            TOMenuHelpSetExtMode(g_KernelPostRequestKind, g_KernelPostRequestArg);
            TOMenuTermHelp();
        }
        g_SaMenuRequest = 2;
        g_SaMenuPad = 0;
        g_SaMenuPadTrg = 0;
        g_SaMenuPadRep = 0;
        return;
    }
    if (g_SaMenuLists == 0) {
        return;
    }
    if (g_SaMenuCurRecord == 0) {
        return;
    }
    pad = 0;
    switch (g_SaMenuCurRecord->b02) {
    case 0:
        pad = g_SaMenuPad;
        break;
    case 1:
        pad = g_SaMenuPadTrg;
        break;
    case 2:
        pad = g_SaMenuPadRep;
        break;
    }
    if (pad != 0) {
        dir = -1;
        if (pad & 0x1000) dir = 0;
        if (pad & 0x4000) dir = 1;
        if (pad & 0x2000) dir = 3;
        if (pad & 0x8000) dir = 2;
        if (pad & 0x20) dir = 4;
        if (pad & 0x40) dir = 7;
        if (pad & 0x80) dir = 5;
        if (pad & 0x10) dir = 6;
        played = 0;
        if (dir >= 0) {
            target = (To169278Ent *)(g_SaMenuData + g_SaMenuCurRecord->links[dir].off);
            if (target != 0 && g_SaMenuLists != 0) {
                for (i = 0; i < g_SaMenuListCount; i++) {
                    s32 idx8 = i * 8;
                    s32 *hdr = (s32 *)(idx8 + (sptr)g_SaMenuLists);
                    register sptr base __asm__("$4") = g_SaMenuData;
                    register s32 off __asm__("$2") = hdr[0];
                    int n = *(s16 *)(hdr + 1);
                    register To169278Ent *p __asm__("$17") = (To169278Ent *)(base + off);
                    register int j __asm__("$18");

                    for (j = 0; j < n; j++, p++) {
                        if (p == target) {
                            int blocked = 0;

                            if (g_SaMenuCurRecord->links[dir].fnIdx >= 0) {
                                r = _to_g_HddMenuEnterFunc.fn[g_SaMenuCurRecord->links[dir].fnIdx](g_SaMenuCurRecord->links[dir].arg);

                                if (g_SaMenuCurRecord->links[dir].mode == 0) {
                                    if (r == 0) {
                                        blocked = 1;
                                    }
                                } else {
                                    if (r != 0) {
                                        blocked = 1;
                                    }
                                }
                            }
                            if (blocked == 0) {
                                if (g_SaMenuCurRecord->hF6 != 0 && played == 0 && i != oldIdx) {
                                    played = 1;
                                    SndSepPlaySimple(g_SaMenuCurRecord->hF6 | 0x80000000);
                                }
                                if (g_SaMenuCurRecord->hF0 != 0 && played == 0 && i == oldIdx) {
                                    SndSepPlaySimple(g_SaMenuCurRecord->hF0 | 0x80000000);
                                }
                                g_SaMenuCurRecord = target;
                                g_SaMenuCurList = i;
                                if (i != oldIdx) {
                                    ResetRecords();
                                }
                                g_SaMenuCurRecordOffset = g_SaMenuCurList - g_SaMenuData;
                                if (p->h1C != 0) {
                                    s32 *tbl = (s32 *)((sptr)g_SaMenuValuePairs + (p->h1E << 3));
                                    int k;

                                    for (k = 0; k < p->h1C; k++, tbl += 2) {
                                        _to_g_SaMenuValueSlots[tbl[0]].w = tbl[1];
                                    }
                                }
                                g_SaMenuPad = 0;
                                g_SaMenuPadTrg = 0;
                                g_SaMenuPadRep = 0;
                                arg0->w = 1;
                                return;
                            } else {
                                if (g_SaMenuCurRecord->hF8 != 0) {
                                    played = 1;
                                    SndSepPlaySimple(g_SaMenuCurRecord->hF8 | 0x80000000);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (g_SaMenuRequest == 0) {
        switch (g_SaMenuCurRecord->bFB) {
        case 0:
            break;
        case 1:
            if (g_SaMenuPadTrg & 0x40) {
                int blocked = 0;

                if (g_SaMenuCurRecord->h100 >= 0) {
                    r = g_SaMenuCondFuncs[g_SaMenuCurRecord->h100](g_SaMenuCurRecord->h102);

                    if (g_SaMenuCurRecord->bFC == 0) {
                        if (r == 0) {
                            blocked = 1;
                        }
                    } else {
                        if (r != 0) {
                            blocked = 1;
                        }
                    }
                }
                if (blocked == 0) {
                    g_KernelPostRequestKind = g_SaMenuCurRecord->bFA;
                    g_KernelPostRequestArg = 0;
                    if (g_SaMenuCurRecord->hFE != -1) {
                        g_KernelPostRequestArg = _to_g_SaMenuValueSlots[g_SaMenuCurRecord->hFE].w;
                    }
                    if (g_SaMenuCurRecord->hF2 != 0) {
                        SndSepPlaySimple(g_SaMenuCurRecord->hF2 | 0x80000000);
                    }
                    g_SaMenuRequest = 1;
                    arg0->w = 2;
                } else {
                    if (g_SaMenuCurRecord->hF8 != 0) {
                        SndSepPlaySimple(g_SaMenuCurRecord->hF8 | 0x80000000);
                    }
                }
            }
            break;
        case 2:
            if (g_SaMenuPadTrg & 0x20) {
                int blocked = 0;

                if (g_SaMenuCurRecord->h100 >= 0) {
                    r = g_SaMenuCondFuncs[g_SaMenuCurRecord->h100](g_SaMenuCurRecord->h102);

                    if (g_SaMenuCurRecord->bFC == 0) {
                        if (r == 0) {
                            blocked = 1;
                        }
                    } else {
                        if (r != 0) {
                            blocked = 1;
                        }
                    }
                }
                if (blocked == 0) {
                    g_KernelPostRequestKind = g_SaMenuCurRecord->bFA;
                    g_KernelPostRequestArg = 0;
                    if (g_SaMenuCurRecord->hFE != -1) {
                        g_KernelPostRequestArg = _to_g_SaMenuValueSlots[g_SaMenuCurRecord->hFE].w;
                    }
                    if (g_SaMenuCurRecord->hF4 != 0) {
                        SndSepPlaySimple(g_SaMenuCurRecord->hF4 | 0x80000000);
                    }
                    g_SaMenuRequest = 1;
                    arg0->w = 2;
                } else {
                    if (g_SaMenuCurRecord->hF8 != 0) {
                        SndSepPlaySimple(g_SaMenuCurRecord->hF8 | 0x80000000);
                    }
                }
            }
            break;
        }
    }
}

void menu_list_step(void)
{
    int flag0;
    ToRegVal retry;
    To169278Ent *p;
    int n;
    int i;
    int idx;

    if (g_SaMenuTaskGroup != 0) {
        g_SaMenuTaskGroup->enter.fn();
    }
    TODebugGetPadPrintFlag();
    g_SaMenuPad = TOMenuGetControlPad();
    g_SaMenuPadTrg = TOMenuGetControlPadTrg();
    g_SaMenuPadRep = (TOMenuGetControlPadRep() & 0xFF0F) | (g_SaMenuPadTrg & 0xF0);

retry_top:
    g_SaMenuCurRecordFlag = 0;
    if (g_SaMenuLists != 0) {
        s32 *hdr;
        idx = g_SaMenuCurList;
        hdr = (s32 *)((idx * 8) + (sptr)g_SaMenuLists);
        p = (To169278Ent *)(g_SaMenuData + hdr[0]);
        n = *(s16 *)(hdr + 1);

        for (i = 0; i < n; i++, p++) {
            switch (p->b110) {
            case 0:
            case 1:
                break;
            case 2:
                if (p->h116 != 0) {
                    g_SaMenuPad = 0;
                    g_SaMenuPadTrg = 0;
                    g_SaMenuPadRep = 0;
                }
                break;
            }
        }
    }
    MenuCursorBlocked();
    if (g_SaMenuRequest == 0 && g_SaMenuLists != 0) {
        int changed;
        int curIdx;
        s32 *hdr;

        idx = g_SaMenuCurList;
        hdr = (s32 *)((idx * 8) + (sptr)g_SaMenuLists);
        p = (To169278Ent *)(g_SaMenuData + hdr[0]);
        n = *(s16 *)(hdr + 1);
        curIdx = idx;
        changed = (p != g_SaMenuShownList);
        if (g_SaMenuCurRecord == 0) {
            g_SaMenuCurRecordOffset = (sptr)p;
        } else {
            g_SaMenuCurRecordOffset = idx - g_SaMenuData;
        }
        g_SaMenuShownList = p;

        for (i = 0; i < n; i++, p++) {
            int argA;
            int argB;

            argA = 0;
            if (p->h18 >= 0) {
                argA = _to_g_SaMenuValueSlots[p->h18].w;
            }
            argB = 0;
            if (p->h24 >= 0) {
                argB = _to_g_SaMenuValueSlots[p->h24].w;
            }
            if (p == g_SaMenuCurRecord) {
                g_SaMenuCurRecordFlag = 1;
            } else {
                g_SaMenuCurRecordFlag = 0;
            }
            if (p->b00 != 0) {
                if (p->b00 == 6) {
                    if (changed != 0) {
                        p->b2A = 0;
                        p->h1A = -1;
                    }
                }
            } else {
                MsgExpandCodes((u8 *)g_MsgExpandBuf, (u8 *)g_SaMenuData + *(s32 *)((argA * 4) + ((p->h16 * 4) + (sptr)g_SaMenuTexts)), argB, &flag0, 0);
                if (flag0 != 0) {
                    for (idx = 0; idx < g_SaMenuListCount; idx++) {
                        s32 *hdr2 = (s32 *)((idx * 8) + (sptr)g_SaMenuLists);

                        p = (To169278Ent *)(g_SaMenuData + hdr2[0]);
                        n = *(s16 *)(hdr2 + 1);
                        for (i = 0; i < n; i++, p++) {
                            if (p == g_SaMenuCurRecord) {
                                g_SaMenuCurList = idx;
                                g_SaMenuCurRecordOffset = idx - g_SaMenuData;
                                if (p->h1C != 0) {
                                    s32 *initPairs = (s32 *)((sptr)g_SaMenuValuePairs + (p->h1E * 8));
                                    int r;
                                    for (r = 0; r < p->h1C; r++, initPairs += 2) {
                                        _to_g_SaMenuValueSlots[initPairs[0]].w = initPairs[1];
                                    }
                                }
                                if (curIdx != g_SaMenuCurList) {
                                    ResetRecords();
                                }
                                g_SaMenuPad = 0;
                                g_SaMenuPadTrg = 0;
                                g_SaMenuPadRep = 0;
                                goto retry_top; /* DEBT(GOTO): preserve ee-gcc CFG */
                            }
                        }
                    }
                    goto retry_top; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
        }

        p = g_SaMenuShownList;
        for (i = 0; i < n; i++, p++) {
            if (p->b104 & 1) {
                u16 pad = 0;

                switch (p->b106) {
                case 0:
                    pad = g_SaMenuPad;
                    break;
                case 1:
                    pad = g_SaMenuPadTrg;
                    break;
                case 2:
                    pad = g_SaMenuPad;
                    break;
                }
                if (pad != 0) {
                    int step;
                    int val;
                    u16 idx;
                    int minVal;
                    int maxVal;

                    step = (!(p->b104 & 4)) ? -1 : 1;
                    val = _to_g_SaMenuValueSlots[p->h10C].w;
                    idx = p->h10C;

                    switch (p->b105) {
                    case 0:
                        if (pad & 0x1000) val += step;
                        if (pad & 0x4000) val -= step;
                        break;
                    case 1:
                        if (pad & 0x8000) val += step;
                        if (pad & 0x2000) val -= step;
                        break;
                    case 2:
                        if (pad & 4) val += step;
                        if (pad & 8) val -= step;
                        break;
                    case 3:
                        if (pad & 1) val += step;
                        if (pad & 8) val -= step;
                        break;
                    }
                    minVal = p->h108;
                    maxVal = p->h10A;
                    if (!(p->b104 & 2)) {
                        if (val < minVal) val = minVal;
                        if (val > maxVal) val = maxVal;
                    } else {
                        if (val < minVal) val = maxVal;
                        if (val > maxVal) val = minVal;
                    }
                    _to_g_SaMenuValueSlots[(s16)idx].w = val;
                }
            }
        }
    }
    MenuCursorStep(&retry);
    if (retry.w == 1) {
        goto retry_top; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
}

typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
    u8 b6;
    u8 b7;
} To16A048Cmd;

extern s32 g_SaMenuNumFlag;
extern s32 g_SaMenuNumValue;

void MenuTextCode(u8 **a0, u8 **a1, int a2)
{
    u32 maxDigit;
    u8 *dst = *a0;
    sptr strAddr;
    u8 *src = *a1;
    int val = 0;
    int i;
    To16A048Cmd cmd;

    memcpy(&cmd, src, 8);
    maxDigit = 5;
    src += 8;
    switch (cmd.b1) {
    case 0:
        switch (cmd.b0) {
        case 0:
            val = g_SaMenuCondFuncs[cmd.h2](cmd.h4);
            break;
        case 1:
            val = _to_g_SaMenuValueSlots[cmd.h4].w;
            break;
        }
        if (cmd.b6 == 0) {
            u16 digits[32];
            u16 *q;
            int nz;

            for (i = 0; i < 6; i++) {
                digits[i] = val % 10;
                val /= 10;
            }
            nz = 0;
            for (i = maxDigit; i > 0; i--) {
                if (digits[i] == 0) {
                    if (nz != 0) {
                        digits[i] += 0x30;
                    } else {
                        digits[i] = 0x3A;
                    }
                } else {
                    nz = 1;
                    digits[i] += 0x30;
                }
            }
            digits[i] += 0x30;
            for (i = maxDigit; i >= 0; i--) {
                *dst++ = digits[i];
            }
        } else {
            g_SaMenuNumFlag = cmd.b6;
            g_SaMenuNumValue = val;
        }
        break;
    case 1: {
        u8 *s;
        strAddr = g_SaMenuCondFuncs[cmd.h2](cmd.h4 + a2);
        s = (u8 *)strAddr;

        for (i = 0; s[i] != 0; i++) {
            *dst++ = s[i];
        }
        break;
    }
    }
    *a0 = dst;
    *a1 = src;
}

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u16 h4;
    u16 h6;
    u16 h8;
    u16 hA;
    s32 wC;
} To16A268Cond;

typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
    u16 h6;
    s32 w8;
} To16A268Set;

typedef struct {
    u16 h0;
    s8 b2;
    u8 b3;
    u16 h4;
    u16 h6;
    s32 w8;
} To16A268Call;

extern s32 g_MenuListTextCodeFlag;
extern void (**g_MsgSetCodeHandlers)(int, int);
extern void (**g_MsgCallCodeHandlers)(int);
extern char g_MsgBufferOverMsg[];

u8 *MsgExpandCodes(u8 *dst, u8 *src, int arg2, int *arg3, int *arg4)
{
    To16A268Cond cond;
    To16A268Set setCmd;
    To16A268Call callCmd;
    s8 stack[32];
    int depth = 0;
    int i;
    u8 c;

    if (arg4 != 0) {
        *arg4 = 0;
    }
    for (i = 0; i < 32; i++) {
        stack[i] = 0;
    }
    for (;;) {
        if ((sptr)dst - (sptr)g_MsgExpandBuf >= 0x4000) {
            yiAssert(0, g_AssertErrPrefix, g_MsgBufferOverMsg);
        }
        c = *src++;
        if (c == 0) {
            break;
        }
        if (c < 0x30 && c != 3) {
            u8 c2 = *src++;
            u32 code = (c2 << 8) + c;

            if (code == 0xF90B) {
                g_MenuListTextCodeFlag = 1;
            } else if (c == 0x13 && (u32)(c2 - 0x30) < 8) {
                *dst++ = c;
                *dst++ = c2;
            } else if (c == 0xB && ((u32)(c2 - 0x30) < 0x1A || c2 == 0x60)) {
                *dst++ = c;
                *dst++ = c2;
            } else if (code == 0xF00B) {
                s32 lhs = 0;
                s32 rhs;
                int res;

                memcpy(&cond, src, 16);
                src += 16;
                switch (cond.b0) {
                case 0:
                    lhs = g_SaMenuCondFuncs[cond.h4](cond.h6);
                    break;
                case 1:
                    lhs = _to_g_SaMenuValueSlots[cond.h6].w;
                    break;
                }
                switch (cond.b2) {
                case 0:
                    rhs = g_SaMenuCondFuncs[cond.h8](cond.hA);
                    break;
                case 1:
                    rhs = _to_g_SaMenuValueSlots[cond.hA].w;
                    break;
                case 2:
                default:
                    rhs = cond.wC;
                    break;
                }
                switch (cond.b1) {
                default:
                case 0:
                    res = (rhs == lhs);
                    break;
                case 1:
                    res = (rhs != lhs);
                    break;
                case 2:
                    res = (lhs >= rhs);
                    break;
                case 3:
                    res = (lhs <= rhs);
                    break;
                case 4:
                    res = (lhs > rhs);
                    break;
                case 5:
                    res = (lhs < rhs);
                    break;
                case 6:
                    res = ((rhs & lhs) != 0) ? 1 : 0;
                    break;
                }
                stack[depth++] = res;
            } else if (code == 0xF10B) {
                if (stack[depth - 1] == 0) {
                    int nest = 0;

                    for (;;) {
                        c = *src++;
                        if (c == 0) {
                            goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
                        }
                        if (c < 0x30 && c != 3) {
                            c2 = *src++;
                            code = (c2 << 8) + c;
                            if (nest <= 0) {
                                if (code == 0xF30B) {
                                    break;
                                }
                                if (code == 0xF20B) {
                                    stack[depth - 1] = 0;
                                    depth--;
                                    break;
                                }
                            }
                            if (code == 0xF40B) {
                                src += 8;
                            } else if (code == 0xF60B) {
                                src += 12;
                            } else if (code == 0xF00B) {
                                nest++;
                                src += 16;
                            } else if (code == 0xF70B) {
                                src += 4;
                            } else if (code == 0xF80B) {
                                src += 12;
                            } else if (code == 0xFA0B) {
                                src += 4;
                            } else if (code == 0xF20B) {
                                nest--;
                            }
                        }
                    }
                }
            } else if (code == 0xF20B) {
                stack[depth - 1] = 0;
                depth--;
            } else if (code == 0xF30B) {
                if (stack[depth - 1] != 0) {
                    int nest = 0;

                    for (;;) {
                        c = *src++;
                        if (c == 0) {
                            goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
                        }
                        if (c < 0x30 && c != 3) {
                            c2 = *src++;
                            code = (c2 << 8) + c;
                            if (code == 0xF00B) {
                                nest++;
                                src += 16;
                            } else {
                                if (nest <= 0 && code == 0xF20B) {
                                    stack[depth - 1] = 0;
                                    depth--;
                                    break;
                                }
                                if (code == 0xF20B) {
                                    nest--;
                                }
                                if (code == 0xF40B) {
                                    src += 8;
                                } else if (code == 0xF60B) {
                                    src += 12;
                                } else if (code == 0xF70B) {
                                    src += 4;
                                } else if (code == 0xF80B) {
                                    src += 12;
                                } else if (code == 0xFA0B) {
                                    src += 4;
                                }
                            }
                        }
                    }
                }
            } else if (code == 0xF40B) {
                MenuTextCode(&dst, &src, arg2);
            } else if (code == 0xF60B) {
                if (arg3 != 0) {
                    memcpy(&setCmd, src, 12);
                    switch (setCmd.b0) {
                    case 0:
                        g_MsgSetCodeHandlers[setCmd.h4](setCmd.h2, setCmd.w8);
                        break;
                    case 1:
                        _to_g_SaMenuValueSlots[setCmd.h2].w = setCmd.w8;
                        break;
                    }
                }
                src += 12;
            } else if (code == 0xF70B) {
                if (arg3 != 0) {
                    int off;

                    memcpy(&off, src, 4);
                    *(sptr *)&g_SaMenuCurRecord = g_SaMenuData + off;
                    *arg3 = 1;
                    return 0;
                }
                src += 4;
            } else if (code == 0xF80B) {
                if (arg3 != 0) {
                    memcpy(&callCmd, src, 12);
                    switch (callCmd.b2) {
                    case 0: {
                        int v = _to_g_HddMenuEnterFunc.fn[callCmd.h4](callCmd.h6);
                        ((void (**)(int))_to_g_HddMenuEnterFunc.p34)[callCmd.h0](v);
                        break;
                    }
                    case 1: {
                        int v = _to_g_SaMenuValueSlots[callCmd.h6].w;
                        g_MsgCallCodeHandlers[callCmd.h0](v);
                        break;
                    }
                    case 3: {
                        int v = callCmd.w8;
                        g_MsgCallCodeHandlers[callCmd.h0](v);
                        break;
                    }
                    case 2:
                    case 4:
                        g_MsgCallCodeHandlers[callCmd.h0](0);
                        break;
                    }
                }
                src += 12;
            } else if (code == 0xFA0B) {
                if (arg4 != 0) {
                    *arg4 = 1;
                }
                src += 4;
            } else {
                *dst++ = c;
                *dst++ = c2;
            }
        } else {
            *dst++ = c;
        }
    }
done:
    *dst++ = c;
    if (arg3 != 0) {
        *arg3 = 0;
    }
    return dst;
}

int sceGsSetDefLoadImage(void *, s16, s16, s16, s16, s16, s16, s16);
int sceGsExecLoadImage(void *, void *);

void HddKabe_LoadImage(s32 *a0, s32 *a1, s32 *a2)
{
    u8 sp[0x60];
    int v = g_HddMenuTexVramBase;

    *a1 = a0[0];
    *a2 = a0[1];
    sceGsSetDefLoadImage(sp, v, 1, 0, 0, 0, 0x10, 0x10);
    v += 4;
    FlushCache(0);
    sceGsExecLoadImage(sp, a0 + 4);
    func_002DA610(0, 0);
    sceGsSetDefLoadImage(sp, v, a0[0] / 64, 0x13, 0, 0, a0[0], a0[1]);
    FlushCache(0);
    sceGsExecLoadImage(sp, a0 + 0x104);
    func_002DA610(0, 0);
}

typedef struct {
    u8 pad0[0x20];
    s16 h20;
    s16 h22;
    u8 pad24[7];
    s8 b2B;
} To16AB78Arg;

extern sptr (**g_SaMenuCondFuncs)(int);

int MenuRecordCondition(To16AB78Arg *p)
{
    int r;

    if (p->h20 < 0) {
        return 0;
    }
    r = g_SaMenuCondFuncs[p->h20](p->h22);
    switch (p->b2B) {
    case 0:
        if (r == 0) {
            return 1;
        }
        break;
    case 1:
        if (r != 0) {
            return 1;
        }
        break;
    }
    return 0;
}

typedef struct {
    u8 b00;
    u8 pad01[3];
    s16 h04;
    s16 h06;
    s16 h08;
    s16 h0A;
    s16 h0C;
    s16 h0E;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18;
    s16 h1A;
    u8 pad1C[8];
    s16 h24;
    s16 h26;
    s16 h28;
    u8 b2A;
    u8 pad2B;
    u8 r, g, b, a;
    u8 pad30[0xC2];
    s16 hF2;
    u8 padF4[6];
    s8 bFA;
    u8 padFB[3];
    s16 hFE;
    u8 pad100[0x10];
    s8 b110;
    u8 pad111[3];
    u16 h114;
    u16 h116;
    float f118;
    float f11C;
    u8 pad120[4];
    float f124;
    float f128;
    u8 pad12C[0xC];
} To16AC00Ent;

typedef struct {
    void (*fn0)(int, void *, int, int);
    s32 pad04;
    int (*fn8)(int);
    s32 pad0C;
    void (*fn10)(int);
} To78E498;

extern To78E498 _to_D_0078E498 __asm__("D_0078E498");
extern sptr g_HddProgressPicData, g_HddWallPicData;
extern s32 g_KernelPostRequestArg, g_KernelPostRequestKind;
extern void hdd_DrawProgress(void);
extern void hdd_kabe_disp(void);
extern void menu_list_drawShape(u8 *, To16AC00Ent *, int, int);
extern void GsPkt_TexturedSprite(u8 *, s32, s32, int, int, int, int);
extern void HddKabe_FramePacket();
extern u8 *TOAdpValueFontLClutRight(u8 *, int, int, int, int);
extern u8 *TOAddPktMesValue(u8 *, int, int, int, int);
extern u8 *TOAddPktBaseMesFontLClutRGBA(u8 *, int, u8 *, int, int, int, int, int, int, int);
extern u8 *TOAdpValueFontMClutRight(u8 *, int, int, int, int);
extern u8 *TOAdpValueFont3d80(u8 *, int, int, int, int);

typedef union {
    u_long128 q;
    u32 w[4];
} ToDmaQword;

void menu_list_draw(void)
{
    register u32 tag __asm__("$4");
    register u32 etag __asm__("$6");
    register u32 qwc __asm__("$3");
    register u32 d __asm__("$2");
    int flag;
    int mw, mh;
    s32 w, h;
    int count;
    int i;
    u8 *pkt;
    register DmaChannel *ch __asm__("$23"); /* DEBT(REG): retain GIF channel in s7 across packet draws. */
    To16AC00Ent *ent;

    pkt = Sg_PacketGetPtr();
    if (g_HddWallPicData != 0) {
        hdd_kabe_disp();
    }
    if (g_SaMenuLists != 0) {
        u8 *hdr = (u8 *)((g_SaMenuCurList * 8) + (sptr)g_SaMenuLists);
        ent = (To16AC00Ent *)(g_SaMenuData + *(s32 *)hdr);
        count = *(s16 *)(hdr + 4);
        func_002DA610(0, 0);
        ch = sceDmaGetChan(2);
        for (i = 0; i < count; ) {
            int r18;
            int r24;
            int r26;
            int r28;
            int x, y;
            register u8 *end __asm__("$5");

            r18 = 0;
            if (ent->h18 >= 0) {
                r18 = _to_g_SaMenuValueSlots[ent->h18].w;
            }
            r24 = 0;
            if (ent->h24 >= 0) {
                r24 = _to_g_SaMenuValueSlots[ent->h24].w;
            }
            r28 = 0;
            r26 = 0;
            if (ent->h26 >= 0) {
                r26 = _to_g_SaMenuValueSlots[ent->h26].w;
            }
            if (ent->h28 >= 0) {
                r28 = _to_g_SaMenuValueSlots[ent->h28].w;
            }
            if (ent == (To16AC00Ent *)g_SaMenuCurRecord) {
                g_SaMenuCurRecordFlag = 1;
            } else {
                g_SaMenuCurRecordFlag = 0;
            }
            if (ent->b00 == 2) {
                if (g_SaMenuCurRecord != 0) {
                    To16AC00Ent *cur = (To16AC00Ent *)g_SaMenuCurRecord;
                    x = ent->h0C + r26 + cur->h10;
                    y = ent->h0E + r28 + cur->h12;
                } else {
                    y = 0;
                    x = 0;
                }
            } else {
                int fx = ent->h04 + (int)ent->f118;
                int ox = r26 + ent->h0C;
                int fy = ent->h06 + (int)ent->f11C;
                int oy = r28 + ent->h0E;
                x = fx + ox;
                y = fy + oy;
            }
            __asm__("" : : "m"(flag), "m"(mw), "m"(mh));
            w = ent->h08;
            h = ent->h0A;
            switch (ent->b110) {
            case 0:
                ent->f118 = ent->f11C = 0.0f;
                break;
            case 1:
                ent->f118 += ent->f124;
                ent->f11C += ent->f128;
                if (x < -w) {
                    x += 0x200 + w;
                    ent->f118 += (float)w + 512.0f;
                }
                __asm__("" : "+m"(w));
                if (x > 0x200) {
                    x -= 0x200 + w;
                    ent->f118 -= (float)w + 512.0f;
                }
                if (y < -h) {
                    y += 0x1A0 + h;
                    ent->f11C += (float)h + 416.0f;
                }
                __asm__("" : "+m"(h));
                if (y > 0x1A0) {
                    y -= 0x1A0 + h;
                    ent->f11C -= (float)h + 416.0f;
                }
                break;
            case 2:
                if (ent->h116 != 0) {
                    x = (int)((float)x + ent->f124 * (float)ent->h116);
                    y = (int)((float)y + ent->f128 * (float)ent->h116);
                    if (ent->h114 != 0) {
                        ent->h114--;
                    } else {
                        ent->h116--;
                    }
                }
                break;
            }
            ent->h10 = x;
            ent->h12 = y;
            switch (ent->b00) {
            case 0:
                if (MenuRecordCondition((To16AB78Arg *)ent) == 0) {
                    u8 *src = (u8 *)g_SaMenuData + *(s32 *)((r18 * 4) + ((ent->h16 * 4) + (sptr)g_SaMenuTexts));
                    g_MenuListTextCodeFlag = 0;
                    g_SaMenuNumFlag = 0;
                    MsgExpandCodes((u8 *)g_MsgExpandBuf, src, r24, 0, &flag);
                    if (*(u8 *)g_MsgExpandBuf != 0) {
                        if (flag != 0) {
                            TOGetEasyMesWHFontL((u8 *)g_MsgExpandBuf, &mw, &mh);
                            HddKabe_FramePacket(pkt, x, y, mw, mh);
                            FlushCache(0);
                            sceDmaSend(ch, pkt);
                            func_002DA610(0, 0);
                        }
                        end = TOAddPktBaseMesFontLClutRGBA(pkt + 0x10, 7, (u8 *)g_MsgExpandBuf, x, y, 0, 0x80, 0x80, 0x80, 0x80);
                        {
                            u_long128 z1 = 0;
                            register u_long128 z2 __asm__("$2");
                            __asm__("" : "+r"(end));
                            __asm__("" : "+r"(z1));
                            ((ToDmaQword *)end)->q = z1;
                            d = (u32)(end - pkt) >> 4;
                            etag = 0x70000000;
                            qwc = d - 1;
                            ((ToDmaQword *)end)->w[0] = etag;
                            d = 0x10000000;
                            tag = qwc | d;
                            z2 = 0;
                            __asm__("" : "+r"(z2));
                            ((ToDmaQword *)pkt)->q = z2;
                            ((ToDmaQword *)pkt)->w[0] = tag;
                        }
                        FlushCache(0);
                        sceDmaSend(ch, pkt);
                        func_002DA610(0, 0);
                    }
                    {
                        int flg = g_MenuListTextCodeFlag ? 0x25 : 0;
                        switch (g_SaMenuNumFlag) {
                        case 0:
                            break;
                        case 1:
                            end = TOAdpValueFontMClutRight(pkt + 0x10, g_SaMenuNumValue, x + 0x3C, y, flg);
                            goto send_dma_tag; /* DEBT(GOTO): preserve ee-gcc CFG */
                        case 2:
                            end = TOAdpValueFont3d80(pkt + 0x10, g_SaMenuNumValue, x + 0x3C, y, flg);
                            goto send_dma_tag; /* DEBT(GOTO): preserve ee-gcc CFG */
                        }
                    }
                }
                break;
            case 2:
                if (g_SaMenuCurRecord != 0 && MenuRecordCondition((To16AB78Arg *)ent) == 0) {
                    menu_list_drawShape(pkt, ent, x, y);
                    FlushCache(0);
                    sceDmaSend(ch, pkt);
                    func_002DA610(0, 0);
                }
                break;
            case 1:
                if (MenuRecordCondition((To16AB78Arg *)ent) == 0) {
                    menu_list_drawShape(pkt, ent, x, y);
                    FlushCache(0);
                    sceDmaSend(ch, pkt);
                    func_002DA610(0, 0);
                }
                break;
            case 3:
                if (MenuRecordCondition((To16AB78Arg *)ent) == 0) {
                    int val = g_SaMenuCondFuncs[ent->h16](r18);
                    switch (ent->b2A) {
                    case 0:
                        end = TOAdpValueFontLClutRight(pkt + 0x10, val, x, y, 0);
                        goto send_dma_tag; /* DEBT(GOTO): preserve ee-gcc CFG */
                    case 1:
                        end = TOAddPktMesValue(pkt + 0x10, val, x, y, 0);
                    send_dma_tag:
                        {
                            u_long128 z1 = 0;
                            u_long128 z2;
                            __asm__("" : "+r"(end));
                            ((ToDmaQword *)end)->q = z1;
                            d = (u32)(end - pkt) >> 4;
                            etag = 0x70000000;
                            qwc = d - 1;
                            ((ToDmaQword *)end)->w[0] = etag;
                            d = 0x10000000;
                            __asm__("");
                            tag = qwc | d;
                            z2 = 0;
                            ((ToDmaQword *)pkt)->q = z2;
                            ((ToDmaQword *)pkt)->w[0] = tag;
                        }
                        FlushCache(0);
                        sceDmaSend(ch, pkt);
                        func_002DA610(0, 0);
                        break;
                    }
                }
                break;
            case 4:
                if ((g_SaMenuPadTrg & 0x40) != 0 && g_SaMenuRequest == 0) {
                    g_KernelPostRequestKind = ent->bFA;
                    if (ent->hFE == -1) {
                        g_KernelPostRequestArg = 0;
                    } else {
                        g_KernelPostRequestArg = _to_g_SaMenuValueSlots[ent->hFE].w;
                    }
                    if (ent->hF2 != 0) {
                        SndSepPlaySimple(ent->hF2 | (-2147483647 - 1));
                    }
                    g_SaMenuRequest = 1;
                }
                break;
            case 6:
                if (ent->h1A != r18) {
                    ent->h1A = r18;
                    ent->b2A = 0;
                }
                if (MenuRecordCondition((To16AB78Arg *)ent) == 0) {
                    switch (ent->b2A) {
                    case 0:
                        if (_to_D_0078E498.fn8(1) != 0) {
                            break;
                        }
                        _to_D_0078E498.fn10(ent->h14);
                        _to_D_0078E498.fn0(ent->h16 + r18, (void *)g_HelpPictureBuf, 0, 0);
                        ent->b2A = 1;
                    case 1:
                        if (_to_D_0078E498.fn8(1) != 0) {
                            break;
                        }
                        HddKabe_LoadImage((s32 *)g_HelpPictureBuf, &w, &h);
                        ent->h08 = w;
                        ent->h0A = h;
                        ent->b2A = 2;
                    case 2:
                        GsPkt_TexturedSprite(pkt, g_HddMenuTexVramBase + 4, g_HddMenuTexVramBase, x, y, ent->h08, ent->h0A);
                        FlushCache(0);
                        sceDmaSend(ch, pkt);
                        func_002DA610(0, 0);
                        break;
                    }
                }
                break;
            case 5:
                break;
            }
            ent++;
            {
                int _i = i;
                _i++;
                i = _i;
            }
        }
    }
    if (g_HddProgressPicData != 0) {
        hdd_DrawProgress();
    }
}

void SaMenu_End(void)
{
    extern s32 g_HddSystemCnfSize;
    extern sptr g_HddResourceData;
    extern u8 *dvd_hdd_copy_system_cnf_buff;

    g_SaMenuData = 0;
    g_SaMenuValueSlots = 0;
    g_SaMenuTexBuf = 0;
    g_SaMenuLists = 0;
    g_SaMenuListCount = 0;
    g_SaMenuShapeRects = 0;
    g_SaMenuTexts = 0;
    g_MsgExpandBuf = 0;
    g_KernelSlotRecords = 0;
    g_HelpPictureBuf = 0;
    g_SaMenuFtcBuf = 0;
    g_HddProgressPicData = 0;
    g_HddResourceData = 0;
    g_HddWallPicData = 0;
    dvd_hdd_copy_system_cnf_buff = 0;
    g_HddSystemCnfSize = 0;
    if (g_SaMenuTaskGroup != 0) {
        g_SaMenuTaskGroup->leave.fn();
        g_SaMenuTaskGroup = 0;
    }
    g_SaMenuTask = 0;
}

typedef union {
    struct {
        u16 w;
        u16 h;
        u8 bpp;
        u8 pad5[3];
        s32 clutOff;
        s32 imgOff;
    } s;
    s32 raw[4];
} To16B5B0Ent;

typedef union {
    struct {
        s32 psm;
        u16 w;
        u16 h;
        s32 cbp;
        s32 tbp;
    } s;
    s32 raw[4];
} To16B5B0Tex;

extern s32 g_SaMenuVramBase;
extern To16B5B0Tex _to_g_SaMenuTextures[] __asm__("g_SaMenuTextures");

int SaMenu_loadSbinTextures(sptr arg0)
{
    u8 sp[0x60];
    u8 *base = (u8 *)arg0;
    To16B5B0Ent *ents = (To16B5B0Ent *)(base + 0x10);
    To16B5B0Ent *e;
    int vram = g_SaMenuVramBase;
    int i;

    func_002DA610(0, 0);
    e = ents;
    for (i = 0; i < *(s32 *)(base + 4); i++, e++) {
        _to_g_SaMenuTextures[i].s.w = e->s.w;
        _to_g_SaMenuTextures[i].s.h = e->s.h;
        _to_g_SaMenuTextures[i].s.cbp = vram;
        sceGsSetDefLoadImage(sp, vram, 1, 0, 0, 0, 0x10, 0x10);
        vram += 4;
        FlushCache(0);
        sceGsExecLoadImage(sp, base + e->s.clutOff);
        func_002DA610(0, 0);
    }
    e = ents;
    for (i = 0; i < *(s32 *)(base + 4); i++, e++) {
        int psm;
        int w;
        u16 h;
        switch (e->s.bpp) {
        case 4:
            psm = 0x14;
            break;
        case 8:
            psm = 0x13;
            break;
        case 16:
            psm = 2;
            break;
        case 24:
            psm = 1;
            break;
        case 32:
        default:
            psm = 0;
            break;
        }
        _to_g_SaMenuTextures[i].s.psm = psm;
        _to_g_SaMenuTextures[i].s.tbp = vram;
        w = e->s.w;
        h = e->s.h;
        sceGsSetDefLoadImage(sp, vram, w / 64, psm, 0, 0, w, e->s.h);
        FlushCache(0);
        sceGsExecLoadImage(sp, base + e->s.imgOff);
        func_002DA610(0, 0);
        vram += (s32)(w * h * e->s.bpp) / 2048;
    }
    return vram;
}

void SetFileTables(void)
{
    s32 *hdr = (s32 *)g_SaMenuData;

    if (hdr != 0) {
        g_SaMenuLists = (u8 *)hdr + hdr[2];
        g_SaMenuListCount = hdr[1];
        g_SaMenuShapeRects = (u8 *)hdr + hdr[3];
        g_SaMenuTexts = (u8 *)hdr + hdr[4];
        g_SaMenuValuePairs = (u8 *)hdr + hdr[5];
    }
}

typedef struct {
    s32 off;
    s16 cnt;
    s16 pad;
} To16B838Hdr;

typedef struct {
    u8 b00;
    u8 b01;
    u8 pad02[0x1A];
    u16 h1C;
    s16 h1E;
    u8 pad20[0xF4];
    u16 h114;
    u16 h116;
    s32 w118;
    s32 w11C;
    u16 h120;
    u16 h122;
    u8 pad124[0x14];
} To16B838Ent;

void ResetRecords(void)
{
    To16B838Hdr *hdr = (To16B838Hdr *)((g_SaMenuCurList * 8) + (sptr)g_SaMenuLists); /* DEBT(CAST): index-first address sum, as in MenuCursorBlocked */
    int j;
    int n = hdr->cnt;
    To16B838Ent *p = (To16B838Ent *)((u8 *)g_SaMenuData + hdr->off);

    for (j = 0; j < n; j++, p++) {
        p->h114 = p->h120;
        p->h116 = p->h122;
        p->w118 = 0;
        p->w11C = 0;
    }
}

void FindRecordFlagged(void)
{
    int i;

    g_SaMenuCurRecordOffset = 0;
    g_SaMenuShownList = 0;
    g_SaMenuCurRecord = 0;
    g_SaMenuCurList = 0;
    if (g_SaMenuLists == 0) {
        return;
    }
    for (i = 0; i < g_SaMenuListCount; i++) {
        s32 *hdr = (s32 *)((i * 8) + (sptr)g_SaMenuLists);
        To169278Ent *p = (To169278Ent *)(g_SaMenuData + hdr[0]);
        int n = *(s16 *)(hdr + 1);
        int j;

        ResetRecords();
        for (j = 0; j < n; j++, p++) {
            if (p->b01 & 1) {
                g_SaMenuCurRecord = p;
                g_SaMenuCurList = i;
                g_SaMenuCurRecordOffset = i - g_SaMenuData;
                if (p->h1C != 0) {
                    s32 *q = (s32 *)((sptr)g_SaMenuValuePairs + (p->h1E << 3));
                    int k;

                    for (k = 0; k < p->h1C; k++, q += 2) {
                        _to_g_SaMenuValueSlots[q[0]].w = q[1];
                    }
                }
                return;
            }
        }
    }
}

void FindRecordAt(void)
{
    To169278Ent *target = (To169278Ent *)(g_SaMenuData + g_SaMenuCurRecordOffset);
    int i;

    g_SaMenuCurRecordOffset = 0;
    g_SaMenuShownList = 0;
    g_SaMenuCurRecord = 0;
    g_SaMenuCurList = 0;
    if (g_SaMenuLists == 0) {
        return;
    }
    for (i = 0; i < g_SaMenuListCount; i++) {
        s32 *hdr = (s32 *)((i * 8) + (sptr)g_SaMenuLists);
        To169278Ent *p = (To169278Ent *)(g_SaMenuData + hdr[0]);
        int n = *(s16 *)(hdr + 1);
        int j;

        ResetRecords();
        for (j = 0; j < n; j++, p++) {
            if (p == target) {
                g_SaMenuCurRecord = p;
                g_SaMenuCurList = i;
                g_SaMenuCurRecordOffset = i - g_SaMenuData;
                if (p->h1C != 0) {
                    s32 *q = (s32 *)((sptr)g_SaMenuValuePairs + (p->h1E << 3));
                    int k;

                    for (k = 0; k < p->h1C; k++, q += 2) {
                        _to_g_SaMenuValueSlots[q[0]].w = q[1];
                    }
                }
                return;
            }
        }
    }
}

extern char g_HelpMemGetAssertMsg[];

sptr HelpMem_Get(int a0, int a1)
{
    int max = TOMenuGetHelpWorkSize();
    sptr ret;

    if (a0 == 0) {
        g_HelpMemUsed = 0;
    }
    a1 = ((a1 + 0x3F) / 64) * 64;
    ret = TOMenuGetHelpWorkAdrs() + g_HelpMemUsed;
    g_HelpMemUsed += a1;
    if (g_HelpMemUsed >= max) {
        ((void (*)(int, char *, char *, int, int))yiAssert)(0, g_AssertErrPrefix, g_HelpMemGetAssertMsg, g_HelpMemUsed, max); /* DEBT(CAST) */
    }
    return ret;
}

void HelpMem_Free(int a) {
    g_HelpMemUsed -= ((a + 0x3F) / 64) * 64;
    if (g_HelpMemUsed < 0) {
        yiAssert(0, g_AssertErrPrefix, g_HelpMemFreeAssertMsg);
    }
}

void menu_task_set(void (*v)(void)) {
    g_SaMenuTask = v;
}

int SaMenu_HasTask(void) {
    return g_SaMenuTask != 0;
}

void SaMenu_TaskLoop(void)
{
    for (;;) {
        if (g_SaMenuTask != 0) {
            g_SaMenuTask();
            g_SaMenuTask = 0;
        }
        task_wait(1);
    }
}

extern sptr (*g_SaMenuCondFuncTable[])(int);
extern void (*g_SaMenuSetFuncTable[])(int, int);
extern void (*g_SaMenuActionFuncTable[])(int);
extern s32 g_SaMenuTextureHandle;
extern void *_bce0_B8 __asm__("g_MsgExpandBuf");
extern void *_bce0_D0 __asm__("g_HddProgressPicData");
extern void *_bce0_D4 __asm__("g_HddWallPicData");
extern void *_bce0_D8 __asm__("g_HddResourceData");
extern u8 *dvd_hdd_copy_system_cnf_buff;
extern s32 D_0057CB88;
extern s32 D_0057CB8C;
extern s32 g_HddProgressFrame;
void TOMenuClearControlPadBuff(void);
struct FtcHdr;
int TOFTCTransfer(struct FtcHdr *p);
int sa_task_buff_size_get(int);
SaTaskGroup *sa_task_init2(int n, SaTaskGroup *grp, int owned);
void SetFileTables(void);
void disk_open_check_set(u8);
void hdd_ins_size_check(void);

void sa_menu_start(u32 arg0)
{
    u32 flag;
    int size;

    flag = arg0 & 0x8000;
    arg0 &= 0xFF;
    TOMenuClearControlPadBuff();
    g_SaMenuPadTrg = 0;
    g_SaMenuPad = 0;
    g_SaMenuPadRep = 0;
    switch (arg0) {
    default:
    case 0:
        _to_g_HddMenuEnterFunc.w14 = 1;
        _to_g_HddMenuEnterFunc.w18 = 2;
        _to_g_HddMenuEnterFunc.w30 = 3;
        _to_g_HddMenuEnterFunc.fn = g_SaMenuCondFuncTable;
        _to_g_HddMenuEnterFunc.p2C = g_SaMenuSetFuncTable;
        _to_g_HddMenuEnterFunc.p34 = g_SaMenuActionFuncTable;
        break;
    case 1:
        _to_g_HddMenuEnterFunc.w14 = 4;
        _to_g_HddMenuEnterFunc.w18 = 5;
        _to_g_HddMenuEnterFunc.w30 = 6;
        _to_g_HddMenuEnterFunc.fn = g_SaMenuCondFuncTable;
        _to_g_HddMenuEnterFunc.p2C = g_SaMenuSetFuncTable;
        _to_g_HddMenuEnterFunc.p34 = g_SaMenuActionFuncTable;
        break;
    case 2:
        _to_g_HddMenuEnterFunc.w14 = 7;
        _to_g_HddMenuEnterFunc.w18 = 8;
        _to_g_HddMenuEnterFunc.w30 = 9;
        _to_g_HddMenuEnterFunc.fn = g_SaMenuCondFuncTable;
        _to_g_HddMenuEnterFunc.p2C = g_SaMenuSetFuncTable;
        _to_g_HddMenuEnterFunc.p34 = g_SaMenuActionFuncTable;
        break;
    case 3:
        _to_g_HddMenuEnterFunc.w14 = 10;
        _to_g_HddMenuEnterFunc.w18 = 11;
        _to_g_HddMenuEnterFunc.w30 = 12;
        _to_g_HddMenuEnterFunc.fn = g_SaMenuCondFuncTable;
        _to_g_HddMenuEnterFunc.p2C = g_SaMenuSetFuncTable;
        _to_g_HddMenuEnterFunc.p34 = g_SaMenuActionFuncTable;
        break;
    case 4:
        _to_g_HddMenuEnterFunc.w14 = 13;
        _to_g_HddMenuEnterFunc.w18 = 14;
        _to_g_HddMenuEnterFunc.w30 = 0;
        _to_g_HddMenuEnterFunc.fn = g_SaMenuCondFuncTable;
        _to_g_HddMenuEnterFunc.p2C = g_SaMenuSetFuncTable;
        _to_g_HddMenuEnterFunc.p34 = g_SaMenuActionFuncTable;
        break;
    }
    g_KernelEmptyText[0] = 0;
    g_KernelEmptyText[1] = 0;
    g_KernelEmptyText[2] = 0;
    g_KernelEmptyText[3] = 0;
    g_SaMenuTask = 0;
    g_SaMenuMoveAllowed = 0;
    g_SaMenuRequest = 0;
    g_KernelPostRequestArg = 0;
    if (MsGetSaveConfigEnglish() == 0) {
        _to_g_HddMenuEnterFunc.w1C = 0x30;
    } else {
        _to_g_HddMenuEnterFunc.w1C = 3;
    }
    D_0078E498.f10(_to_g_HddMenuEnterFunc.w1C);
    size = D_0078E498.f14(_to_g_HddMenuEnterFunc.w18);
    g_SaMenuTexBuf = HelpMem_Get(0, size);
    D_0078E498.readFile(_to_g_HddMenuEnterFunc.w18, (void *)g_SaMenuTexBuf, 0, 0);
    D_0078E498.f8(0);
    _to_g_HddMenuEnterFunc.w24 = g_SaMenuTextureHandle = SaMenu_loadSbinTextures(g_SaMenuTexBuf);
    HelpMem_Free(size);
    g_SaMenuTexBuf = 0;

    g_SaMenuFtcBuf = HelpMem_Get(1, D_0078E498.f14(0x12));
    D_0078E498.readFile(0x12, (void *)g_SaMenuFtcBuf, 0, 0);
    D_0078E498.f8(0);
    TOFTCTransfer((struct FtcHdr *)g_SaMenuFtcBuf);

    {
        SaTaskGroup *tsk = sa_task_init2(1, (SaTaskGroup *)HelpMem_Get(1, sa_task_buff_size_get(1)), 0);
        g_SaMenuTaskGroup = tsk;
        tsk->call.start(SaMenu_TaskLoop, 1, 0);
    }

    _to_g_SaMenuValueSlots = (ToRegVal *)HelpMem_Get(1, 0x400);
    func_002EF0D0(_to_g_SaMenuValueSlots, 0, 0x400);
    _bce0_B8 = (void *)HelpMem_Get(1, 0x4000);
    func_002EF0D0(_bce0_B8, 0, 0x4000);

    g_KernelSlotRecords = (ChrRec1D8 *)0;
    _bce0_D0 = 0;
    _bce0_D8 = 0;
    _bce0_D4 = 0;
    g_HddResourceSize = 0;
    dvd_hdd_copy_system_cnf_buff = 0;
    g_HddSystemCnfSize = 0;
    if (arg0 == 4) {
        g_HddProgressFrame = -1;
        D_0057CB88 = 0;
        D_0057CB8C = 0;
        size = ((int (*)(int))((sptr *)&D_0078E498)[5])(0xF);
        g_HddResourceSize = size;
        _bce0_D8 = (void *)HelpMem_Get(1, size);
        D_0078E498.readFile(0xF, _bce0_D8, 0, 0);
        D_0078E498.f8(0);

        _bce0_D0 = (void *)HelpMem_Get(1, D_0078E498.f14(0x10));
        D_0078E498.readFile(0x10, _bce0_D0, 0, 0);
        D_0078E498.f8(0);

        _bce0_D4 = (void *)HelpMem_Get(1, D_0078E498.f14(0x11));
        D_0078E498.readFile(0x11, _bce0_D4, 0, 0);
        D_0078E498.f8(0);

        D_0078E498.f10(1);
        size = D_0078E498.f14(0xD);
        dvd_hdd_copy_system_cnf_buff = (u8 *)HelpMem_Get(1, size + 4);
        g_HddSystemCnfSize = size;
        dvd_hdd_copy_system_cnf_buff[0] = 0;
        D_0078E498.readFile(0xD, dvd_hdd_copy_system_cnf_buff, 0, 0);
        D_0078E498.f8(0);
        dvd_hdd_copy_system_cnf_buff[g_HddSystemCnfSize] = 0;
        D_0078E498.f10(_to_g_HddMenuEnterFunc.w1C);
    } else {
        g_KernelSlotRecords = (ChrRec1D8 *)HelpMem_Get(1, D_0078E498.f14(0));
        D_0078E498.readFile(0, g_KernelSlotRecords, 0, 0);
        D_0078E498.f8(0);
    }
    {
        sptr p = HelpMem_Get(1, D_0078E498.f14(_to_g_HddMenuEnterFunc.w14));
        int id = _to_g_HddMenuEnterFunc.w14;
        g_SaMenuData = p;
        D_0078E498.readFile(id, (void *)p, 0, 0);
    }
    D_0078E498.f8(0);
    g_HelpPictureBuf = (sptr)(void *)HelpMem_Get(1, 0x42000);
    SetFileTables();
    if (arg0 == 4) {
        disk_open_check_set(1);
        hdd_ins_size_check();
    }
    if (flag == 0) {
        FindRecordFlagged();
    } else {
        FindRecordAt();
    }
}

sptr SaMenuGetFtcBuf(void) {
    return g_SaMenuFtcBuf;
}

typedef union {
    u_long128 q;
    struct {
        u64 d0;
        u64 d1;
    } ad;
    struct {
        u32 w0;
        u32 w1;
        u32 w2;
        u32 w3;
    } w;
} ToGifQword;

#define SET_AD(p, d_val, r_val) \
    { \
        ToGifQword *_q = (p); \
        _q->ad.d0 = (d_val); \
        _q->ad.d1 = (r_val); \
    }

#define SET_W4(p, a, b, c, d) \
    { \
        ToGifQword *_q = (p); \
        _q->w.w0 = (a); \
        _q->w.w1 = (b); \
        _q->w.w2 = (c); \
        _q->w.w3 = (d); \
    }

typedef struct {
    s16 u0;
    s16 u1;
    s16 v0;
    s16 v1;
    s16 tex;
    s16 pad0A;
} ToSprRect;

typedef struct {
    s32 psm;
    s16 w;
    s16 h;
    s32 cbp;
    s32 tbp;
} ToSprTex;

void menu_list_drawShape(u8 *pkt, To16AC00Ent *ent, int x, int y)
{
    ToGifQword *p = (ToGifQword *)pkt;
    ToSprRect *r;
    ToSprTex *t;
    int ofs;
    int w;
    int h;
    int tw;
    int th;
    int psm;
    int tbp;
    int cbp;
    int sw;
    int sh;

    ofs = 0;
    if (ent->h18 >= 0) {
        ofs = _to_g_SaMenuValueSlots[ent->h18].w;
    }
    r = (ToSprRect *)g_SaMenuShapeRects;
    r += ent->h16;
    r += ofs;
    t = (ToSprTex *)&_to_g_SaMenuTextures[r->tex];
    psm = t->psm;
    w = t->w;
    h = t->h;

    tw = 1;
    if (w > 16) tw = 5;
    if (w > 32) tw = 6;
    if (w > 64) tw = 7;
    if (w > 128) tw = 8;
    if (w > 256) tw = 9;
    if (w > 512) tw = 10;
    th = 1;
    if (h > 16) th = 5;
    if (h > 32) th = 6;
    if (h > 64) th = 7;
    if (h > 128) th = 8;
    if (h > 256) th = 9;
    if (h > 512) th = 10;

    tbp = _to_g_SaMenuTextures[r->tex].s.tbp;
    cbp = _to_g_SaMenuTextures[r->tex].s.cbp;
    sw = ent->h08;
    sh = ent->h0A;
    p[0].q = 0;
    p[0].w.w0 = 0x1000000E;
    SET_AD(&p[1], 0x1000000000000006UL, 0xE);
    SET_AD(&p[2], 0, 0x3F);
    SET_AD(&p[3], ((u64)(tbp) | ((u64)(w / 64) << 14) | ((u64)(psm) << 20) | ((u64)(tw) << 26) | ((u64)(th) << 30) | ((u64)(1) << 34) | ((u64)(cbp) << 37) | ((u64)(1) << 61)), 0x6);
    SET_AD(&p[4], 0x44, 0x42);
    SET_AD(&p[5], 0x5001D, 0x47);
    SET_AD(&p[6], 0, 0x49);
    SET_AD(&p[7], 0, 0x14);
    SET_AD(&p[8], 0x60AB400000008001UL, 0x413413);
    x += 0x700;
    y += 0x730;

    {
        u32 fone = 0x3F800000;
        p[9].w.w0 = (r->u0 << 4) + 8;
        p[9].w.w1 = (r->v0 << 4) + 8;
        {
            ToGifQword *_q = &p[9];
            _q->w.w2 = fone;
            _q->w.w3 = 0;
        }
        SET_W4(&p[10], ent->r, ent->g, ent->b, ent->a);
        SET_W4(&p[11], x << 4, y << 4, 0xFFFFFF, 0);
        p[12].w.w0 = (r->u1 << 4) + 8;
        p[12].w.w1 = (r->v1 << 4) + 8;
        {
            ToGifQword *_q = &p[12];
            _q->w.w2 = fone;
            _q->w.w3 = 0;
        }
        SET_W4(&p[13], ent->r, ent->g, ent->b, ent->a);
        SET_W4(&p[14], (x + sw) << 4, (y + sh) << 4, 0xFFFFFF, 0);
    }

    p[0].w.w0 = 0x1000000E;
    p[15].q = 0;
    p[15].w.w0 = 0x70000000;
}

void GsPkt_TexturedSprite(u8 *pkt, s32 tbp, s32 cbp, int x, int y, int w, int h)
{
    ToGifQword *p = (ToGifQword *)pkt;
    int tw;
    int th;

    tw = 1;
    if (w > 16) tw = 5;
    if (w > 32) tw = 6;
    if (w > 64) tw = 7;
    if (w > 128) tw = 8;
    if (w > 256) tw = 9;
    if (w > 512) tw = 10;

    th = 1;
    if (h > 16) th = 5;
    if (h > 32) th = 6;
    if (h > 64) th = 7;
    if (h > 128) th = 8;
    if (h > 256) th = 9;
    if (h > 512) th = 10;

    p[0].q = 0;
    SET_AD(&p[1], 0x1000000000000006UL, 0xE);
    SET_AD(&p[2], 0, 0x3F);
    SET_AD(&p[3], ((u64)tbp | ((u64)tw << 26) | ((u64)0x13 << 20) |
            ((u64)(w / 64) << 14) | ((u64)th << 30) | (1ULL << 34) |
            ((u64)cbp << 37) | (1ULL << 61)), 0x6);
    {
        u64 r44 = 0x44;
        u64 r42 = 0x42;
        u64 r5001d = 0x5001D;
        u64 r47 = 0x47;
        u64 r49 = 0x49;
        u64 r14 = 0x14;
        u64 r60 = 0x60AB400000008001UL;
        u64 r413 = 0x413413;
        SET_AD(&p[4], r44, r42);
        SET_AD(&p[5], r5001d, r47);
        SET_AD(&p[6], 0, r49);
        SET_AD(&p[7], 0, r14);
        SET_AD(&p[8], r60, r413);
    }
    p[0].w.w0 = 0x1000000E;

    x += 0x700;
    y += 0x730;

    {
        u32 rff = 0xFFFFFF;
        p[9].w.w0 = 8;
        p[9].w.w1 = 8;
        {
            ToGifQword *_q = &p[9];
            _q->w.w2 = 0x3F800000;
            _q->w.w3 = 0;
        }
        SET_W4(&p[10], 0x80, 0x80, 0x80, 0x80);
        SET_W4(&p[11], x << 4, y << 4, rff, 0);
        p[12].w.w0 = (w << 4) + 8;
        p[12].w.w1 = (h << 4) + 8;
        {
            ToGifQword *_q = &p[12];
            _q->w.w2 = 0x3F800000;
            _q->w.w3 = 0;
        }
        SET_W4(&p[13], 0x80, 0x80, 0x80, 0x80);
        SET_W4(&p[14], (x + w) << 4, (y + h) << 4, rff, 0);
    }

    p[0].w.w0 = 0x1000000E;
    p[15].q = 0;
    p[15].w.w0 = 0x70000000;
}

void HddKabe_FramePacket(ToGifQword *p, int x, int y, int w, int h)
{
    p[0].q = 0;
    SET_AD(&p[1], 0x1000000000000004UL, 0xE);
    SET_AD(&p[2], 0x44, 0x42);
    SET_AD(&p[3], 0x5001D, 0x47);
    SET_AD(&p[4], 0, 0x49);
    SET_AD(&p[5], 0, 0x14);
    SET_AD(&p[6], 0x8022400000008001UL, 0x41414141);

    x += 0x700;
    y += 0x730;

    SET_W4(&p[7], 0x20, 0x20, 0x20, 0x40);
    SET_W4(&p[8], (x - 4) << 4, (y - 4) << 4, 0xFFFFFF, 0);
    SET_W4(&p[9], 0x20, 0x20, 0x20, 0x40);
    SET_W4(&p[10], (x + w + 4) << 4, (y - 4) << 4, 0xFFFFFF, 0);
    SET_W4(&p[11], 0x20, 0x20, 0x20, 0x40);
    SET_W4(&p[12], (x - 4) << 4, (y + h + 6) << 4, 0xFFFFFF, 0);
    SET_W4(&p[13], 0x20, 0x20, 0x20, 0x40);
    SET_W4(&p[14], (x + w + 4) << 4, (y + h + 6) << 4, 0xFFFFFF, 0);

    p[15].q = 0;
    p[15].w.w0 = 0x70000000;
    p[0].w.w0 = 0x1000000E;
}

PartySlot *MsGetSavePlayerPtr_thunk(int id) {
    return MsGetSavePlayerPtr(id);
}

int Ms_BattlesSinceEvent(void) {
    int a = MsGetSaveBattleCount();

    return a - TkGetEncountCounterEventStart();
}

int MsGetSaveBattleCount_thunk(void) {
    return MsGetSaveBattleCount();
}

int KernelPlayerBattles(int id) {
    return MsGetSavePlayerPtr_thunk(id)->battles;
}

int KernelPlayerKnockouts(int id) {
    return MsGetSavePlayerPtr_thunk(id)->knockouts;
}

int KernelPlayerKills(int id) {
    return MsGetSavePlayerPtr_thunk(id)->kills;
}

/* Character-record accessors: MsGetSaveCommand(chr, id) flag tests (ids 0x30xx) and ChrRec1D8 field getters (g_KernelSlotRecords[i]). */

int MsGetSaveItemNum_thunk(int a) {
    return MsGetSaveItemNum(a);
}

int MsImportantGet_thunk(int i) {
    return MsImportantGet(i);
}

int MsGetGIL_thunk(void) {
    return MsGetGIL();
}

s8 KernelEventByte(int i) {
    return ((s8 *)MsGetSaveEventFlag())[i];
}

s32 KernelEventBit(s32 arg0) {
    return ((s8) *(s8 *)(MsGetSaveEventFlag() + (((s32)arg0 / 8))) >> (arg0 & 7)) & 1;
}

int AtelGetScenarioFlag_thunk(void) {
    return AtelGetScenarioFlag();
}

int AtelGetSphereMonitor_thunk(void) {
    return AtelGetSphereMonitor();
}

int MsGetMonsterCapture_thunk(int i) {
    return MsGetMonsterCapture(i);
}

int Thunk_hdd_rmode_get(int i) {
    return hdd_rmode_get(i);
}

int PadButtonBit5(void) {
    if (g_SaMenuPadTrg & 0x20) {
        return 1;
    }
    return 0;
}

s32 PadShoulderHeld(void) {
    /* DEBT(REG): Keep the default and conditional button test result in v0. */
    register s32 var_2 __asm__("$2");

    var_2 = 0;
    if (g_SaMenuMoveAllowed != 0) {
        var_2 = ((g_SaMenuPadTrg | g_SaMenuPadRep) & 0xF000) != 0;
    }
    return var_2;
}

int KernelJoined(int id) {
    return MsGetSavePlyJoin(id) == 1;
}

int PadButtonBit6(void) {
    if (g_SaMenuPadTrg & 0x40) {
        return 1;
    }
    return 0;
}

int SaMenuGetCurRecordFlag(void) {
    return g_SaMenuCurRecordFlag;
}
