/* tu_336 0x2d25c8-0x2d3d68: low; ~Tk (config/tu_map.tsv) */
/* controllers: TkUpdateScanControler reads the pads through libpad, TkScanControler appends a sample to the history */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/op_sif_ext.h"

void TkSetPadButtonMap(s32 a, s32 b, s32 c, s32 d) {
    g_TkPadButtonMap[a][b][c] = d;
}

int TkFindPadButton(int a, int b, int c) {
    u8 target = g_TkPadButtonBitTable[c];
    int i;

    for (i = 0; i < 16; i++) {
        if (g_TkPadButtonMap[a][b][i] == target) {
            return i;
        }
    }
    return -1;
}

int TkGetControlerBindAnalogIndex(int a, int b, int c) {
    int v;
    int i;
    s8 *p;

    if (c < 4) {
        return c;
    }
    if (c >= 12) {
        return c;
    }
    c -= 4;
    v = TkFindPadButton(a, b, c);
    if (v < 0) {
        func_002EF240(g_TkPadIllegalControllerFmt, c);
        return 0;
    }
    for (i = 0, p = g_TkPadButtonBitTable; ; i++) {
        if (v == *p++) {
            return i + 4;
        }
    }
}

int TkGetControlerBind(s32 a, s32 b, int maskArg) {
    u16 mask = maskArg;
    u8 *map = g_TkPadButtonMap[a][b];
    u16 v = 0;
    s32 i;

    for (i = 0; i < 16; i++) {
        if ((mask >> i) & 1) {
            v |= 1 << map[i];
        }
    }
    return v;
}

TkControlerHist *Pad_GetFrame(s32 a, s32 b, s32 c) {
    TkControler *p = &g_TkControlerPads[a][b];

    return &p->ring[(p->head + c) & 3];
}

void TkSetControlerPadActuatorMode(s32 a, s32 b, s32 v) {
    TkControler *p = &g_TkControlerPads[a][b];

    p->actuatorMode = v;
}

u8 TkGetControlerActuatorMode(s32 a, s32 b) {
    TkControler *p = &g_TkControlerPads[a][b];

    return p->actuatorMode;
}

s32 TkGetControlerActuatorCount(s32 a, s32 b) {
    TkControler *p = &g_TkControlerPads[a][b];
    s32 v = 0;
    if (p->state == 5) {
        v = p->actShift[0] != 8;
        if (p->actShift[1] != 8) {
            v++;
        }
    }
    return v;
}

void Pad_SetActuatorFE(s32 a, s32 b, s32 v) {
    TkControler *p = &g_TkControlerPads[a][b];

    p->actuator[0] = v;
}

void Pad_SetActuatorFF(s32 a, s32 b, s32 v) {
    TkControler *p = &g_TkControlerPads[a][b];

    p->actuator[1] = v;
}

u8 TkGetControlerId(s32 a, s32 b) {
    TkControler *p = &g_TkControlerPads[a][b];

    return p->id;
}

u8 TkGetControlerPress(s32 a, s32 b) {
    TkControler *p = &g_TkControlerPads[a][b];

    return p->press;
}

u8 TkGetControlerIdHist(s32 a, s32 b, s32 c) {
    return Pad_GetFrame(a, b, c)->id;
}

u8 TkGetControlerPressHist(s32 a, s32 b, s32 c) {
    return Pad_GetFrame(a, b, c)->press;
}

int TkGetControlerHist(s32 a, s32 b, s32 c) {
    return Pad_GetFrame(a, b, c)->held;
}

void TkClearControlerHist(int a, int b, int c)
{
    TkControlerHist *sample = Pad_GetFrame(a, b, c);

    sample->held = 0;
    sample->trig = 0;
    sample->rept = 0;
    sample->rept2 = 0;
}

u16 TkGetControlerReptHist(s32 a, s32 b, s32 c) {
    return Pad_GetFrame(a, b, c)->rept;
}

u16 TkGetControlerRept2Hist(s32 a, s32 b, s32 c) {
    return Pad_GetFrame(a, b, c)->rept2;
}

u16 TkGetControlerTrigHist(s32 a, s32 b, s32 c) {
    return Pad_GetFrame(a, b, c)->trig;
}

u16 TkGetControlerTrigRHist(s32 a, s32 b, s32 c) {
    return Pad_GetFrame(a, b, c)->trigR;
}

u8 TkGetControlerAnalogHist(s32 a, s32 b, s32 idx, s32 c) {
    return Pad_GetFrame(a, b, c)->analog[idx];
}

u8 TkGetControlerAnalog(s32 a, s32 b, s32 idx) {
    TkControler *p = &g_TkControlerPads[a][b];

    return p->analog[idx];
}

void Pad_ResetAnalogAt0C(TkControlerHist *e) {
    s32 i;

    for (i = 0; i < 4; i++) {
        e->analog[i] = 0x80;
    }
    for (i = 4; i < 12; i++) {
        e->analog[i] = 0;
    }
    for (; i < 16; i++) {
        e->analog[i] = 0x80;
    }
}

void Pad_ResetAnalog(TkControler *p) {
    s32 i;

    for (i = 0; i < 4; i++) {
        p->analog[i] = 0x80;
    }
    for (i = 4; i < 12; i++) {
        p->analog[i] = 0;
    }
    for (; i < 16; i++) {
        p->analog[i] = 0x80;
    }
}

void Pad_ResetWork(TkControlerHist *e) {
    e->id = 0xFF;
    e->held = 0;
    e->trig = 0;
    e->trigR = 0;
    e->rept = 0;
    e->rept2 = 0;
    Pad_ResetAnalogAt0C(e);
}

void Pad_ResetMode(TkControler *p) {
    p->actShift[0] = 8;
    p->actShift[1] = 8;
}

void op_slot_bytes_reset(TkControler *p) {
    s32 i;

    p->actuator[0] = 0;
    p->actuator[1] = 0;
    p->actShift[0] = 8;
    p->actShift[1] = 8;
    for (i = 0; i < 6; i++) {
        p->actAlign[i] = 0xFF;
        p->actDirect[i] = 0;
    }
}

void Pad_ResetSlots(TkControler *p) {
    TkControlerHist *e = p->ring;
    s32 i;

    for (i = 0; i < 4; i++) {
        Pad_ResetWork(e);
        e->buttons = 0;
        e->buttonsStick = 0;
        e++;
    }
}

/* button masks scanned by Pad_RepeatButtons */
extern u16 g_PadRepeatMasks[4];

s32 Pad_RepeatButtons(TkControler *arg0, TkControlerHist *entry, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_5;
    s32 temp_3_2;
    s32 var_10;
    s32 var_12;
    u16 *var_11;
    u16 *var_8;
    u32 temp_3;
    s32 var_9;
    s32 diff;
    /* DEBT(REG): Form the repeat counter address from v1. */
    register u8 *base __asm__("$3");
    u16 *end;

    var_11 = g_PadRepeatMasks;
    base = (u8 *)arg0->repCnt;
    end = &var_11[4];
    var_8 = (u16 *)((arg4 * 8) + (sptr)base);
    arg2 &= 0xFFFF;
    arg3 &= 0xFFFF;
    var_12 = 0;
    do {
        temp_3 = *var_11;
        var_10 = 0;
        var_9 = *var_8;
        temp_3_2 = arg3 & temp_3;
        temp_5 = arg2 & temp_3;
        diff = temp_3_2 & (temp_3_2 ^ temp_5);
        if (temp_5 != 0) {
            if (temp_5 == temp_3_2) {
                var_9 -= 1;
                if (var_9 <= 0) {
                    var_10 = temp_5;
                    var_9 = arg0->repRate;
                }
            } else {
                var_10 = temp_5;
                /* DEBT(ORDER): Keep the repeat result separate from the current button mask. */
                __asm__("" : "+r"(var_10));
                var_9 = arg0->repDelay;
                if (diff) {
                    var_10 = 0;
                }
            }
        }
        {
            s32 or_v0 = var_12 | var_10;
            var_12 = or_v0 & 0xFFFF;
        }
        *var_8 = var_9;
        var_11++;
        var_8++;
    } while ((sptr)var_11 < (sptr)end);
    return var_12;
}

void Pad_UpdateAnalog(TkControler *p, u8 *buf, u16 buttons)
{
    u8 *src = buf + 4;
    s32 rem = buf[1];
    u32 type = (u32)rem >> 4;
    s32 i;
    u8 *dpad;

    rem &= 0xF;
    rem <<= 1;
    rem -= 2;
    if (rem == 0) {
        rem = -1;
    }
    Pad_ResetAnalog(p);
    if (type != 5 && type != 7) {
        return;
    }
    for (i = 0; rem > 0 && i < 4; i++) {
        p->analog[i] = *src++;
        rem--;
    }
    dpad = src;
    src += 4;
    if (rem > 0) {
        for (i = 0; rem > 0 && i < 8; i++, src++) {
            if ((buttons >> (u8)g_TkPadButtonBitTable[i]) & 1) {
                p->analog[i + 4] = *src;
            }
            rem--;
        }
    } else {
        for (i = 0; i < 8; i++) {
            if ((buttons >> (u8)g_TkPadButtonBitTable[i]) & 1) {
                p->analog[i + 4] = 0x3F;
            }
        }
    }
    if (rem > 0) {
        if (buttons & 0x2000) {
            int v = dpad[0];
            p->analog[12] = (v >> 1) - 0x80;
        }
        if (buttons & 0x8000) {
            int v = dpad[1];
            p->analog[12] = 0x7F - (v >> 1);
        }
        if (buttons & 0x1000) {
            int v = dpad[2];
            p->analog[13] = 0x7F - (v >> 1);
        }
        if (buttons & 0x4000) {
            int v = dpad[3];
            p->analog[13] = (v >> 1) - 0x80;
        }
    } else {
        if (buttons & 0x2000) {
            p->analog[12] = 0xBF;
        }
        if (buttons & 0x8000) {
            p->analog[12] = 0x40;
        }
        if (buttons & 0x1000) {
            p->analog[13] = 0x40;
        }
        if (buttons & 0x4000) {
            p->analog[13] = 0xBF;
        }
    }
    if (p->analog[2] < 0x20) {
        p->buttonsStick = (p->buttonsStick | 0x8000) & 0xDFFF;
    } else if (p->analog[2] >= 0xE1) {
        p->buttonsStick = (p->buttonsStick | 0x2000) & 0x7FFF;
    }
    if (p->analog[3] >= 0xE1) {
        p->buttonsStick = (p->buttonsStick | 0x4000) & 0xEFFF;
    } else if (p->analog[3] < 0x20) {
        p->buttonsStick = (p->buttonsStick | 0x1000) & 0xBFFF;
    }
}

static inline TkControlerHist *_tk_pad_ring(TkControler *p, u8 idx)
{
    return &p->ring[idx & 3];
}

void Pad_UpdateFrame(s32 port, s32 slot, u8 *buf)
{
    TkControler *p = &g_TkControlerPads[port][slot];
    u8 old_head = p->head;
    TkControlerHist *prev;
    TkControlerHist *cur;
    u16 b0;
    u16 b1;
    u8 st0;
    u8 st1;

    st0 = p->id;
    st1 = p->result;
    b0 = p->buttons;
    p->head = (old_head + 1) & 3;
    b1 = p->buttonsStick;
    prev = _tk_pad_ring(p, old_head);
    cur = _tk_pad_ring(p, p->head);
    cur->id = st0;
    cur->press = p->press;
    switch (st1) {
    case 0:
        break;
    case 1:
        {
            u16 p_w2;
            u16 p_w1E;
            s32 i;
            cur->buttons = b0;
            cur->held = b0;
            cur->buttonsStick = b1;
            p_w2 = prev->buttons;
            p_w1E = prev->buttonsStick;
            cur->trig = b0 & (p_w2 ^ b0);
            cur->trigR = p_w2 & (p_w2 ^ b0);
            for (i = 0; i < 16; i++) {
                cur->analog[i] = p->analog[i];
            }
            cur->rept = Pad_RepeatButtons(p, cur, b0, p_w2, 0);
            cur->rept2 = Pad_RepeatButtons(p, cur, b1, p_w1E, 1);
        }
        break;
    case 2:
        *cur = *prev;
        cur->trig = 0;
        cur->trigR = 0;
        cur->rept = 0;
        cur->rept2 = 0;
        break;
    }
    if (p->enabled == 0) {
        Pad_ResetWork(cur);
    }
}

int scePadInfoPressMode(int, int);
int scePadEnterPressMode(int, int);

int Pad_CheckPressMode(int port, int slot, int state, u8 *info)
{
    TkControler *p = &g_TkControlerPads[port][slot];

    if (scePadInfoPressMode(port, slot) == 1) {
        if ((info[1] & 0xF) != 9) {
            if (scePadEnterPressMode(port, slot) != 0) {
                state = 7;
            }
        }
    } else {
        p->press = 0;
    }
    return state;
}

int Pad_ActuatorIds(int port, int slot)
{
    int a;
    int b;
    int n;
    int i;
    int m;
    int j;
    int id;
    int r;

    r = scePadInfoAct(port, slot, -1, 0);
    a = 0xFF;
    b = 0xFF;
    if (r != 0) {
        n = scePadInfoComb(port, slot, -1, 0);
        for (i = 0; i < n; i++) {
            m = scePadInfoComb(port, slot, i, -1);
            a = 0xFF;
            b = 0xFF;
            for (j = 0; j < m; j++) {
                id = scePadInfoComb(port, slot, i, j);
                r = scePadInfoAct(port, slot, id, 2);
                if (r == 1) {
                    a = id;
                }
                if (r == 2) {
                    b = id;
                }
            }
            if ((a | b) != 0xFF) {
                break;
            }
        }
    }
    return a | (b << 8);
}

void TkUpdateControlerActuator(TkControler *o) {
    s32 r0, r1;

    if (o->actuatorMode) {
        r0 = o->actuator[0];
        r1 = o->actuator[1];
        r0 >>= o->actShift[0];
        r1 >>= o->actShift[1];
    } else {
        r0 = 0;
        r1 = 0;
    }
    o->actDirect[0] = r0;
    o->actDirect[1] = r1;
}

int TkPadInfoAct(int a, int b, int c)
{
    if (c == 0xFF) {
        return 0;
    }
    return scePadInfoAct(a, b, c, 3) == 0 ? 1 : 8;
}

void Pad_SetActuatorPair(TkControler *a, u8 b, u8 c) {
    a->actAlign[0] = b;
    a->actAlign[1] = c;
    a->actDirect[0] = 0;
    a->actDirect[1] = 0;
}

void Pad_ReadCurrDevice(s32 a0, s32 a1, TkControler *a2, u8 *a3)
{
    u16 s0 = ~((a3[2] << 8) | a3[3]);
    s32 type;
    s32 len;
    s32 i;
    u16 old;

    if ((s0 & 0xA000) == 0xA000) {
        s0 &= 0x5FFF;
    }
    if ((s0 & 0x5000) == 0x5000) {
        s0 &= 0xAFFF;
    }
    len = a3[1];
    type = (u32)len >> 4;
    len &= 0xF;
    len <<= 1;
    switch (type) {
    case 6:
        s0 = 0;
        for (i = 3; i < len; i++) {
            a3[i] = 0x80;
        }
        a3[1] = 0x42;
        break;
    case 2:
        a3[1] = 0x22;
        break;
    }
    if (TkGetSavedLang() != 0 && a0 == 0 && a1 == 0) {
        old = s0;
        s0 &= 0xFF9F;
        if (old & 0x40) {
            s0 |= 0x20;
        }
        if (old & 0x20) {
            s0 |= 0x40;
        }
    }
    a2->buttons = s0;
    a2->buttonsStick = s0;
}

int scePadRead(int port, int slot, void *buf); /* scePadRead (libpad.c) */

void Pad_ReadAndUpdate(s32 port, s32 slot, u8 *buf)
{
    TkControler *p = &g_TkControlerPads[port][slot];

    scePadRead(port, slot, buf);
    Pad_ReadCurrDevice(port, slot, p, buf);
    Pad_UpdateAnalog(p, buf, p->buttons);
}

int scePadGetState(int, int);
int scePadGetReqState(int, int);
int scePadInfoMode(int, int, int, int);
int scePadSetMainMode(int, int, int, int);
int Pad_ActuatorIds(int, int);
int scePadSetActAlign(int, int, void *);
int scePadSetActDirect(int, int, void *);

void Pad_ScanPort(s32 port, s32 slot, u8 *buf)
{
    TkControler *p = &g_TkControlerPads[port][slot];
    s32 ret = 0;
    s32 st;
    s32 r;

    r = scePadGetState(port, slot);
    st = p->state;
    switch (r) {
    case 0:
        st = 1;
        op_slot_bytes_reset(p);
        Pad_ResetSlots(p);
        p->press = 0;
        break;
    case 7:
        ret = 2;
        break;
    case 2:
    case 6:
        Pad_ReadAndUpdate(port, slot, buf);
        if (st == 6 && scePadGetReqState(port, slot) == 1) {
            st = 1;
            break;
        }
        if (st == 7) {
            s32 r = scePadGetReqState(port, slot);
            if (r == 1) {
                st = Pad_CheckPressMode(port, slot, 3, buf);
                break;
            }
            if (r == 0) {
                p->press = 1;
                st = 3;
            }
        }
        if (st == 4) {
            st = 5;
        }
        switch (st) {
        case 2:
            if (scePadInfoMode(port, slot, 4, -1) != 0) {
                st = scePadSetMainMode(port, slot, 1, 3) ? 6 : 1;
            } else {
                st = 5;
            }
            break;
        case 6:
            p->press = 0;
            st = Pad_CheckPressMode(port, slot, 3, buf);
            break;
        case 1:
            p->press = 0;
            if (p->infoWait == 0) {
                p->infoWait++;
            } else {
                s32 m = scePadInfoMode(port, slot, 1, 0);
                if (m != 0) {
                    u16 m2 = scePadInfoMode(port, slot, 2, 0);
                    if (m2 != 0) {
                        m = m2;
                    }
                    switch (m) {
                    case 7:
                        st = 6;
                        break;
                    case 4:
                        st = 2;
                        break;
                    default:
                        st = 5;
                        break;
                    }
                }
            }
            break;
        case 3: {
            u32 lo = Pad_ActuatorIds(port, slot);
            u32 hi = (lo >> 8) & 0xFF;

            lo &= 0xFF;
            Pad_SetActuatorPair(p, lo, hi);
            hi = TkPadInfoAct(port, slot, hi);
            lo = TkPadInfoAct(port, slot, lo);
            p->actShift[1] = 8 - hi;
            p->actShift[0] = 8 - lo;
            if ((hi | lo) == 0) {
                st = 5;
            } else {
                scePadSetActAlign(port, slot, p->actAlign);
                st = 4;
            }
            break;
        }
        }
        if (st == 5) {
            st = Pad_CheckPressMode(port, slot, 5, buf);
            if (st == 5) {
                ret = 2;
                TkUpdateControlerActuator(p);
                scePadSetActDirect(port, slot, p->actDirect);
                if (*(s8 *)buf == 0) {
                    ret = 1;
                }
            } else {
                p->press = 0;
            }
        }
        break;
    case 1:
    case 3:
    case 4:
    case 5:
    default:
        break;
    }
    p->state = st;
    if (ret == 1) {
        p->id = buf[1] >> 4;
    } else if (ret != 2) {
        p->id = 0xFF;
    }
    p->result = ret;
}

void TkUpdateScanControler(void) {
    s32 mask;
    s32 i, j;

    for (i = 0; i < 2; i++) {
        mask = g_TkControlerOpenMask[i];
        for (j = 0; j < 1; j++) {
            if ((mask >> j) & 1) {
                Pad_ScanPort(i, j, g_TkPadInfo[i][j]);
            }
        }
    }
}

void TkScanControler(void) {
    s32 mask;
    s32 i, j;

    for (i = 0; i < 2; i++) {
        mask = g_TkControlerOpenMask[i];
        for (j = 0; j < 1; j++) {
            if ((mask >> j) & 1) {
                Pad_UpdateFrame(i, j, g_TkPadInfo[i][j]);
            }
        }
    }
}

void TkOpenControler(s32 port, s32 slot) {
    s32 r;

    if ((g_TkControlerOpenMask[port] >> slot) & 1) {
        return;
    }
    while ((r = scePadPortOpen(port, slot, &g_TkPadBuffers[port][slot])) != 1) {
        TkSyncV(0);
    }
    g_TkControlerOpenMask[port] |= r << slot;
}

void Pad_PortClose(s32 a, s32 b) {
    s32 var_16;
    s32 var_17;

    if (a < 0) {
        var_17 = 0;
        do {
            var_16 = 0;
            do {
                Pad_PortClose(var_17, var_16);
                var_16 += 1;
            } while (var_16 <= 0);
            var_17 += 1;
        } while (var_17 < 2);
    }
    if (((s32) g_TkControlerOpenMask[a] >> b) & 1) {
        scePadPortClose(a, b);
        g_TkControlerOpenMask[a] &= ~(1 << b);
    }
}

void TkInitControlerWork(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        g_TkControlerOpenMask[i] = 0;
    }
}

void Pad_ClearAnalogWork(s32 port, s32 slot)
{
    TkControler *p = &g_TkControlerPads[port][slot];
    s32 i, j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            p->repCnt[i][j] = 0;
        }
    }
}

void Pad_InitWork(s32 port, s32 slot)
{
    TkControler *p = &g_TkControlerPads[port][slot];
    s32 i;

    p->state = p->enabled = 1;
    p->actuatorMode = 0;
    p->repDelay = 0xC;
    p->repRate = 5;
    Pad_ResetMode(p);
    op_slot_bytes_reset(p);
    Pad_ResetSlots(p);
    Pad_ClearAnalogWork(port, slot);
    p->head = 0;
    p->infoWait = 0;
    for (i = 0; i < 0x10; i++) {
        TkSetPadButtonMap(port, slot, i, i);
    }
}

void Pad_InitWorks(void) {
    s32 i, j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 1; j++) {
            Pad_InitWork(i, j);
        }
    }
}
