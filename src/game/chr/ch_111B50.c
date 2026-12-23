/* tu_018 0x111b50-0x1132b8: medium; ~Ch (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/atel_actor_table.h"

s32 Ch_MotionGetFrame(Chr *chr)
{
    return chr->w74C;
}

static __inline__ float wrapMotionAngle(float radians)
{
    while (radians > 3.141592f) {
        radians -= 3.141592f * 2.0f;
    }
    while (radians < -3.141592f) {
        radians += 3.141592f * 2.0f;
    }
    return radians;
}

void SG_ApplyRawClip(Chr *chr, s16 *arg1, s32 arg2, s32 arg3)
{
    s16 *base;
    s16 *f1;
    register s16 *f0 __asm__("$7"); /* DEBT(REG): keep the first frame in a3 across the bone count check */
    s32 stride;
    s32 bones;
    s32 i;
    s32 j;
    u8 unused[0x80];

    if (arg1 == 0) {
        return;
    }
    bones = arg1[1];
    base = arg1 + 8;
    {
        s32 sh3 = arg3 >> 8;
        u32 h0a = chr->hdr->h0A;
        sh3 <<= 1;
        __asm__ volatile("" : "+r"(sh3), "+r"(base) : "r"(bones)); /* DEBT(ORDER): finish stride and base calculations before clamping the bone count */
        {
            s32 sh2 = arg2 >> 8;
            stride = arg1[0];
            sh2 <<= 1;
            f1 = (s16 *)((u8 *)base + sh3);
            arg1 = (s16 *)((u8 *)base + sh2);
        }
        __asm__("" : "+r"(arg1)); /* DEBT(ORDER): keep the clip pointer live across the frame selection */
        f0 = arg1;
        if ((s32)h0a < bones) {
            bones = h0a;
        }
    }
    __asm__(""); /* DEBT(ORDER): separate frame setup from the interpolation loop */
    for (i = 0; i < bones; i++) {
        s32 si = stride * i;
        ChrSlot *bone;
        arg1 = f0 + si * 9;
        base = f1 + si * 9;
        if (chr->boneRemap != 0) {
            u32 idx = *(chr->boneRemap->indices + i);
            if (idx == 0xFFFF) {
                continue;
            }
            bone = &chr->slots[idx];
        } else {
            bone = &chr->slots[i];
        }
        j = 0;
        {
            s32 frac = arg2 & 0xFF;
            for (; j < 9; j++, arg1 += stride, base += stride) {
                s32 val;
                if (frac != 0) {
                if (j < 3 ? j >= 0 : 0) {
                    s32 a = *arg1;
                    s32 b = *base;
                    s32 d;

                    a &= 0xFFF;
                    b &= 0xFFF;
                    d = b - a;
                    if (d >= 0x800) {
                        a += 0x1000;
                        d = b - a;
                    }
                    if (d < -0x7FF) {
                        b += 0x1000;
                        d = b - a;
                    }
                    val = a + ((d * frac) >> 8);
                } else {
                    val = *arg1 + (((*base - *arg1) * frac) >> 8);
                }
            } else {
                val = *arg1;
            }
            switch (j) {
            case 0:
                bone->raw120.rot.x = val;
                break;
            case 1:
                bone->raw120.rot.y = val;
                break;
            case 2:
                bone->raw120.rot.z = val;
                break;
            case 3:
                bone->raw120.pos.x = val;
                break;
            case 4:
                bone->raw120.pos.y = val;
                break;
            case 5:
                bone->raw120.pos.z = val;
                break;
            case 6:
                bone->raw120.scl.x = val;
                break;
            case 7:
                bone->raw120.scl.y = val;
                break;
            case 8:
                bone->raw120.scl.z = val;
                break;
            }
            }
        }
    }
    switch (chr->b7F8) {
    case 1: {
        ChrSlot *b = chr->slots;
        ChrSlot *b2;
        b[25].raw120.rot = b[24].raw120.rot;
        b[25].raw120.pos = b[24].raw120.pos;
        b[25].raw120.scl = b[24].raw120.scl;
        b2 = chr->slots;
        b2[26].raw120.rot = b[24].raw120.rot;
        b2[26].raw120.pos = b[24].raw120.pos;
        b2[26].raw120.scl = b[24].raw120.scl;
        break;
    }
    case 2: {
        ChrSlot *b = chr->slots;
        b[43].raw120.rot = b[42].raw120.rot;
        b[43].raw120.pos = b[42].raw120.pos;
        b[43].raw120.scl = b[42].raw120.scl;
        break;
    }
    case 3: {
        ChrSlot *b = chr->slots;
        ChrSlot *b2;
        b[43].raw120.rot = b[42].raw120.rot;
        b[43].raw120.pos = b[42].raw120.pos;
        b[43].raw120.scl = b[42].raw120.scl;
        b2 = chr->slots;
        b2[44].raw120.rot = b[42].raw120.rot;
        b2[44].raw120.pos = b[42].raw120.pos;
        b2[44].raw120.scl = b[42].raw120.scl;
        break;
    }
    }
    {
        float scale = chr->param->f38;
        for (i = 0; i < chr->hdr->h0A; i++) {
            chr->slots[i].rotation[0] = wrapMotionAngle((float)chr->slots[i].raw120.rot.x * 3.141592f * (1.0f / 2048.0f));
            chr->slots[i].rotation[1] = wrapMotionAngle((float)chr->slots[i].raw120.rot.y * 3.141592f * (1.0f / 2048.0f));
            chr->slots[i].rotation[2] = wrapMotionAngle((float)chr->slots[i].raw120.rot.z * 3.141592f * (1.0f / 2048.0f));
            chr->slots[i].translation[0] = (float)chr->slots[i].raw120.pos.x * scale;
            chr->slots[i].translation[1] = (float)chr->slots[i].raw120.pos.y * scale;
            chr->slots[i].translation[2] = (float)chr->slots[i].raw120.pos.z * scale;
            chr->slots[i].scale[0] = (float)chr->slots[i].raw120.scl.x * (1.0f / 4096.0f);
            chr->slots[i].scale[1] = (float)chr->slots[i].raw120.scl.y * (1.0f / 4096.0f);
            chr->slots[i].scale[2] = (float)chr->slots[i].raw120.scl.z * (1.0f / 4096.0f);
        }
    }
}

void SG_StepChannels(Chr *chr, int mode)
{
    ChrUpdateLink *link = chr->p758;
    s32 i;

    while (link != 0) {
        for (i = 0; i < mode; i++) {
            if (link->h06 != 0) {
                link->h06--;
            } else {
                s8 c = *link->previous0C++;

                if (c & 0x80) {
                    s32 v = c & 0x3F;

                    if (c & 0x40) {
                        v |= *link->previous0C++ << 6;
                        link->h14 = v;
                    } else {
                        link->h06 = v;
                    }
                } else {
                    c = (c << 25) >> 25;
                    link->h14 = c;
                }
            }
            link->previous18 = link->flags16;
            link->flags16 += link->h14;
        }
        link = link->next;
    }
}

void SG_RewindChannels(Chr *chr)
{
    ChrUpdateLink *link;

    link = chr->p758;
    if (link != 0)
    {
        do
        {
            link->saved1A = link->flags16;
            link->previous0C = link->value08;
            link->h06 = 0;
            link->flags16 = 0U;
            link->h14 = 0;
            link = link->next;
        } while (link != 0);
    }
    SG_StepChannels(chr, 1);
    link = chr->p758;
    if (link != 0)
    {
        do
        {
            link->previous18 = link->saved1A;
            link = link->next;
        } while (link != 0);
    }
    chr->w7E8 = 1;
}

void Ch_MotionRemappingFcurve(Chr *chr, int d)
{
    int i;
    ChrUpdateLink *p;

    if (chr->p758 != 0) {
        chr->p758 = (ChrUpdateLink *)((uptr)chr->p758 + d);
        p = chr->p754;
        for (i = 0; i < chr->hdr->h0A * 9; i++, p++) {
            if (p->next != 0) {
                p->next = (ChrUpdateLink *)((uptr)p->next + d);
            }
        }
    }
}

typedef struct MotionFcurveHdr {
    s16 h00;
    s16 boneCount;
    s16 fps;
    s16 eventCount;
    s32 bitsOffset;
    s32 dataOffset;
    s32 eventsOffset;
} MotionFcurveHdr;

void Ch_MotionSetupFcurve(Chr *chr, void *arg)
{
    MotionFcurveHdr *hdr = (MotionFcurveHdr *)arg;
    u64 *bits;
    u16 *data;
    u64 cur_bits;
    s32 bits_left;
    ChrUpdateLink *head;
    ChrUpdateLink *p;
    s32 bones;
    s32 i;

    if (hdr == 0) {
        return;
    }
    {
        s32 fps = hdr->fps;
        s32 data_off;
        bits = (u64 *)((u8 *)hdr + hdr->bitsOffset);
        data_off = hdr->dataOffset;
        bones = hdr->boneCount;
        chr->w7EC = fps;
        data = (u16 *)((u8 *)hdr + data_off);
    }
    bits_left = 0;
    cur_bits = 0;
    head = 0;
    p = chr->p754;
    if (hdr->eventCount != 0) {
        chr->eventCount = hdr->eventCount;
        chr->events = (ChrMotionEvent *)((u8 *)hdr + hdr->eventsOffset);
    } else {
        chr->events = 0;
    }
    if (chr->hdr->h0A < bones) {
        bones = chr->hdr->h0A;
    }
    for (i = 0; i < bones * 9; i++, p++) {
        if (bits_left == 0) {
            cur_bits = *bits++;
            bits_left = 32;
        }
        p->b04 = cur_bits & 3;
        switch (p->b04) {
        case 0:
            p->h1C = 0;
            break;
        case 1:
            p->h1C = 0x1000;
            break;
        case 2:
            p->h1C = *data++;
            break;
        case 3:
            p->b05 = (i % 9) < 3;
            p->h06 = 0;
            p->flags16 = 0;
            p->h14 = 0;
            p->value08 = (s8 *)(data + 1);
            p->previous0C = (s8 *)(data + 1);
            p->next = head;
            head = p;
            data += (s16)*data / 2;
            break;
        }
        p->b24 = 1;
        cur_bits >>= 2;
        bits_left--;
    }
    chr->p758 = head;
    SG_StepChannels(chr, 1);
    p = chr->p758;
    while (p != 0) {
        p->previous18 = p->flags16;
        p = p->next;
    }
    chr->w7E8 = 1;
}

static inline int _ch_HokanAngle(int cur, int tgt, int n)
{
    int d;

    cur &= 0xFFF;
    d = (cur - tgt) & 0xFFF;
    if (d != 0) {
        if (d < 0x800) {
            cur -= d / n;
        } else {
            cur += (0x1000 - d) / n;
        }
    }
    return cur;
}

#define HOKAN_LIN(q, n)                         \
    {                                           \
        int d_ = (q)->h1C - (q)->h1E;           \
        if (d_ != 0) {                          \
            (q)->h1E += d_ / (n);               \
        }                                       \
    }

void Ch_MotionCalcHokan(Chr *chr, int n)
{
    ChrUpdateLink *p;
    int i;

    if ((int)(chr->flags.raw >> 16) & 1) {
        for (p = chr->p758; p != 0; p = p->next) {
            if (p->b05 != 0) {
                p->h1E = _ch_HokanAngle(p->h1E, p->h1C, n);
            } else {
                HOKAN_LIN(p, n);
            }
            p->b24 = 1;
        }
    } else {
        for (i = 0, p = chr->p754; i < chr->hdr->h0A; i++, p += 9) {
            p[0].h1E = _ch_HokanAngle(p[0].h1E, p[0].h1C, n);
            p[1].h1E = _ch_HokanAngle(p[1].h1E, p[1].h1C, n);
            p[2].h1E = _ch_HokanAngle(p[2].h1E, p[2].h1C, n);
            HOKAN_LIN(&p[3], n);
            HOKAN_LIN(&p[4], n);
            HOKAN_LIN(&p[5], n);
            HOKAN_LIN(&p[6], n);
            HOKAN_LIN(&p[7], n);
            HOKAN_LIN(&p[8], n);
            p[0].b24 = p[1].b24 = p[2].b24 = p[3].b24 = p[4].b24 = p[5].b24 = p[6].b24 = p[7].b24 = p[8].b24 = 1;
        }
        if (n == 1) {
            chr->flags.raw |= 0x10000;
        }
    }
}

void Ch_MotionSetLoop(Chr *chr, int v)
{
    chr->vm.h1A = v;
}

s16 Ch_MotionGetLoop(Chr *chr)
{
    return chr->vm.h18;
}

s8 Ch_GetWaitMotion(Chr *chr)
{
    return chr->vm.b2A;
}

s32 Ch_IncrementFrame(Chr *chr)
{
    s32 end;

    if (chr->w74C < 0) {
        chr->w74C = 0;
    }
    end = chr->vm.frameEnd;
    if (((chr->w74C + chr->h762 + 0x1FF) >> 8) > ((end + 1) >> 8)) {
        if (chr->vm.h18 == 1) {
            chr->vm.h1C = 0;
            chr->w74C = end & 0xFFFFFF00U;
            return 1;
        }
    }
    while (chr->w74C > end) {
        if (chr->vm.h18 != 0) {
            if (--chr->vm.h18 != 0) {
                chr->w74C -= chr->vm.frameLength;
            } else {
                chr->w74C = end & 0xFFFFFF00U;
                chr->vm.h1C = 0;
                chr->h760 = 0;
                return 1;
            }
        } else {
            if (chr->vm.frameLength == 0) {
                chr->w74C = chr->vm.frameStart;
                return 1;
            }
            chr->w74C -= chr->vm.frameLength;
        }
    }
    return 0;
}

void Ch_MotionApply(Chr *chr)
{
    s32 f74C = chr->w74C;
    s32 frame = (f74C + 0x1FF) >> 8;
    s32 end = (chr->vm.frameEnd + 1) >> 8;
    s32 diff;
    ChrUpdateLink *link;

    chr->w750 = f74C;
    if (frame > end) {
        if (chr->vm.h18 == 1) {
            frame = end;
        } else {
            frame -= chr->vm.frameLength >> 8;
        }
    }
    diff = frame - chr->w7E8;
    if (diff < 0) {
        SG_RewindChannels(chr);
        diff = frame - 1;
    }
    if (chr->w7E8 < frame) {
        SG_StepChannels(chr, diff);
        chr->w7E8 += diff;
    }
    f74C &= 0xFF;
    link = chr->p758;
    if (f74C != 0) {
        while (link != 0) {
            if (link->b05 != 0) {
                s32 a = link->previous18;
                s32 b = link->flags16;
                s32 d;

                a &= 0xFFF;
                b &= 0xFFF;
                d = b - a;
                if (d >= 0x800) {
                    a += 0x1000;
                    d = b - a;
                }
                if (d < -0x7FF) {
                    b += 0x1000;
                    d = b - a;
                }
                link->h1C = a + ((d * f74C) >> 8);
            } else {
                link->h1C = link->previous18 + (((link->flags16 - link->previous18) * f74C) >> 8);
            }
            link = link->next;
        }
    } else {
        while (link != 0) {
            link->h1C = link->flags16;
            link = link->next;
        }
    }
}

void Ch_MotionSetupFcurve(Chr *chr, void *arg);

int Ch_SetMotionSeq(Chr *chr, void *arg, s32 id, s32 x, s32 y)
{
    ChrVm *vm = &chr->vm;

    chr->w7EC = 0x1E00;
    Ch_MotionSetupFcurve(chr, arg);
    vm->frameStart = x;
    if (y < 0) {
        y = *(s16 *)arg << 8;
    }
    vm->frameLength = y - x;
    vm->frameEnd = y - 1;
    if (vm->h1A == -1) {
        vm->h18 = id;
    } else {
        vm->h18 = vm->h1A;
    }
    vm->h1A = -1;
    chr->h760 = 0x100;
    chr->w74C = vm->frameStart;
    chr->h75E = vm->h2E;
    if (chr->h75E == 0) {
        chr->h75E = 1;
    }
    chr->flags.raw &= ~0x10000L;
    vm->h1C = 1;
    NO_RESULT;
}

void Ch_AnimCopy2(Chr *chr)
{
    float scale = chr->param->f38;
    s32 remap_cnt = 0;
    ChrUpdateLink *p;
    s32 i;

    p = chr->p754;
    if (chr->boneRemap != 0) {
        remap_cnt = chr->boneRemap->count;
    }
    for (i = 0; i < chr->hdr->h0A; i++, p += 9) {
        ChrSlot *bone;

        if (chr->boneRemap != 0) {
            u32 idx;
            if (i >= remap_cnt) {
                break;
            }
            idx = *(chr->boneRemap->indices + i);
            if (idx == 0xFFFF) {
                continue;
            }
            bone = &chr->slots[idx];
        } else {
            bone = &chr->slots[i];
        }
        if (p[0].b24 != 0) {
            p[0].b24 = 0;
            bone->rotation[0] = wrapMotionAngle((float)p[0].h1E * 3.141592f * (1.0f / 2048.0f));
        }
        if (p[1].b24 != 0) {
            p[1].b24 = 0;
            bone->rotation[1] = wrapMotionAngle((float)p[1].h1E * 3.141592f * (1.0f / 2048.0f));
        }
        if (p[2].b24 != 0) {
            p[2].b24 = 0;
            bone->rotation[2] = wrapMotionAngle((float)p[2].h1E * 3.141592f * (1.0f / 2048.0f));
        }
        if (p[3].b24 != 0) {
            p[3].b24 = 0;
            bone->translation[0] = (float)p[3].h1E * scale;
        }
        if (p[4].b24 != 0) {
            p[4].b24 = 0;
            bone->translation[1] = (float)p[4].h1E * scale;
        }
        if (p[5].b24 != 0) {
            p[5].b24 = 0;
            bone->translation[2] = (float)p[5].h1E * scale;
        }
        if (p[6].b24 != 0) {
            p[6].b24 = 0;
            bone->scale[0] = (float)p[6].h1E * (1.0f / 4096.0f);
        }
        if (p[7].b24 != 0) {
            p[7].b24 = 0;
            bone->scale[1] = (float)p[7].h1E * (1.0f / 4096.0f);
        }
        if (p[8].b24 != 0) {
            p[8].b24 = 0;
            bone->scale[2] = (float)p[8].h1E * (1.0f / 4096.0f);
        }
    }
}

s8 Ch_SysGetKeepSpeed(void)
{
    return Sg_GetKeepFps();
}

void Ch_SysSetKeepSpeed(int a)
{
    Sg_SetKeepFps(a);
}

s32 Ch_SetKeepFps(Chr *chr, s32 v)
{
    s32 old = FLAGS_BIT(chr, 20);

    FLAGS_SET(chr, 20, v);
    return old;
}

s32 Ch_GetKeepFps(Chr *chr)
{
    return FLAGS_BIT(chr, 20);
}

void Ch_MotionSetHalf(s32 v)
{
    g_ChrMotionHalf = v;
}

s32 Ch_MotionGetHalf(void)
{
    return g_ChrMotionHalf;
}

typedef struct { u64 a, b; } BoneQ16;

void Ch_Anim(Chr *chr, s32 apply)
{
    s32 step;
    ChrSlot *src;
    ChrSlot *dst;

    if (FLAGS_BIT(chr, 6)) {
        s32 n;

        if (chr->motionClip == 0) {
            return;
        }
        if (!FLAGS_BIT(chr, 31)) {
            Ch_IncrementFrame(chr);
            step = (chr->h760 * chr->h75C) >> 8;
            step = step * chr->w7EC / 0x1E00;
            if (g_ChrMotionHalf != 0) {
                step /= 2;
            }
            goto apply; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        step = chr->h760;
        if (g_ChrMotionHalf != 0) {
            step /= 2;
        }
        chr->w74C += step;
        while (chr->w74C >= chr->motionClip->frameCount << 8) {
            chr->w74C -= chr->motionClip->frameCount << 8;
        }
        while (chr->w74C < 0) {
            chr->w74C += chr->motionClip->frameCount << 8;
        }
        n = (chr->w74C >> 8) + 1;
        while (n >= chr->motionClip->frameCount) {
            n -= chr->motionClip->frameCount;
        }
        while (n < 0) {
            n += chr->motionClip->frameCount;
        }
        SG_ApplyRawClip(chr, chr->motionClip->samples, chr->w74C, n);
    } else if (chr->vm.pc != 0) {
        step = (chr->h760 * chr->h75C) >> 8;
            step = step * chr->w7EC / 0x1E00;
        if (FLAGS_BIT(chr, 20)) {
            if (Sg_GetKeepFps() != 0) {
                step = (u32)(step * D_00307F38) >> 8;
            }
        }
        chr->h762 = step;
        EE_PROTO(s32 (*)(Chr *), Ch_SeqFrame)(chr);
        if (g_ChrMotionHalf != 0) {
            step /= 2;
        }
        if (apply != 0) {
apply:
            Ch_MotionApply(chr);
            Ch_MotionCalcHokan(chr, chr->h75E);
            Ch_AnimCopy2(chr);
            if (chr->h75E >= 2) {
                chr->h75E--;
                if (chr->h75E <= 0) {
                    chr->h75E = 1;
                }
            }
        }
        chr->w74C += step;
    }
    if (chr->p1A8 != 0) {
        if ((u32)(chr->h00 - 0x403D) < 5) {
            /* DEBT(FAKE): the two nested do { } while (0) emit no code; their loop notes only raise the
             * reference weight of chr (loop depth) so the global allocator ranks chr ahead of step (chr=s0, step=s1). */
            do { do {
            src = &chr->p1A8->slots[9];
            dst = &chr->slots[1];
            *(BoneQ16 *)&dst->rotation[0] = *(BoneQ16 *)&src->rotation[0];
            dst = &chr->slots[2];
            src = &chr->p1A8->slots[10];
            *(BoneQ16 *)&dst->rotation[0] = *(BoneQ16 *)&src->rotation[0];
            dst = &chr->slots[3];
            src = &chr->p1A8->slots[11];
            *(BoneQ16 *)&dst->rotation[0] = *(BoneQ16 *)&src->rotation[0];
        } while (0); } while (0);
        }
    }
}
