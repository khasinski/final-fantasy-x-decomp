/* tu_336 0x2d25c8-0x2d3d68: low; ~Tk (config/tu_map.tsv) */
/* Controller input for two ports. At every vertical blank TkUpdateScanControler reads the pads through libpad and
 * handles pad mode, pressure buttons and vibration motors. TkScanControler, called by Sg_SyncVCallback, then adds a
 * sample to a history of four: held, pressed, released and repeated buttons and the stick values. Menus, event
 * scripts, battle and movies read that history. Also holds the button assignment. */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/op_pad.h"
#include "ffx/op_packed_resource.h"
#include "ffx/op_sif_ext.h"

/* libpad: scePadGetState, scePadGetReqState, controller types and query terms */
enum {
    PAD_STATE_DISCONNECTED, PAD_STATE_FIND_PAD, PAD_STATE_FIND_CTP1,
    PAD_STATE_EXEC_CMD = 5, PAD_STATE_STABLE, PAD_STATE_ERROR
};
enum { PAD_REQ_COMPLETE, PAD_REQ_FAILED, PAD_REQ_BUSY };
enum { PAD_ID_STANDARD = 4, PAD_ID_JOYSTICK = 5, PAD_ID_DUALSHOCK = 7 };
enum { PAD_MODE_CUR_ID = 1, PAD_MODE_CUR_EX_ID, PAD_MODE_CUR_EX_OFFS, PAD_MODE_ID_TABLE };
enum { PAD_ACT_FUNC = 1, PAD_ACT_SUB_FUNC, PAD_ACT_SIZE };
enum { PAD_NO_ACTUATOR = 0xFF };

/* TkControler.state */
enum {
    TK_PAD_WAIT_INFO = 1,   /* ask for the type of the controller */
    TK_PAD_SET_ANALOG,      /* switch a DualShock to analog mode */
    TK_PAD_SET_ACTUATORS,   /* assign the motors */
    TK_PAD_ALIGNED,         /* the assignment was sent */
    TK_PAD_READY,
    TK_PAD_MODE_REQUESTED,  /* wait until the mode has changed */
    TK_PAD_PRESS_REQUESTED  /* wait until the buttons report pressure */
};

/* TkControler.result */
enum { TK_PAD_NO_DATA, TK_PAD_NEW_DATA, TK_PAD_KEEP_LAST };

/* TkControler.actShift for a motor that the controller does not have */
enum { TK_ACT_NONE = 8 };

/* Entries of the analog arrays */
enum { PAD_STICKS = 0, PAD_PRESSURES = 4, PAD_AXIS_X = 12, PAD_AXIS_Y = 13, PAD_ANALOG_COUNT = 16 };
enum { PAD_ANALOG_CENTER = 0x80, STICK_LOW = 0x20, STICK_HIGH = 0xE0 };

void TkSetPadButtonMap(s32 port, s32 slot, s32 button, s32 action) {
    g_TkPadButtonMap[port][slot][button] = action;
}

int TkFindPadButton(int port, int slot, int pressure) {
    u8 target = g_TkPadButtonBitTable[pressure];
    int i;

    for (i = 0; i < 16; i++) {
        if (g_TkPadButtonMap[port][slot][i] == target) {
            return i;
        }
    }
    return -1;
}

/* Analog entry of a button after the reassignment. Sticks and axes are not reassigned. */
int TkGetControlerBindAnalogIndex(int port, int slot, int index) {
    int bit;
    int i;
    s8 *p;

    if (index < PAD_PRESSURES) {
        return index;
    }
    if (index >= PAD_AXIS_X) {
        return index;
    }
    index -= PAD_PRESSURES;
    bit = TkFindPadButton(port, slot, index);
    if (bit < 0) {
        printf(g_TkPadIllegalControllerFmt, index);
        return 0;
    }
    for (i = 0, p = g_TkPadButtonBitTable; ; i++) {
        if (bit == *p++) {
            return i + PAD_PRESSURES;
        }
    }
}

int TkGetControlerBind(s32 port, s32 slot, int maskArg) {
    u16 mask = maskArg;
    u8 *map = g_TkPadButtonMap[port][slot];
    u16 v = 0;
    s32 i;

    for (i = 0; i < 16; i++) {
        if ((mask >> i) & 1) {
            v |= 1 << map[i];
        }
    }
    return v;
}

/* age 0 is the newest sample, -1 the one before */
TkControlerHist *Pad_GetFrame(s32 port, s32 slot, s32 age) {
    TkControler *p = &g_TkControlerPads[port][slot];

    return &p->ring[(p->head + age) & 3];
}

void TkSetControlerPadActuatorMode(s32 port, s32 slot, s32 v) {
    TkControler *p = &g_TkControlerPads[port][slot];

    p->actuatorMode = v;
}

u8 TkGetControlerActuatorMode(s32 port, s32 slot) {
    TkControler *p = &g_TkControlerPads[port][slot];

    return p->actuatorMode;
}

s32 TkGetControlerActuatorCount(s32 port, s32 slot) {
    TkControler *p = &g_TkControlerPads[port][slot];
    s32 v = 0;
    if (p->state == TK_PAD_READY) {
        v = p->actShift[0] != TK_ACT_NONE;
        if (p->actShift[1] != TK_ACT_NONE) {
            v++;
        }
    }
    return v;
}

void Pad_SetActuatorFE(s32 port, s32 slot, s32 v) {
    TkControler *p = &g_TkControlerPads[port][slot];

    p->actuator[0] = v;
}

void Pad_SetActuatorFF(s32 port, s32 slot, s32 v) {
    TkControler *p = &g_TkControlerPads[port][slot];

    p->actuator[1] = v;
}

u8 TkGetControlerId(s32 port, s32 slot) {
    TkControler *p = &g_TkControlerPads[port][slot];

    return p->id;
}

u8 TkGetControlerPress(s32 port, s32 slot) {
    TkControler *p = &g_TkControlerPads[port][slot];

    return p->press;
}

u8 TkGetControlerIdHist(s32 port, s32 slot, s32 age) {
    return Pad_GetFrame(port, slot, age)->id;
}

u8 TkGetControlerPressHist(s32 port, s32 slot, s32 age) {
    return Pad_GetFrame(port, slot, age)->press;
}

int TkGetControlerHist(s32 port, s32 slot, s32 age) {
    return Pad_GetFrame(port, slot, age)->held;
}

void TkClearControlerHist(int port, int slot, int age)
{
    TkControlerHist *sample = Pad_GetFrame(port, slot, age);

    sample->held = 0;
    sample->trig = 0;
    sample->rept = 0;
#ifndef FFX_TARGET_JP
    sample->rept2 = 0;
#endif
}

u16 TkGetControlerReptHist(s32 port, s32 slot, s32 age) {
    return Pad_GetFrame(port, slot, age)->rept;
}

#ifndef FFX_TARGET_JP
u16 TkGetControlerRept2Hist(s32 port, s32 slot, s32 age) {
    return Pad_GetFrame(port, slot, age)->rept2;
}

#endif
u16 TkGetControlerTrigHist(s32 port, s32 slot, s32 age) {
    return Pad_GetFrame(port, slot, age)->trig;
}

u16 TkGetControlerTrigRHist(s32 port, s32 slot, s32 age) {
    return Pad_GetFrame(port, slot, age)->trigR;
}

u8 TkGetControlerAnalogHist(s32 port, s32 slot, s32 idx, s32 age) {
    return Pad_GetFrame(port, slot, age)->analog[idx];
}

u8 TkGetControlerAnalog(s32 port, s32 slot, s32 idx) {
    TkControler *p = &g_TkControlerPads[port][slot];

    return p->analog[idx];
}

void Pad_ResetAnalogAt0C(TkControlerHist *e) {
    s32 i;

    for (i = 0; i < PAD_PRESSURES; i++) {
        e->analog[i] = PAD_ANALOG_CENTER;
    }
    for (i = PAD_PRESSURES; i < PAD_AXIS_X; i++) {
        e->analog[i] = 0;
    }
    for (; i < PAD_ANALOG_COUNT; i++) {
        e->analog[i] = PAD_ANALOG_CENTER;
    }
}

void Pad_ResetAnalog(TkControler *p) {
    s32 i;

    for (i = 0; i < PAD_PRESSURES; i++) {
        p->analog[i] = PAD_ANALOG_CENTER;
    }
    for (i = PAD_PRESSURES; i < PAD_AXIS_X; i++) {
        p->analog[i] = 0;
    }
    for (; i < PAD_ANALOG_COUNT; i++) {
        p->analog[i] = PAD_ANALOG_CENTER;
    }
}

void Pad_ResetWork(TkControlerHist *e) {
    e->id = 0xFF;
    e->held = 0;
    e->trig = 0;
    e->trigR = 0;
    e->rept = 0;
#ifndef FFX_TARGET_JP
    e->rept2 = 0;
#endif
    Pad_ResetAnalogAt0C(e);
}

void Pad_ResetMode(TkControler *p) {
    p->actShift[0] = TK_ACT_NONE;
    p->actShift[1] = TK_ACT_NONE;
}

void op_slot_bytes_reset(TkControler *p) {
    s32 i;

    p->actuator[0] = 0;
    p->actuator[1] = 0;
    p->actShift[0] = TK_ACT_NONE;
    p->actShift[1] = TK_ACT_NONE;
    for (i = 0; i < 6; i++) {
        p->actAlign[i] = PAD_NO_ACTUATOR;
        p->actDirect[i] = 0;
    }
}

void Pad_ResetSlots(TkControler *p) {
    TkControlerHist *e = p->ring;
#ifdef FFX_TARGET_JP
    TkControlerHist *end = e + 4;

    do {
        Pad_ResetWork(e);
        e->buttons = 0;
        e++;
    } while ((sptr)e < (sptr)end);
#else
    s32 i;

    for (i = 0; i < 4; i++) {
        Pad_ResetWork(e);
        e->buttons = 0;
        e->buttonsStick = 0;
        e++;
    }
#endif
}

/* button masks scanned by Pad_RepeatButtons */
extern u16 g_PadRepeatMasks[4];

#ifdef FFX_TARGET_JP
void Pad_RepeatButtons(TkControler *p, TkControlerHist *entry, u16 now, u16 old)
#else
u16 Pad_RepeatButtons(TkControler *p, TkControlerHist *entry, u16 now, u16 old, s32 kind)
#endif
{
    u16 ret = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        u16 mask = g_PadRepeatMasks[i];
        s32 o = old & mask;
        s32 b = now & mask;
        s32 rel = o & (o ^ b);
        s32 hit = 0;
#ifdef FFX_TARGET_JP
        s32 cnt = p->repCnt[i];
#else
        s32 cnt = p->repCnt[kind][i];
#endif
        long all; /* wider than 32 bits: retail keeps the `andi 0xffff` when it goes into ret, with an int the compiler drops it */

        if (b != 0) {
            if (b == o) {
                if (--cnt <= 0) {
                    hit = b;
                    cnt = p->repRate;
                }
            } else {
                if (rel == 0) {
                    hit = b;
                }
                cnt = p->repDelay;
            }
        }
        all = hit | ret;
        ret = all;
#ifdef FFX_TARGET_JP
        p->repCnt[i] = cnt;
#else
        p->repCnt[kind][i] = cnt;
#endif
    }
#ifdef FFX_TARGET_JP
    entry->rept = ret;
#else
    return ret;
#endif
}

/* Sticks and pressures of one report. Controllers without pressure give fixed values for pressed buttons. */
void Pad_UpdateAnalog(TkControler *p, u8 *buf, u16 buttons)
{
    u8 *src = buf + 4;
    s32 rem = buf[1];
    u32 type = (u32)rem >> 4;
    s32 i;
    u8 *dpad;

    /* The low nibble counts halfwords, the first one holds the buttons. */
    rem &= 0xF;
    rem <<= 1;
    rem -= 2;
    if (rem == 0) {
        rem = -1;
    }
    Pad_ResetAnalog(p);
    if (type != PAD_ID_JOYSTICK && type != PAD_ID_DUALSHOCK) {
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
                p->analog[i + PAD_PRESSURES] = *src;
            }
            rem--;
        }
    } else {
        for (i = 0; i < 8; i++) {
            if ((buttons >> (u8)g_TkPadButtonBitTable[i]) & 1) {
                p->analog[i + PAD_PRESSURES] = 0x3F;
            }
        }
    }
    if (rem > 0) {
        if (buttons & OP_PAD_RIGHT) {
            int v = dpad[0];
            p->analog[PAD_AXIS_X] = (v >> 1) - 0x80;
        }
        if (buttons & OP_PAD_LEFT) {
            int v = dpad[1];
            p->analog[PAD_AXIS_X] = 0x7F - (v >> 1);
        }
        if (buttons & OP_PAD_UP) {
            int v = dpad[2];
            p->analog[PAD_AXIS_Y] = 0x7F - (v >> 1);
        }
        if (buttons & OP_PAD_DOWN) {
            int v = dpad[3];
            p->analog[PAD_AXIS_Y] = (v >> 1) - 0x80;
        }
    } else {
        if (buttons & OP_PAD_RIGHT) {
            p->analog[PAD_AXIS_X] = 0xBF;
        }
        if (buttons & OP_PAD_LEFT) {
            p->analog[PAD_AXIS_X] = 0x40;
        }
        if (buttons & OP_PAD_UP) {
            p->analog[PAD_AXIS_Y] = 0x40;
        }
        if (buttons & OP_PAD_DOWN) {
            p->analog[PAD_AXIS_Y] = 0xBF;
        }
    }
#ifndef FFX_TARGET_JP
    if (p->analog[OP_PAD_LEFT_X] < STICK_LOW) {
        p->buttonsStick = (p->buttonsStick | OP_PAD_LEFT) & (0xFFFF & ~OP_PAD_RIGHT);
    } else if (p->analog[OP_PAD_LEFT_X] >= STICK_HIGH + 1) {
        p->buttonsStick = (p->buttonsStick | OP_PAD_RIGHT) & (0xFFFF & ~OP_PAD_LEFT);
    }
    if (p->analog[OP_PAD_LEFT_Y] >= STICK_HIGH + 1) {
        p->buttonsStick = (p->buttonsStick | OP_PAD_DOWN) & (0xFFFF & ~OP_PAD_UP);
    } else if (p->analog[OP_PAD_LEFT_Y] < STICK_LOW) {
        p->buttonsStick = (p->buttonsStick | OP_PAD_UP) & (0xFFFF & ~OP_PAD_DOWN);
    }
#endif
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
    u16 buttons;
#ifndef FFX_TARGET_JP
    u16 stick;
#endif
    u8 id;
    u8 result;

    id = p->id;
    result = p->result;
    buttons = p->buttons;
    p->head = (old_head + 1) & 3;
#ifndef FFX_TARGET_JP
    stick = p->buttonsStick;
#endif
    prev = _tk_pad_ring(p, old_head);
    cur = _tk_pad_ring(p, p->head);
    cur->id = id;
    cur->press = p->press;
    switch (result) {
    case TK_PAD_NO_DATA:
        break;
    case TK_PAD_NEW_DATA:
        {
            u16 oldButtons;
#ifndef FFX_TARGET_JP
            u16 oldStick;
#endif
            s32 i;
            cur->buttons = buttons;
            cur->held = buttons;
#ifndef FFX_TARGET_JP
            cur->buttonsStick = stick;
#endif
            oldButtons = prev->buttons;
#ifndef FFX_TARGET_JP
            oldStick = prev->buttonsStick;
#endif
            cur->trig = buttons & (oldButtons ^ buttons);
            cur->trigR = oldButtons & (oldButtons ^ buttons);
            for (i = 0; i < PAD_ANALOG_COUNT; i++) {
                cur->analog[i] = p->analog[i];
            }
#ifdef FFX_TARGET_JP
            Pad_RepeatButtons(p, cur, buttons, oldButtons);
#else
            cur->rept = Pad_RepeatButtons(p, cur, buttons, oldButtons, 0);
            cur->rept2 = Pad_RepeatButtons(p, cur, stick, oldStick, 1);
#endif
        }
        break;
    case TK_PAD_KEEP_LAST:
        *cur = *prev;
        cur->trig = 0;
        cur->trigR = 0;
        cur->rept = 0;
#ifndef FFX_TARGET_JP
        cur->rept2 = 0;
#endif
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
                state = TK_PAD_PRESS_REQUESTED;
            }
        }
    } else {
        p->press = 0;
    }
    return state;
}

/* The motors of the first usable combination, small in the low byte, large in the next */
int Pad_ActuatorIds(int port, int slot)
{
    int small;
    int large;
    int combinations;
    int i;
    int count;
    int j;
    int id;
    int r;

    r = scePadInfoAct(port, slot, -1, 0);
    small = PAD_NO_ACTUATOR;
    large = PAD_NO_ACTUATOR;
    if (r != 0) {
        combinations = scePadInfoComb(port, slot, -1, 0);
        for (i = 0; i < combinations; i++) {
            count = scePadInfoComb(port, slot, i, -1);
            small = PAD_NO_ACTUATOR;
            large = PAD_NO_ACTUATOR;
            for (j = 0; j < count; j++) {
                id = scePadInfoComb(port, slot, i, j);
                r = scePadInfoAct(port, slot, id, PAD_ACT_SUB_FUNC);
                if (r == 1) {
                    small = id;
                }
                if (r == 2) {
                    large = id;
                }
            }
            if ((small | large) != PAD_NO_ACTUATOR) {
                break;
            }
        }
    }
    return small | (large << 8);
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

/* Bits that the motor takes: 1 for a switch, 8 for a strength */
int TkPadInfoAct(int port, int slot, int id)
{
    if (id == PAD_NO_ACTUATOR) {
        return 0;
    }
    return scePadInfoAct(port, slot, id, PAD_ACT_SIZE) == 0 ? 1 : 8;
}

void Pad_SetActuatorPair(TkControler *p, u8 small, u8 large) {
    p->actAlign[0] = small;
    p->actAlign[1] = large;
    p->actDirect[0] = 0;
    p->actDirect[1] = 0;
}

#ifdef FFX_TARGET_JP
void Pad_ReadCurrDevice(TkControler *p, u8 *report)
#else
void Pad_ReadCurrDevice(s32 port, s32 slot, TkControler *p, u8 *report)
#endif
{
    u16 buttons = ~((report[2] << 8) | report[3]);
    s32 type;
    s32 len;
    s32 i;
    u16 old;

    if ((buttons & (OP_PAD_LEFT | OP_PAD_RIGHT)) == (OP_PAD_LEFT | OP_PAD_RIGHT)) {
        buttons &= 0xFFFF & ~(OP_PAD_LEFT | OP_PAD_RIGHT);
    }
    if ((buttons & (OP_PAD_UP | OP_PAD_DOWN)) == (OP_PAD_UP | OP_PAD_DOWN)) {
        buttons &= 0xFFFF & ~(OP_PAD_UP | OP_PAD_DOWN);
    }
    len = report[1];
    type = (u32)len >> 4;
    len &= 0xF;
    len <<= 1;
    switch (type) {
    case 6:
        buttons = 0;
        for (i = 3; i < len; i++) {
            report[i] = 0x80;
        }
        report[1] = 0x42;
        break;
    case 2:
        report[1] = 0x22;
        break;
    }
#ifndef FFX_TARGET_JP
#if defined(FFX_TARGET_EUDEMO) || defined(FFX_TARGET_EUBETA) || defined(FFX_TARGET_OPM)
    if (FFXGetLang() != 0 && port == 0 && slot == 0) {
#else
    if (TkGetSavedLang() != 0 && port == 0 && slot == 0) {
#endif
        /* Outside Japanese, cross and circle change places on the first pad. */
        old = buttons;
        buttons &= 0xFFFF & ~(OP_PAD_CROSS | OP_PAD_CIRCLE);
        if (old & OP_PAD_CROSS) {
            buttons |= OP_PAD_CIRCLE;
        }
        if (old & OP_PAD_CIRCLE) {
            buttons |= OP_PAD_CROSS;
        }
    }
#endif
    p->buttons = buttons;
#ifndef FFX_TARGET_JP
    p->buttonsStick = buttons;
#endif
}

int scePadRead(int port, int slot, void *buf); /* scePadRead (libpad.c) */

void Pad_ReadAndUpdate(s32 port, s32 slot, u8 *buf)
{
    TkControler *p = &g_TkControlerPads[port][slot];

    scePadRead(port, slot, buf);
#ifdef FFX_TARGET_JP
    Pad_ReadCurrDevice(p, buf);
#else
    Pad_ReadCurrDevice(port, slot, p, buf);
#endif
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
    s32 ret = TK_PAD_NO_DATA;
    s32 st;
    s32 r;

    r = scePadGetState(port, slot);
    st = p->state;
    switch (r) {
    case PAD_STATE_DISCONNECTED:
        st = TK_PAD_WAIT_INFO;
        op_slot_bytes_reset(p);
        Pad_ResetSlots(p);
        p->press = 0;
        break;
    case PAD_STATE_ERROR:
        ret = TK_PAD_KEEP_LAST;
        break;
    case PAD_STATE_FIND_CTP1:
    case PAD_STATE_STABLE:
        Pad_ReadAndUpdate(port, slot, buf);
        if (st == TK_PAD_MODE_REQUESTED && scePadGetReqState(port, slot) == PAD_REQ_FAILED) {
            st = TK_PAD_WAIT_INFO;
            break;
        }
        if (st == TK_PAD_PRESS_REQUESTED) {
            s32 r = scePadGetReqState(port, slot);
            if (r == PAD_REQ_FAILED) {
                st = Pad_CheckPressMode(port, slot, TK_PAD_SET_ACTUATORS, buf);
                break;
            }
            if (r == PAD_REQ_COMPLETE) {
                p->press = 1;
                st = TK_PAD_SET_ACTUATORS;
            }
        }
        if (st == TK_PAD_ALIGNED) {
            st = TK_PAD_READY;
        }
        switch (st) {
        case TK_PAD_SET_ANALOG:
            if (scePadInfoMode(port, slot, PAD_MODE_ID_TABLE, -1) != 0) {
                st = scePadSetMainMode(port, slot, 1, 3) ? TK_PAD_MODE_REQUESTED : TK_PAD_WAIT_INFO;
            } else {
                st = TK_PAD_READY;
            }
            break;
        case TK_PAD_MODE_REQUESTED:
            p->press = 0;
            st = Pad_CheckPressMode(port, slot, TK_PAD_SET_ACTUATORS, buf);
            break;
        case TK_PAD_WAIT_INFO:
            p->press = 0;
            if (p->infoWait == 0) {
                p->infoWait++;
            } else {
                s32 id = scePadInfoMode(port, slot, PAD_MODE_CUR_ID, 0);
                if (id != 0) {
                    u16 exId = scePadInfoMode(port, slot, PAD_MODE_CUR_EX_ID, 0);
                    if (exId != 0) {
                        id = exId;
                    }
                    switch (id) {
                    case PAD_ID_DUALSHOCK:
                        st = TK_PAD_MODE_REQUESTED;
                        break;
                    case PAD_ID_STANDARD:
                        st = TK_PAD_SET_ANALOG;
                        break;
                    default:
                        st = TK_PAD_READY;
                        break;
                    }
                }
            }
            break;
        case TK_PAD_SET_ACTUATORS: {
            u32 lo = Pad_ActuatorIds(port, slot);
            u32 hi = (lo >> 8) & 0xFF;

            lo &= 0xFF;
            Pad_SetActuatorPair(p, lo, hi);
            hi = TkPadInfoAct(port, slot, hi);
            lo = TkPadInfoAct(port, slot, lo);
            p->actShift[1] = TK_ACT_NONE - hi;
            p->actShift[0] = TK_ACT_NONE - lo;
            if ((hi | lo) == 0) {
                st = TK_PAD_READY;
            } else {
                scePadSetActAlign(port, slot, p->actAlign);
                st = TK_PAD_ALIGNED;
            }
            break;
        }
        }
        if (st == TK_PAD_READY) {
            st = Pad_CheckPressMode(port, slot, TK_PAD_READY, buf);
            if (st == TK_PAD_READY) {
                ret = TK_PAD_KEEP_LAST;
                TkUpdateControlerActuator(p);
                scePadSetActDirect(port, slot, p->actDirect);
                if (*(s8 *)buf == 0) {
                    ret = TK_PAD_NEW_DATA;
                }
            } else {
                p->press = 0;
            }
        }
        break;
    case PAD_STATE_FIND_PAD:
    case 3:
    case 4:
    case PAD_STATE_EXEC_CMD:
    default:
        break;
    }
    p->state = st;
    if (ret == TK_PAD_NEW_DATA) {
        p->id = buf[1] >> 4;
    } else if (ret != TK_PAD_KEEP_LAST) {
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

#ifdef FFX_TARGET_SEP28
extern char g_TkOpenControlerFmt[];
extern char g_TkOpenControlerRedoMsg[];
extern char g_TkOpenControlerDoneMsg[];
#endif

void TkOpenControler(s32 port, s32 slot) {
    s32 r;

    if (((g_TkControlerOpenMask[port] >> slot) & 1) == 0) {
#ifdef FFX_TARGET_SEP28
        printf(g_TkOpenControlerFmt, port, slot);
#endif
        while ((r = scePadPortOpen(port, slot, &g_TkPadBuffers[port][slot])) != 1) {
#ifdef FFX_TARGET_SEP28
            printf(g_TkOpenControlerRedoMsg);
#endif
            TkSyncV(0);
        }
        g_TkControlerOpenMask[port] |= r << slot;
    }
#ifdef FFX_TARGET_SEP28
    printf(g_TkOpenControlerDoneMsg);
#endif
}

/* A negative port closes all of them. */
void Pad_PortClose(s32 port, s32 slot) {
    s32 i, j;

    if (port < 0) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 1; j++) {
                Pad_PortClose(i, j);
            }
        }
    }
    if (((s32) g_TkControlerOpenMask[port] >> slot) & 1) {
        scePadPortClose(port, slot);
        g_TkControlerOpenMask[port] &= ~(1 << slot);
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

#ifdef FFX_TARGET_JP
    for (i = 0; i < 4; i++) {
        p->repCnt[i] = 0;
    }
#else
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            p->repCnt[i][j] = 0;
        }
    }
#endif
}

void Pad_InitWork(s32 port, s32 slot)
{
    TkControler *p = &g_TkControlerPads[port][slot];
    s32 i;

    p->state = p->enabled = 1;
    p->actuatorMode = 0;
    p->repDelay = 12;
    p->repRate = 5;
    Pad_ResetMode(p);
    op_slot_bytes_reset(p);
    Pad_ResetSlots(p);
    Pad_ClearAnalogWork(port, slot);
    p->head = 0;
    p->infoWait = 0;
    for (i = 0; i < 16; i++) {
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

#ifndef FFX_PARTIAL_EE
/* Logical button slots map to input bits. The remapping loop stops on -1. */
s8 g_TkPadButtonBitTable[9] PAL_DATA("tk_pad_bits") = { 4, 5, 6, 7, 2, 3, 0, 1, -1 };
u16 g_PadRepeatMasks[4] PAL_DATA("tk_pad_repeat") = {
    OP_PAD_UP | OP_PAD_DOWN,
    OP_PAD_LEFT | OP_PAD_RIGHT,
    OP_PAD_TRIANGLE | OP_PAD_CIRCLE | OP_PAD_CROSS | OP_PAD_SQUARE,
    OP_PAD_L1 | OP_PAD_R1 | OP_PAD_L2 | OP_PAD_R2 | OP_PAD_L3 | OP_PAD_R3
};
#endif
