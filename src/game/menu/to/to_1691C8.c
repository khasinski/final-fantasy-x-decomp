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
    /* 0x00 */ s16 fnIdx; /* negative: no condition */
    /* 0x02 */ s16 arg;
    /* 0x04 */ s8 mode;   /* 0: free if the condition holds, 1: free if not */
    /* 0x08 */ s32 off;   /* record, from g_SaMenuData */
} SaMenuLink;

/* A union, not a plain float: gcc takes a store to it for a possible change of an int variable (w, h in menu_list_draw). */
typedef union {
    float f;
    s32 w;
} ToScrollOffset;

/* One record of the help menu file, 0x138 bytes. The names are guessed from the use in this file.
   A *Slot is an index into g_SaMenuValueSlots, negative for none; a *Func is an index into g_SaMenuCondFuncs. */
typedef struct {
    /* 0x00 */ u8 kind;           /* 0: text, 1: shape, 2: shape at the current record, 3: number, 4: confirm key, 6: picture */
    /* 0x01 */ u8 flags;          /* bit 0: current record at the start */
    /* 0x02 */ u8 padKind;        /* moves by 0: held keys, 1: new keys, 2: repeated keys */
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ s16 w;
    /* 0x0A */ s16 h;
    /* 0x0C */ s16 offsetX;       /* kind 2: from the current record */
    /* 0x0E */ s16 offsetY;
    /* 0x10 */ s16 drawX;         /* last position on the screen */
    /* 0x12 */ s16 drawY;
    /* 0x14 */ s16 pictureGroup;  /* file group on the disc */
    /* 0x16 */ s16 index;         /* first text, shape or picture; kind 3: function */
    /* 0x18 */ s16 indexSlot;     /* added to index */
    /* 0x1A */ s16 shownPicture;
    /* 0x1C */ u16 pairCount;     /* pairs of g_SaMenuValuePairs to set when the record becomes current */
    /* 0x1E */ s16 firstPair;
    /* 0x20 */ s16 hideFunc;      /* see MenuRecordCondition */
    /* 0x22 */ s16 hideArg;
    /* 0x24 */ s16 textArgSlot;
    /* 0x26 */ s16 xSlot;
    /* 0x28 */ s16 ySlot;
    /* 0x2A */ u8 step;           /* kind 6: loading step; kind 3: font of the number */
    /* 0x2B */ s8 hideMode;
    /* 0x2C */ u8 r, g, b, a;
    /* 0x30 */ SaMenuLink links[8]; /* by direction */
    /* 0x90 */ u8 pad90[0x60];
    /* 0xF0 */ s16 moveSound;
    /* 0xF2 */ s16 confirmSound;
    /* 0xF4 */ s16 cancelSound;
    /* 0xF6 */ s16 listSound;     /* move to another list */
    /* 0xF8 */ s16 blockedSound;
    /* 0xFA */ s8 requestKind;    /* g_KernelPostRequestKind */
    /* 0xFB */ s8 requestKey;     /* 0: none, 1: pad bit 0x40, 2: pad bit 0x20 */
    /* 0xFC */ s8 requestMode;
    /* 0xFE */ s16 requestArgSlot;
    /* 0x100 */ s16 requestFunc;
    /* 0x102 */ s16 requestFuncArg;
    /* 0x104 */ u8 valueFlags;    /* 1: the keys change a value, 2: it wraps around, 4: positive step */
    /* 0x105 */ s8 valueKeys;
    /* 0x106 */ s8 valuePadKind;
    /* 0x108 */ u16 valueMin;
    /* 0x10A */ u16 valueMax;
    /* 0x10C */ s16 valueSlot;
    /* 0x10E */ u8 pad10E[2];
    /* 0x110 */ s8 scrollMode;    /* 0: none, 1: endless, 2: slides in */
    /* 0x111 */ u8 pad111[3];
    /* 0x114 */ u16 scrollDelay;  /* frames left */
    /* 0x116 */ u16 scrollFrames; /* frames left, keys are off until 0 */
    /* 0x118 */ ToScrollOffset scrollX; /* what has been scrolled so far */
    /* 0x11C */ ToScrollOffset scrollY;
    /* 0x120 */ u16 startDelay;   /* see ResetRecords */
    /* 0x122 */ u16 startFrames;
    /* 0x124 */ float speedX;     /* added to scrollX in every frame */
    /* 0x128 */ float speedY;
    /* 0x12C */ u8 pad12C[0xC];
} SaMenuRecord;

typedef struct {
    u8 pad00[0x14];
    s32 dataFile;     /* file numbers in the group, names guessed from sa_menu_start */
    s32 textureFile;
    s32 fileGroup;    /* by language */
    s32 w20;
    s32 textureHandle;
    sptr (**fn)(int); /* number or text address */
    void (**setFuncs)(int, int);
    s32 w30;
    void (**actionFuncs)(int);
} To30E070;

extern SaMenuRecord *g_SaMenuCurRecord;
extern SaMenuRecord *g_SaMenuShownList;
extern sptr g_SaMenuCurRecordOffset;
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
    SaMenuRecord *target;
    int i;

    g_SaMenuMoveAllowed = 0;
    if (g_SaMenuLists == 0) {
        return;
    }
    if (g_SaMenuCurRecord == 0) {
        return;
    }
    pad = 0;
    switch (g_SaMenuCurRecord->padKind) {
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
    target = (SaMenuRecord *)(g_SaMenuData + g_SaMenuCurRecord->links[dir].off);
    if (target == 0) {
        return;
    }
    if (g_SaMenuLists == 0) {
        return;
    }
    for (i = 0; i < g_SaMenuListCount; i++) {
        SaMenuRecord *p = (SaMenuRecord *)(g_SaMenuData + g_SaMenuLists[i].off);
        int n = g_SaMenuLists[i].cnt;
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

void MenuCursorStep(SaMenuValue *result)
{
    s32 oldIdx = g_SaMenuCurList;
    u16 pad;
    int dir;
    SaMenuRecord *target;
    int i;
    int played;
    int r;

    result->w = 0;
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
    switch (g_SaMenuCurRecord->padKind) {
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
            target = (SaMenuRecord *)(g_SaMenuData + g_SaMenuCurRecord->links[dir].off);
            if (target != 0 && g_SaMenuLists != 0) {
                for (i = 0; i < g_SaMenuListCount; i++) {
                    register sptr base __asm__("$4") = g_SaMenuData; /* DEBT(REG): the code differs without any one of the four pins */
                    register s32 off __asm__("$2") = g_SaMenuLists[i].off; /* DEBT(REG): see base */
                    int n = g_SaMenuLists[i].cnt;
                    register SaMenuRecord *p __asm__("$17") = (SaMenuRecord *)(base + off); /* DEBT(REG): see base */
                    register int j __asm__("$18"); /* DEBT(REG): see base */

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
                                if (g_SaMenuCurRecord->listSound != 0 && played == 0 && i != oldIdx) {
                                    played = 1;
                                    SndSepPlaySimple(g_SaMenuCurRecord->listSound | 0x80000000);
                                }
                                if (g_SaMenuCurRecord->moveSound != 0 && played == 0 && i == oldIdx) {
                                    SndSepPlaySimple(g_SaMenuCurRecord->moveSound | 0x80000000);
                                }
                                g_SaMenuCurRecord = target;
                                g_SaMenuCurList = i;
                                if (i != oldIdx) {
                                    ResetRecords();
                                }
                                g_SaMenuCurRecordOffset = g_SaMenuCurList - g_SaMenuData;
                                if (p->pairCount != 0) {
                                    s32 *tbl = g_SaMenuValuePairs[p->firstPair];
                                    int k;

                                    for (k = 0; k < p->pairCount; k++, tbl += 2) {
                                        g_SaMenuValueSlots[tbl[0]].w = tbl[1];
                                    }
                                }
                                g_SaMenuPad = 0;
                                g_SaMenuPadTrg = 0;
                                g_SaMenuPadRep = 0;
                                result->w = 1;
                                return;
                            } else {
                                if (g_SaMenuCurRecord->blockedSound != 0) {
                                    played = 1;
                                    SndSepPlaySimple(g_SaMenuCurRecord->blockedSound | 0x80000000);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (g_SaMenuRequest == 0) {
        switch (g_SaMenuCurRecord->requestKey) {
        case 0:
            break;
        case 1:
            if (g_SaMenuPadTrg & 0x40) {
                int blocked = 0;

                if (g_SaMenuCurRecord->requestFunc >= 0) {
                    r = g_SaMenuCondFuncs[g_SaMenuCurRecord->requestFunc](g_SaMenuCurRecord->requestFuncArg);

                    if (g_SaMenuCurRecord->requestMode == 0) {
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
                    g_KernelPostRequestKind = g_SaMenuCurRecord->requestKind;
                    g_KernelPostRequestArg = 0;
                    if (g_SaMenuCurRecord->requestArgSlot != -1) {
                        g_KernelPostRequestArg = g_SaMenuValueSlots[g_SaMenuCurRecord->requestArgSlot].w;
                    }
                    if (g_SaMenuCurRecord->confirmSound != 0) {
                        SndSepPlaySimple(g_SaMenuCurRecord->confirmSound | 0x80000000);
                    }
                    g_SaMenuRequest = 1;
                    result->w = 2;
                } else {
                    if (g_SaMenuCurRecord->blockedSound != 0) {
                        SndSepPlaySimple(g_SaMenuCurRecord->blockedSound | 0x80000000);
                    }
                }
            }
            break;
        case 2:
            if (g_SaMenuPadTrg & 0x20) {
                int blocked = 0;

                if (g_SaMenuCurRecord->requestFunc >= 0) {
                    r = g_SaMenuCondFuncs[g_SaMenuCurRecord->requestFunc](g_SaMenuCurRecord->requestFuncArg);

                    if (g_SaMenuCurRecord->requestMode == 0) {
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
                    g_KernelPostRequestKind = g_SaMenuCurRecord->requestKind;
                    g_KernelPostRequestArg = 0;
                    if (g_SaMenuCurRecord->requestArgSlot != -1) {
                        g_KernelPostRequestArg = g_SaMenuValueSlots[g_SaMenuCurRecord->requestArgSlot].w;
                    }
                    if (g_SaMenuCurRecord->cancelSound != 0) {
                        SndSepPlaySimple(g_SaMenuCurRecord->cancelSound | 0x80000000);
                    }
                    g_SaMenuRequest = 1;
                    result->w = 2;
                } else {
                    if (g_SaMenuCurRecord->blockedSound != 0) {
                        SndSepPlaySimple(g_SaMenuCurRecord->blockedSound | 0x80000000);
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
    SaMenuValue retry;
    SaMenuRecord *p;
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
        idx = g_SaMenuCurList;
        p = (SaMenuRecord *)(g_SaMenuData + g_SaMenuLists[idx].off);
        n = g_SaMenuLists[idx].cnt;

        for (i = 0; i < n; i++, p++) {
            switch (p->scrollMode) {
            case 0:
            case 1:
                break;
            case 2:
                if (p->scrollFrames != 0) {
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

        idx = g_SaMenuCurList;
        p = (SaMenuRecord *)(g_SaMenuData + g_SaMenuLists[idx].off);
        n = g_SaMenuLists[idx].cnt;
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
            if (p->indexSlot >= 0) {
                argA = g_SaMenuValueSlots[p->indexSlot].w;
            }
            argB = 0;
            if (p->textArgSlot >= 0) {
                argB = g_SaMenuValueSlots[p->textArgSlot].w;
            }
            if (p == g_SaMenuCurRecord) {
                g_SaMenuCurRecordFlag = 1;
            } else {
                g_SaMenuCurRecordFlag = 0;
            }
            if (p->kind != 0) {
                if (p->kind == 6) {
                    if (changed != 0) {
                        p->step = 0;
                        p->shownPicture = -1;
                    }
                }
            } else {
                MsgExpandCodes(g_MsgExpandBuf, (u8 *)g_SaMenuData + (&g_SaMenuTexts[p->index])[argA], argB, &flag0, 0);
                if (flag0 != 0) {
                    for (idx = 0; idx < g_SaMenuListCount; idx++) {

                        p = (SaMenuRecord *)(g_SaMenuData + g_SaMenuLists[idx].off);
                        n = g_SaMenuLists[idx].cnt;
                        for (i = 0; i < n; i++, p++) {
                            if (p == g_SaMenuCurRecord) {
                                g_SaMenuCurList = idx;
                                g_SaMenuCurRecordOffset = idx - g_SaMenuData;
                                if (p->pairCount != 0) {
                                    s32 *initPairs = g_SaMenuValuePairs[p->firstPair];
                                    int r;
                                    for (r = 0; r < p->pairCount; r++, initPairs += 2) {
                                        g_SaMenuValueSlots[initPairs[0]].w = initPairs[1];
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
            if (p->valueFlags & 1) {
                u16 pad = 0;

                switch (p->valuePadKind) {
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

                    step = (!(p->valueFlags & 4)) ? -1 : 1;
                    val = g_SaMenuValueSlots[p->valueSlot].w;
                    idx = p->valueSlot;

                    switch (p->valueKeys) {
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
                    minVal = p->valueMin;
                    maxVal = p->valueMax;
                    if (!(p->valueFlags & 2)) {
                        if (val < minVal) val = minVal;
                        if (val > maxVal) val = maxVal;
                    } else {
                        if (val < minVal) val = maxVal;
                        if (val > maxVal) val = minVal;
                    }
                    g_SaMenuValueSlots[(s16)idx].w = val;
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
    u8 source; /* 0: function, 1: value slot */
    u8 isText;
    u16 func;
    u16 arg;   /* or the slot */
    u8 font;   /* g_SaMenuNumFlag, 0: digits in the text */
    u8 pad7;
} To16A048Cmd;

extern s32 g_SaMenuNumFlag;
extern s32 g_SaMenuNumValue;

void MenuTextCode(u8 **dstp, u8 **srcp, int textArg)
{
    u32 maxDigit;
    u8 *dst = *dstp;
    sptr strAddr;
    u8 *src = *srcp;
    int val = 0;
    int i;
    To16A048Cmd cmd;

    memcpy(&cmd, src, 8);
    maxDigit = 5;
    src += 8;
    switch (cmd.isText) {
    case 0:
        switch (cmd.source) {
        case 0:
            val = g_SaMenuCondFuncs[cmd.func](cmd.arg);
            break;
        case 1:
            val = g_SaMenuValueSlots[cmd.arg].w;
            break;
        }
        if (cmd.font == 0) {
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
            g_SaMenuNumFlag = cmd.font;
            g_SaMenuNumValue = val;
        }
        break;
    case 1: {
        u8 *s;
        strAddr = g_SaMenuCondFuncs[cmd.func](cmd.arg + textArg);
        s = (u8 *)strAddr;

        for (i = 0; s[i] != 0; i++) {
            *dst++ = s[i];
        }
        break;
    }
    }
    *dstp = dst;
    *srcp = src;
}

typedef struct {
    u8 leftSource; /* 0: function, 1: value slot */
    u8 compare;    /* 0: ==, 1: !=, 2: >=, 3: <=, 4: >, 5: <, 6: & */
    u8 rightSource; /* 2: rightValue */
    u8 pad3;
    u16 leftFunc;
    u16 leftArg;   /* or the slot */
    u16 rightFunc;
    u16 rightArg;
    s32 rightValue;
} To16A268Cond;

typedef struct {
    u8 target;  /* 0: function, 1: value slot */
    u8 pad1;
    u16 arg;    /* or the slot */
    u16 func;
    u16 pad6;
    s32 value;
} To16A268Set;

typedef struct {
    u16 action;
    s8 source;  /* 0: function, 1: value slot, 3: value */
    u8 pad3;
    u16 func;
    u16 arg;    /* or the slot */
    s32 value;
} To16A268Call;

extern s32 g_MenuListTextCodeFlag;
extern void (**g_MsgSetCodeHandlers)(int, int);
extern void (**g_MsgCallCodeHandlers)(int);
extern char g_MsgBufferOverMsg[];

/* jumped: set to 1 when the text goes to another record; 0: the codes that act are skipped.
   framed: set to 1 when the text wants a frame (code 0xFA0B). */
u8 *MsgExpandCodes(u8 *dst, u8 *src, int textArg, int *jumped, int *framed)
{
    To16A268Cond cond;
    To16A268Set setCmd;
    To16A268Call callCmd;
    s8 stack[32];
    int depth = 0;
    int i;
    u8 c;

    if (framed != 0) {
        *framed = 0;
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
                switch (cond.leftSource) {
                case 0:
                    lhs = g_SaMenuCondFuncs[cond.leftFunc](cond.leftArg);
                    break;
                case 1:
                    lhs = g_SaMenuValueSlots[cond.leftArg].w;
                    break;
                }
                switch (cond.rightSource) {
                case 0:
                    rhs = g_SaMenuCondFuncs[cond.rightFunc](cond.rightArg);
                    break;
                case 1:
                    rhs = g_SaMenuValueSlots[cond.rightArg].w;
                    break;
                case 2:
                default:
                    rhs = cond.rightValue;
                    break;
                }
                switch (cond.compare) {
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
                MenuTextCode(&dst, &src, textArg);
            } else if (code == 0xF60B) {
                if (jumped != 0) {
                    memcpy(&setCmd, src, 12);
                    switch (setCmd.target) {
                    case 0:
                        g_MsgSetCodeHandlers[setCmd.func](setCmd.arg, setCmd.value);
                        break;
                    case 1:
                        g_SaMenuValueSlots[setCmd.arg].w = setCmd.value;
                        break;
                    }
                }
                src += 12;
            } else if (code == 0xF70B) {
                if (jumped != 0) {
                    int off;

                    memcpy(&off, src, 4);
                    *(sptr *)&g_SaMenuCurRecord = g_SaMenuData + off;
                    *jumped = 1;
                    return 0;
                }
                src += 4;
            } else if (code == 0xF80B) {
                if (jumped != 0) {
                    memcpy(&callCmd, src, 12);
                    switch (callCmd.source) {
                    case 0: {
                        int v = _to_g_HddMenuEnterFunc.fn[callCmd.func](callCmd.arg);
                        _to_g_HddMenuEnterFunc.actionFuncs[callCmd.action](v);
                        break;
                    }
                    case 1: {
                        int v = g_SaMenuValueSlots[callCmd.arg].w;
                        g_MsgCallCodeHandlers[callCmd.action](v);
                        break;
                    }
                    case 3: {
                        int v = callCmd.value;
                        g_MsgCallCodeHandlers[callCmd.action](v);
                        break;
                    }
                    case 2:
                    case 4:
                        g_MsgCallCodeHandlers[callCmd.action](0);
                        break;
                    }
                }
                src += 12;
            } else if (code == 0xFA0B) {
                if (framed != 0) {
                    *framed = 1;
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
    if (jumped != 0) {
        *jumped = 0;
    }
    return dst;
}


/* A picture of the help menu with 256 colours. */
typedef struct {
    /* 0x000 */ s32 w;
    /* 0x004 */ s32 h;
    /* 0x008 */ s32 w08[2];
    /* 0x010 */ u32 clut[0x100];
    /* 0x410 */ u8 pixels[1]; /* w * h */
} HddPicture;

void HddKabe_LoadImage(HddPicture *pic, s32 *outW, s32 *outH)
{
    u8 image[0x60];
    int vram = g_HddMenuTexVramBase;

    *outW = pic->w;
    *outH = pic->h;
    sceGsSetDefLoadImage(image, vram, 1, 0, 0, 0, 0x10, 0x10);
    vram += 4;
    FlushCache(0);
    sceGsExecLoadImage(image, pic->clut);
    sceGsSyncPath(0, 0);
    sceGsSetDefLoadImage(image, vram, pic->w / 64, 0x13, 0, 0, pic->w, pic->h);
    FlushCache(0);
    sceGsExecLoadImage(image, pic->pixels);
    sceGsSyncPath(0, 0);
}

extern sptr (**g_SaMenuCondFuncs)(int);

int MenuRecordCondition(SaMenuRecord *p)
{
    int r;

    if (p->hideFunc < 0) {
        return 0;
    }
    r = g_SaMenuCondFuncs[p->hideFunc](p->hideArg);
    switch (p->hideMode) {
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

extern u8 *g_HddProgressPicData, *g_HddWallPicData;
extern void *g_HddResourceData;
extern s32 g_KernelPostRequestArg, g_KernelPostRequestKind;
extern void hdd_DrawProgress(void);
extern void hdd_kabe_disp(void);
extern void menu_list_drawShape(u8 *, SaMenuRecord *, int, int);
extern void GsPkt_TexturedSprite(u8 *, s32, s32, int, int, int, int);
union ToGifQword;
void HddKabe_FramePacket(union ToGifQword *p, int x, int y, int w, int h);
extern u8 *TOAdpValueFontLClutRight(u8 *, int, int, int, int);
extern u8 *TOAddPktMesValue(u8 *, int, int, int, int);
extern u8 *TOAddPktBaseMesFontLClutRGBA(u8 *, int, u8 *, int, int, int, int, int, int, int);
extern u8 *TOAdpValueFontMClutRight(u8 *, int, int, int, int);
extern u8 *TOAdpValueFont3d80(u8 *, int, int, int, int);

typedef union {
    u_long128 q;
    u32 w[4];
} ToDmaQword;

/* Closes the packet between pkt and end with a DMAend tag, writes the DMAcnt tag in front of it and sends it. */
#define SEND_MENU_PACKET(ch, pkt, end, qwc) { \
    ((ToDmaQword *)(end))->q = 0; \
    ((ToDmaQword *)(end))->w[0] = 0x70000000; \
    (qwc) = (u32)((end) - (pkt)) >> 4; \
    ((ToDmaQword *)(pkt))->q = 0; \
    ((ToDmaQword *)(pkt))->w[0] = ((qwc) - 1) | 0x10000000; \
    FlushCache(0); \
    sceDmaSend(ch, pkt); \
    sceGsSyncPath(0, 0); \
}

void menu_list_draw(void)
{
    int flag;
    int mw, mh;
    s32 w, h;
    int count;
    u32 qwc;
    int i;
    u8 *pkt;
    DmaChannel *ch;
    SaMenuRecord *ent;

    pkt = Sg_PacketGetPtr();
    if (g_HddWallPicData != 0) {
        hdd_kabe_disp();
    }
    if (g_SaMenuLists != 0) {
        ent = (SaMenuRecord *)(g_SaMenuData + g_SaMenuLists[g_SaMenuCurList].off);
        count = g_SaMenuLists[g_SaMenuCurList].cnt;
        sceGsSyncPath(0, 0);
        ch = sceDmaGetChan(2);
        for (i = 0; i < count; i++, ent++) {
            int textIndex;
            int textArg;
            int slideX;
            int slideY;
            int x, y;
            u8 *end;

            textIndex = 0;
            if (ent->indexSlot >= 0) {
                textIndex = g_SaMenuValueSlots[ent->indexSlot].w;
            }
            textArg = 0;
            if (ent->textArgSlot >= 0) {
                textArg = g_SaMenuValueSlots[ent->textArgSlot].w;
            }
            slideY = 0;
            slideX = 0;
            if (ent->xSlot >= 0) {
                slideX = g_SaMenuValueSlots[ent->xSlot].w;
            }
            if (ent->ySlot >= 0) {
                slideY = g_SaMenuValueSlots[ent->ySlot].w;
            }
            if (ent == g_SaMenuCurRecord) {
                g_SaMenuCurRecordFlag = 1;
            } else {
                g_SaMenuCurRecordFlag = 0;
            }
            if (ent->kind == 2) {
                if (g_SaMenuCurRecord != 0) {
                    SaMenuRecord *cur = g_SaMenuCurRecord;
                    x = ent->offsetX + slideX + cur->drawX;
                    y = ent->offsetY + slideY + cur->drawY;
                } else {
                    y = 0;
                    x = 0;
                }
            } else {
                int fx = ent->x + (int)ent->scrollX.f;
                int ox = slideX + ent->offsetX;
                int fy = ent->y + (int)ent->scrollY.f;
                int oy = slideY + ent->offsetY;
                x = fx + ox;
                y = fy + oy;
            }
            w = ent->w;
            h = ent->h;
            switch (ent->scrollMode) {
            case 0:
                ent->scrollX.f = ent->scrollY.f = 0.0f;
                break;
            case 1:
                ent->scrollX.f += ent->speedX;
                ent->scrollY.f += ent->speedY;
                if (x < -w) {
                    x += 0x200 + w;
                    ent->scrollX.f += (float)w + 512.0f;
                }
                if (x > 0x200) {
                    x -= 0x200 + w;
                    ent->scrollX.f -= (float)w + 512.0f;
                }
                if (y < -h) {
                    y += 0x1A0 + h;
                    ent->scrollY.f += (float)h + 416.0f;
                }
                if (y > 0x1A0) {
                    y -= 0x1A0 + h;
                    ent->scrollY.f -= (float)h + 416.0f;
                }
                break;
            case 2:
                if (ent->scrollFrames != 0) {
                    x = (int)((float)x + ent->speedX * (float)ent->scrollFrames);
                    y = (int)((float)y + ent->speedY * (float)ent->scrollFrames);
                    if (ent->scrollDelay != 0) {
                        ent->scrollDelay--;
                    } else {
                        ent->scrollFrames--;
                    }
                }
                break;
            }
            ent->drawX = x;
            ent->drawY = y;
            switch (ent->kind) {
            case 0:
                if (MenuRecordCondition(ent) == 0) {
                    u8 *src = (u8 *)g_SaMenuData + (&g_SaMenuTexts[ent->index])[textIndex];
                    g_MenuListTextCodeFlag = 0;
                    g_SaMenuNumFlag = 0;
                    MsgExpandCodes(g_MsgExpandBuf, src, textArg, 0, &flag);
                    if (*g_MsgExpandBuf != 0) {
                        if (flag != 0) {
                            TOGetEasyMesWHFontL(g_MsgExpandBuf, &mw, &mh);
                            HddKabe_FramePacket(pkt, x, y, mw, mh);
                            FlushCache(0);
                            sceDmaSend(ch, pkt);
                            sceGsSyncPath(0, 0);
                        }
                        end = TOAddPktBaseMesFontLClutRGBA(pkt + 0x10, 7, g_MsgExpandBuf, x, y, 0, 0x80, 0x80, 0x80, 0x80);
                        SEND_MENU_PACKET(ch, pkt, end, qwc);
                    }
                    {
                        int flg = g_MenuListTextCodeFlag ? 0x25 : 0;
                        switch (g_SaMenuNumFlag) {
                        case 0:
                            break;
                        case 1:
                            end = TOAdpValueFontMClutRight(pkt + 0x10, g_SaMenuNumValue, x + 0x3C, y, flg);
                            SEND_MENU_PACKET(ch, pkt, end, qwc);
                            break;
                        case 2:
                            end = TOAdpValueFont3d80(pkt + 0x10, g_SaMenuNumValue, x + 0x3C, y, flg);
                            SEND_MENU_PACKET(ch, pkt, end, qwc);
                            break;
                        }
                    }
                }
                break;
            case 2:
                if (g_SaMenuCurRecord != 0 && MenuRecordCondition(ent) == 0) {
                    menu_list_drawShape(pkt, ent, x, y);
                    FlushCache(0);
                    sceDmaSend(ch, pkt);
                    sceGsSyncPath(0, 0);
                }
                break;
            case 1:
                if (MenuRecordCondition(ent) == 0) {
                    menu_list_drawShape(pkt, ent, x, y);
                    FlushCache(0);
                    sceDmaSend(ch, pkt);
                    sceGsSyncPath(0, 0);
                }
                break;
            case 3:
                if (MenuRecordCondition(ent) == 0) {
                    int val = g_SaMenuCondFuncs[ent->index](textIndex);
                    switch (ent->step) {
                    case 0:
                        end = TOAdpValueFontLClutRight(pkt + 0x10, val, x, y, 0);
                        SEND_MENU_PACKET(ch, pkt, end, qwc);
                        break;
                    case 1:
                        end = TOAddPktMesValue(pkt + 0x10, val, x, y, 0);
                        SEND_MENU_PACKET(ch, pkt, end, qwc);
                        break;
                    }
                }
                break;
            case 4:
                if ((g_SaMenuPadTrg & 0x40) != 0 && g_SaMenuRequest == 0) {
                    g_KernelPostRequestKind = ent->requestKind;
                    if (ent->requestArgSlot == -1) {
                        g_KernelPostRequestArg = 0;
                    } else {
                        g_KernelPostRequestArg = g_SaMenuValueSlots[ent->requestArgSlot].w;
                    }
                    if (ent->confirmSound != 0) {
                        SndSepPlaySimple(ent->confirmSound | (-2147483647 - 1));
                    }
                    g_SaMenuRequest = 1;
                }
                break;
            case 6:
                if (ent->shownPicture != textIndex) {
                    ent->shownPicture = textIndex;
                    ent->step = 0;
                }
                if (MenuRecordCondition(ent) == 0) {
                    switch (ent->step) {
                    case 0:
                        if (g_CdSys.f8(1) != 0) {
                            break;
                        }
                        g_CdSys.f10(ent->pictureGroup);
                        g_CdSys.readFile(ent->index + textIndex, g_HelpPictureBuf, 0, 0);
                        ent->step = 1;
                    case 1:
                        if (g_CdSys.f8(1) != 0) {
                            break;
                        }
                        HddKabe_LoadImage((HddPicture *)g_HelpPictureBuf, &w, &h);
                        ent->w = w;
                        ent->h = h;
                        ent->step = 2;
                    case 2:
                        GsPkt_TexturedSprite(pkt, g_HddMenuTexVramBase + 4, g_HddMenuTexVramBase, x, y, ent->w, ent->h);
                        FlushCache(0);
                        sceDmaSend(ch, pkt);
                        sceGsSyncPath(0, 0);
                        break;
                    }
                }
                break;
            case 5:
                break;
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

/* Head of the texture file; the offsets of its entries count from the head. */
typedef struct SaMenuTexFile {
    /* 0x00 */ s32 w00;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 w08[2];
    /* 0x10 */ To16B5B0Ent entries[1]; /* of count */
} SaMenuTexFile;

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
extern To16B5B0Tex g_SaMenuTextures[];

int SaMenu_loadSbinTextures(sptr fileAddr)
{
    u8 image[0x60];
    SaMenuTexFile *file = (SaMenuTexFile *)fileAddr;
    To16B5B0Ent *ents = file->entries;
    To16B5B0Ent *e;
    int vram = g_SaMenuVramBase;
    int i;

    sceGsSyncPath(0, 0);
    e = ents;
    for (i = 0; i < file->count; i++, e++) {
        g_SaMenuTextures[i].s.w = e->s.w;
        g_SaMenuTextures[i].s.h = e->s.h;
        g_SaMenuTextures[i].s.cbp = vram;
        sceGsSetDefLoadImage(image, vram, 1, 0, 0, 0, 0x10, 0x10);
        vram += 4;
        FlushCache(0);
        sceGsExecLoadImage(image, (u8 *)file + e->s.clutOff);
        sceGsSyncPath(0, 0);
    }
    e = ents;
    for (i = 0; i < file->count; i++, e++) {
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
        g_SaMenuTextures[i].s.psm = psm;
        g_SaMenuTextures[i].s.tbp = vram;
        w = e->s.w;
        h = e->s.h;
        sceGsSetDefLoadImage(image, vram, w / 64, psm, 0, 0, w, e->s.h);
        FlushCache(0);
        sceGsExecLoadImage(image, (u8 *)file + e->s.imgOff);
        sceGsSyncPath(0, 0);
        vram += (s32)(w * h * e->s.bpp) / 2048;
    }
    return vram;
}

/* Head of the file at g_SaMenuData; the offsets count from the head. */
typedef struct SaMenuHead {
    /* 0x00 */ s32 w00;
    /* 0x04 */ s32 listCount;
    /* 0x08 */ s32 listsOffset;      /* SaMenuList */
    /* 0x0C */ s32 shapeRectsOffset; /* struct ToSprRect */
    /* 0x10 */ s32 textsOffset;      /* s32, offsets of the texts */
    /* 0x14 */ s32 valuePairsOffset; /* s32 [2] */
} SaMenuHead;

void SetFileTables(void)
{
    SaMenuHead *hdr = (SaMenuHead *)g_SaMenuData;

    if (hdr != 0) {
        g_SaMenuLists = (SaMenuList *)((u8 *)hdr + hdr->listsOffset);
        g_SaMenuListCount = hdr->listCount;
        g_SaMenuShapeRects = (struct ToSprRect *)((u8 *)hdr + hdr->shapeRectsOffset);
        g_SaMenuTexts = (s32 *)((u8 *)hdr + hdr->textsOffset);
        g_SaMenuValuePairs = (s32 (*)[2])((u8 *)hdr + hdr->valuePairsOffset);
    }
}

void ResetRecords(void)
{
    int j;
    int n = g_SaMenuLists[g_SaMenuCurList].cnt;
    SaMenuRecord *p = (SaMenuRecord *)((u8 *)g_SaMenuData + g_SaMenuLists[g_SaMenuCurList].off);

    for (j = 0; j < n; j++, p++) {
        p->scrollDelay = p->startDelay;
        p->scrollFrames = p->startFrames;
        p->scrollX.w = 0;
        p->scrollY.w = 0;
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
        SaMenuRecord *p = (SaMenuRecord *)(g_SaMenuData + g_SaMenuLists[i].off);
        int n = g_SaMenuLists[i].cnt;
        int j;

        ResetRecords();
        for (j = 0; j < n; j++, p++) {
            if (p->flags & 1) {
                g_SaMenuCurRecord = p;
                g_SaMenuCurList = i;
                g_SaMenuCurRecordOffset = i - g_SaMenuData;
                if (p->pairCount != 0) {
                    s32 *q = g_SaMenuValuePairs[p->firstPair];
                    int k;

                    for (k = 0; k < p->pairCount; k++, q += 2) {
                        g_SaMenuValueSlots[q[0]].w = q[1];
                    }
                }
                return;
            }
        }
    }
}

void FindRecordAt(void)
{
    SaMenuRecord *target = (SaMenuRecord *)(g_SaMenuData + g_SaMenuCurRecordOffset);
    int i;

    g_SaMenuCurRecordOffset = 0;
    g_SaMenuShownList = 0;
    g_SaMenuCurRecord = 0;
    g_SaMenuCurList = 0;
    if (g_SaMenuLists == 0) {
        return;
    }
    for (i = 0; i < g_SaMenuListCount; i++) {
        SaMenuRecord *p = (SaMenuRecord *)(g_SaMenuData + g_SaMenuLists[i].off);
        int n = g_SaMenuLists[i].cnt;
        int j;

        ResetRecords();
        for (j = 0; j < n; j++, p++) {
            if (p == target) {
                g_SaMenuCurRecord = p;
                g_SaMenuCurList = i;
                g_SaMenuCurRecordOffset = i - g_SaMenuData;
                if (p->pairCount != 0) {
                    s32 *q = g_SaMenuValuePairs[p->firstPair];
                    int k;

                    for (k = 0; k < p->pairCount; k++, q += 2) {
                        g_SaMenuValueSlots[q[0]].w = q[1];
                    }
                }
                return;
            }
        }
    }
}

extern char g_HelpMemGetAssertMsg[];

sptr HelpMem_Get(int keep, int size)
{
    int max = TOMenuGetHelpWorkSize();
    sptr ret;

    if (keep == 0) {
        g_HelpMemUsed = 0;
    }
    size = ((size + 0x3F) / 64) * 64;
    ret = TOMenuGetHelpWorkAdrs() + g_HelpMemUsed;
    g_HelpMemUsed += size;
    if (g_HelpMemUsed >= max) {
        yiAssert(0, g_AssertErrPrefix, g_HelpMemGetAssertMsg, g_HelpMemUsed, max);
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
extern u8 *dvd_hdd_copy_system_cnf_buff;
extern s32 g_HddWallNextProgress;
extern s32 g_HddWallFrameIndex;
extern s32 g_HddProgressFrame;
void TOMenuClearControlPadBuff(void);
struct FtcHdr;
int sa_task_buff_size_get(int);
SaTaskGroup *sa_task_init2(int n, SaTaskGroup *grp, int owned);
void SetFileTables(void);
void hdd_ins_size_check(void);

void sa_menu_start(u32 mode)
{
    u32 flag;
    int size;

    flag = mode & 0x8000;
    mode &= 0xFF; /* without the flag, which files to load */
    TOMenuClearControlPadBuff();
    g_SaMenuPadTrg = 0;
    g_SaMenuPad = 0;
    g_SaMenuPadRep = 0;
    switch (mode) {
    default:
    case 0:
        _to_g_HddMenuEnterFunc.dataFile = 1;
        _to_g_HddMenuEnterFunc.textureFile = 2;
        _to_g_HddMenuEnterFunc.w30 = 3;
        _to_g_HddMenuEnterFunc.fn = g_SaMenuCondFuncTable;
        _to_g_HddMenuEnterFunc.setFuncs = g_SaMenuSetFuncTable;
        _to_g_HddMenuEnterFunc.actionFuncs = g_SaMenuActionFuncTable;
        break;
    case 1:
        _to_g_HddMenuEnterFunc.dataFile = 4;
        _to_g_HddMenuEnterFunc.textureFile = 5;
        _to_g_HddMenuEnterFunc.w30 = 6;
        _to_g_HddMenuEnterFunc.fn = g_SaMenuCondFuncTable;
        _to_g_HddMenuEnterFunc.setFuncs = g_SaMenuSetFuncTable;
        _to_g_HddMenuEnterFunc.actionFuncs = g_SaMenuActionFuncTable;
        break;
    case 2:
        _to_g_HddMenuEnterFunc.dataFile = 7;
        _to_g_HddMenuEnterFunc.textureFile = 8;
        _to_g_HddMenuEnterFunc.w30 = 9;
        _to_g_HddMenuEnterFunc.fn = g_SaMenuCondFuncTable;
        _to_g_HddMenuEnterFunc.setFuncs = g_SaMenuSetFuncTable;
        _to_g_HddMenuEnterFunc.actionFuncs = g_SaMenuActionFuncTable;
        break;
    case 3:
        _to_g_HddMenuEnterFunc.dataFile = 10;
        _to_g_HddMenuEnterFunc.textureFile = 11;
        _to_g_HddMenuEnterFunc.w30 = 12;
        _to_g_HddMenuEnterFunc.fn = g_SaMenuCondFuncTable;
        _to_g_HddMenuEnterFunc.setFuncs = g_SaMenuSetFuncTable;
        _to_g_HddMenuEnterFunc.actionFuncs = g_SaMenuActionFuncTable;
        break;
    case 4:
        _to_g_HddMenuEnterFunc.dataFile = 13;
        _to_g_HddMenuEnterFunc.textureFile = 14;
        _to_g_HddMenuEnterFunc.w30 = 0;
        _to_g_HddMenuEnterFunc.fn = g_SaMenuCondFuncTable;
        _to_g_HddMenuEnterFunc.setFuncs = g_SaMenuSetFuncTable;
        _to_g_HddMenuEnterFunc.actionFuncs = g_SaMenuActionFuncTable;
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
        _to_g_HddMenuEnterFunc.fileGroup = 0x30;
    } else {
        _to_g_HddMenuEnterFunc.fileGroup = 3;
    }
    g_CdSys.f10(_to_g_HddMenuEnterFunc.fileGroup);
    size = g_CdSys.f14(_to_g_HddMenuEnterFunc.textureFile);
    g_SaMenuTexBuf = HelpMem_Get(0, size);
    g_CdSys.readFile(_to_g_HddMenuEnterFunc.textureFile, (void *)g_SaMenuTexBuf, 0, 0);
    g_CdSys.f8(0);
    _to_g_HddMenuEnterFunc.textureHandle = g_SaMenuTextureHandle = SaMenu_loadSbinTextures(g_SaMenuTexBuf);
    HelpMem_Free(size);
    g_SaMenuTexBuf = 0;

    g_SaMenuFtcBuf = HelpMem_Get(1, g_CdSys.f14(0x12));
    g_CdSys.readFile(0x12, (void *)g_SaMenuFtcBuf, 0, 0);
    g_CdSys.f8(0);
    TOFTCTransfer((struct FtcHdr *)g_SaMenuFtcBuf);

    {
        SaTaskGroup *tsk = sa_task_init2(1, (SaTaskGroup *)HelpMem_Get(1, sa_task_buff_size_get(1)), 0);
        g_SaMenuTaskGroup = tsk;
        tsk->call.start(SaMenu_TaskLoop, 1, 0);
    }

    g_SaMenuValueSlots = (SaMenuValue *)HelpMem_Get(1, 0x400);
    memset(g_SaMenuValueSlots, 0, 0x400);
    g_MsgExpandBuf = (u8 *)HelpMem_Get(1, 0x4000);
    memset(g_MsgExpandBuf, 0, 0x4000);

    g_KernelSlotRecords = (KernelSlotRecord *)0;
    g_HddProgressPicData = 0;
    g_HddResourceData = 0;
    g_HddWallPicData = 0;
    g_HddResourceSize = 0;
    dvd_hdd_copy_system_cnf_buff = 0;
    g_HddSystemCnfSize = 0;
    if (mode == 4) {
        g_HddProgressFrame = -1;
        g_HddWallNextProgress = 0;
        g_HddWallFrameIndex = 0;
        size = ((int (*)(int))((sptr *)&g_CdSys)[5])(0xF);
        g_HddResourceSize = size;
        g_HddResourceData = (void *)HelpMem_Get(1, size);
        g_CdSys.readFile(0xF, g_HddResourceData, 0, 0);
        g_CdSys.f8(0);

        g_HddProgressPicData = (u8 *)HelpMem_Get(1, g_CdSys.f14(0x10));
        g_CdSys.readFile(0x10, g_HddProgressPicData, 0, 0);
        g_CdSys.f8(0);

        g_HddWallPicData = (u8 *)HelpMem_Get(1, g_CdSys.f14(0x11));
        g_CdSys.readFile(0x11, g_HddWallPicData, 0, 0);
        g_CdSys.f8(0);

        g_CdSys.f10(1);
        size = g_CdSys.f14(0xD);
        dvd_hdd_copy_system_cnf_buff = (u8 *)HelpMem_Get(1, size + 4);
        g_HddSystemCnfSize = size;
        dvd_hdd_copy_system_cnf_buff[0] = 0;
        g_CdSys.readFile(0xD, dvd_hdd_copy_system_cnf_buff, 0, 0);
        g_CdSys.f8(0);
        dvd_hdd_copy_system_cnf_buff[g_HddSystemCnfSize] = 0;
        g_CdSys.f10(_to_g_HddMenuEnterFunc.fileGroup);
    } else {
        g_KernelSlotRecords = (KernelSlotRecord *)HelpMem_Get(1, g_CdSys.f14(0));
        g_CdSys.readFile(0, g_KernelSlotRecords, 0, 0);
        g_CdSys.f8(0);
    }
    {
        sptr p = HelpMem_Get(1, g_CdSys.f14(_to_g_HddMenuEnterFunc.dataFile));
        int id = _to_g_HddMenuEnterFunc.dataFile;
        g_SaMenuData = p;
        g_CdSys.readFile(id, (void *)p, 0, 0);
    }
    g_CdSys.f8(0);
    g_HelpPictureBuf = (u8 *)HelpMem_Get(1, 0x42000);
    SetFileTables();
    if (mode == 4) {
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

typedef union ToGifQword {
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

typedef struct ToSprRect {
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

void menu_list_drawShape(u8 *pkt, SaMenuRecord *ent, int x, int y)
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
    if (ent->indexSlot >= 0) {
        ofs = g_SaMenuValueSlots[ent->indexSlot].w;
    }
    r = g_SaMenuShapeRects;
    r += ent->index;
    r += ofs;
    t = (ToSprTex *)&g_SaMenuTextures[r->tex];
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

    tbp = g_SaMenuTextures[r->tex].s.tbp;
    cbp = g_SaMenuTextures[r->tex].s.cbp;
    sw = ent->w;
    sh = ent->h;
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
        u64 alpha = 0x44;
        u64 alphaReg = 0x42;
        u64 test = 0x5001D;
        u64 testReg = 0x47;
        u64 pabeReg = 0x49;
        u64 tex1Reg = 0x14;
        u64 spriteTag = 0x60AB400000008001UL;
        u64 spriteRegs = 0x413413;
        SET_AD(&p[4], alpha, alphaReg);
        SET_AD(&p[5], test, testReg);
        SET_AD(&p[6], 0, pabeReg);
        SET_AD(&p[7], 0, tex1Reg);
        SET_AD(&p[8], spriteTag, spriteRegs);
    }
    p[0].w.w0 = 0x1000000E;

    x += 0x700;
    y += 0x730;

    {
        u32 z = 0xFFFFFF;
        p[9].w.w0 = 8;
        p[9].w.w1 = 8;
        {
            ToGifQword *_q = &p[9];
            _q->w.w2 = 0x3F800000;
            _q->w.w3 = 0;
        }
        SET_W4(&p[10], 0x80, 0x80, 0x80, 0x80);
        SET_W4(&p[11], x << 4, y << 4, z, 0);
        p[12].w.w0 = (w << 4) + 8;
        p[12].w.w1 = (h << 4) + 8;
        {
            ToGifQword *_q = &p[12];
            _q->w.w2 = 0x3F800000;
            _q->w.w3 = 0;
        }
        SET_W4(&p[13], 0x80, 0x80, 0x80, 0x80);
        SET_W4(&p[14], (x + w) << 4, (y + h) << 4, z, 0);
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

/* Slot record accessors: MsGetSaveCommand(chr, id) flag tests (ids 0x30xx) and KernelSlotRecord field getters (g_KernelSlotRecords[i]). */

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
    return (((s8 *)MsGetSaveEventFlag())[arg0 / 8] >> (arg0 & 7)) & 1;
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
    if (g_SaMenuMoveAllowed != 0 && ((g_SaMenuPadTrg | g_SaMenuPadRep) & 0xF000)) {
        return 1;
    }
    return 0;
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
