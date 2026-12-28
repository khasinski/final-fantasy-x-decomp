/* tu_083 0x14ce18-0x14d610: low; ~Tk (config/tu_map.tsv) */
/* Rumble (vibration) player with 8 slots and two motor channels per slot. A slot plays either an effect from a rumble
 * bank, as a list of strengths and times, or a single ramp from one strength to another. Every frame the strongest
 * value of all enabled slots is stored for each motor, and the event frame sends it to the pad. Event scripts and
 * battle effects start the rumble. */
#include "common.h"
#include "ffx/chr_motion_names.h"
#include "ffx/atel_rumble.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/atel_actor_table.h"
#include "ffx/cd_hdd_install.h"

enum {
    RUMBLE_SEQUENCE = 1,
    RUMBLE_RAMP = 2,
    RUMBLE_SEQUENCE_END = 0x200,
    RUMBLE_RAMP_END = -2
};

AtelRumbleSlot *TkGetVibratePad(int i)
{
    return RUMBLE_SLOT(i);
}

void Vibrate_ResetStream(AtelRumbleChannel *r)
{
    r->next = 0;
    r->elapsed = 0;
    r->duration = 0;
    r->start = 0;
    r->target = 0;
    r->current = 0;
}

void Vibrate_ResetPad(AtelRumbleSlot *e)
{
    int i;

    e->mode = 0;
    e->starts = 0;
    for (i = 0; i < 2; i++) {
        Vibrate_ResetStream(&e->channels[i]);
    }
}

int TkGetVibrateOn(int i)
{
    return TkGetVibratePad(i)->mode;
}

void TkSetVibrateMaskBit(int bit, int on)
{
    if (bit < 0) {
        if (on) {
            g_TkVibrateMask = 0xFF;
        } else {
            g_TkVibrateMask = 0;
        }
    } else if (on) {
        g_TkVibrateMask |= 1 << bit;
    } else {
        g_TkVibrateMask &= ~(1 << bit);
    }
}

void Vibrate_ResetAll(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        Vibrate_ResetPad(TkGetVibratePad(i));
    }
    TkSetVibrateMaskBit(-1, 1);
    TkSetVibrateOff(0);
}

AtelRumbleSlot *Vibrate_BumpStream(int i)
{
    AtelRumbleSlot *e = TkGetVibratePad(i);

    e->mode = 0;
    e->starts++;
    return e;
}

AtelRumbleKey *Vibrate_CurveData(u32 effect, int channel, AtelRumbleBank *bank)
{
    int off;
    AtelRumbleEffect *entry;
    u8 *p;
    u16 *length;

    if (effect >= 64 || bank == 0) {
        return 0;
    }
    off = *(effect + bank->offsets);
    if (off == 0) {
        return 0;
    }
    p = (u8 *)bank + off;
    entry = (AtelRumbleEffect *)p;
    if (entry->lengths[channel] == 0) {
        return 0;
    }
    if (channel > 0) {
        length = entry->lengths;
        do {
            p += *length;
            channel--;
            length++;
        } while (channel != 0);
    }
    return (AtelRumbleKey *)(p + sizeof(*entry));
}

void Vibrate_HoldStream(AtelRumbleChannel *r)
{
    r->next = 0;
    r->elapsed = 0;
    r->start = 0;
    r->target = 0;
    r->duration = RUMBLE_RAMP_END;
}

void Vibrate_StartStream(AtelRumbleChannel *r, AtelRumbleKey *p)
{
    r->elapsed = 0;
    r->duration = (p->duration + 1) << 1;
    r->start = p->strength;
    r->target = p[1].strength;
    p++;
    r->next = p;
}

void Vibrate_SetStream(AtelRumbleChannel *r, AtelRumbleKey *p)
{
    if (p) {
        Vibrate_StartStream(r, p);
    } else {
        r->next = 0;
        r->elapsed = 0;
        r->start = 0;
        r->target = 0;
        r->duration = RUMBLE_SEQUENCE_END;
    }
}

void Vibrate_SetStreams(AtelRumbleChannel *r, AtelRumbleKey *p, AtelRumbleKey *q)
{
    Vibrate_SetStream(r, p);
    Vibrate_SetStream(r + 1, q);
}

void Vibrate_SetStreamsMode(AtelRumbleSlot *e, int on, AtelRumbleKey *b, AtelRumbleKey *c)
{
    if (on == RUMBLE_SEQUENCE) {
        Vibrate_SetStreams(e->channels, b, c);
    } else {
        on = 0;
    }
    e->mode = on;
}

void Vibrate_CheckDone(AtelRumbleSlot *e)
{
    AtelRumbleChannel *r0 = &e->channels[0];
    AtelRumbleChannel *r1 = &e->channels[1];

    switch (e->mode) {
    case RUMBLE_SEQUENCE:
        if (r0->duration == RUMBLE_SEQUENCE_END && r1->duration == RUMBLE_SEQUENCE_END) {
            e->mode = 0;
        }
        break;
    case RUMBLE_RAMP:
        if (r0->duration == RUMBLE_RAMP_END && r1->duration == RUMBLE_RAMP_END) {
            e->mode = 0;
        }
        break;
    }
}

int Vibrate_StepLevel(AtelRumbleSlot *e, AtelRumbleChannel *r, int duration)
{
    if (duration >= 0) {
        r->elapsed++;
        if (r->elapsed >= duration) {
            switch (e->mode) {
            case RUMBLE_SEQUENCE:
                if (r->next) {
                    Vibrate_StartStream(r, r->next);
                }
                break;
            case RUMBLE_RAMP:
                r->duration = RUMBLE_RAMP_END;
                r->start = r->target;
                break;
            }
        }
        if (r->start != r->target && r->duration > 0) {
            return (r->target * r->elapsed + r->start * (r->duration - r->elapsed)) / r->duration;
        }
    }
    return r->start;
}

int Vibrate_EntryLevel(AtelRumbleSlot *e, int idx)
{
    AtelRumbleChannel *r = &e->channels[idx];
    int v = 0;
    int mode = e->mode;
    int duration = r->duration;

    if (mode >= 3 || mode == 0) {
        r->current = 0;
        return 0;
    }
    if (duration >= 0) {
        switch (mode) {
        case RUMBLE_SEQUENCE:
            if (duration >= RUMBLE_SEQUENCE_END) {
                break;
            }
        case RUMBLE_RAMP:
            v = Vibrate_StepLevel(e, r, duration);
            break;
        }
        r->current = v;
        return v;
    } else {
        v = r->start;
        r->current = v;
        return v;
    }
}

void Vibrate_StartLevel(int a, int idx, int v0, int v1, int dur)
{
    AtelRumbleSlot *e = Vibrate_BumpStream(a);
    AtelRumbleChannel *r;
    int c0;
    int c1;

    idx = (idx < 0) ? 0 : ((idx >= 2) ? 1 : idx);
    r = &e->channels[idx];
    r->next = 0;
    e->mode = RUMBLE_RAMP;
    Vibrate_HoldStream(r);
    if (v0 < 0) {
        v0 = r->current;
    }
    if (v1 < 0) {
        v1 = 0;
    }
    c0 = (v0 < 0) ? 0 : ((v0 >= 0x80) ? 0x7F : v0);
    c1 = (v1 < 0) ? 0 : ((v1 >= 0x80) ? 0x7F : v1);
    r->elapsed = 0;
    if (dur < 0) {
        dur = -1;
    }
    r->duration = dur;
    if (r->duration >= 0) {
        r->target = c1;
    } else {
        r->target = c0;
    }
    r->start = c0;
}

void TkSetVibrateStream(int slot, int effect, AtelRumbleBank *bank)
{
    AtelRumbleSlot *e;
    AtelRumbleKey *first;

    e = Vibrate_BumpStream(slot);
    first = Vibrate_CurveData(effect, 0, bank);
    Vibrate_SetStreamsMode(e, RUMBLE_SEQUENCE, Vibrate_CurveData(effect, 1, bank), first);
}

void TkStopVibrate(int v)
{
    AtelRumbleSlot *e = TkGetVibratePad(v);
    int i;

    e->mode = 0;
    for (i = 0; i < 2; i++) {
        Vibrate_ResetStream(&e->channels[i]);
    }
}

void TkStopVibrateAll(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        TkStopVibrate(i);
    }
}

void TkSetVibrateOff(u8 v)
{
    g_TkVibrateOff = v;
}

void Vibrate_UpdateVolume(void)
{
    u32 m0 = 0;
    u32 m1 = 0;
    int i;

    if (g_TkVibrateOff == 0) {
        for (i = 0; i < 8; i++) {
            u32 v0 = 0;
            u32 v1;

            if ((g_TkVibrateMask >> i) & 1) {
                AtelRumbleSlot *e = TkGetVibratePad(i);

                Vibrate_CheckDone(e);
                v0 = Vibrate_EntryLevel(e, 0);
                v1 = Vibrate_EntryLevel(e, 1);
            } else {
                v1 = 0;
            }
            if (m0 < v0) {
                m0 = v0;
            }
            if (m1 < v1) {
                m1 = v1;
            }
        }
        g_TkVibrateVolume0 = m0;
        g_TkVibrateVolume1 = m1;
    }
}

void TkGetVibrateVolume(int *a, int *b)
{
    if (g_TkVibrateOff) {
        *a = 0;
        *b = 0;
    } else {
        *a = g_TkVibrateVolume0;
        *b = g_TkVibrateVolume1;
    }
}
