/* tu_018 0x111b50-0x1132b8: medium; ~Ch (config/tu_map.tsv) */
/* Plays the motions of characters. Each bone has nine curves (rotation, translation, scale), unpacked frame by frame
 * from packed delta data. Ch_Anim, called every frame by Ch_CalcMain, advances the frame, handles loops, interpolates
 * between two frames, blends from the old motion into the new one and writes the result into the bones. It scales the
 * speed by the character's motion speed and the global half-speed switch. ch_seq.c starts the motions. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/atel_actor_table.h"
#include "ch_func_check.h"

#ifdef FFX_TARGET_OPM
CH_CHECK_STRINGS(g_ChAnim);
extern char g_ChAnimAngleExpr[], g_ChAnimCommonSource[], g_ChAnimAngleFmt[];
#endif

s32 Ch_MotionGetFrame(Chr *chr)
{
    return chr->motionFrame;
}

static __inline__ float wrapMotionAngle(float radians)
{
#ifdef FFX_TARGET_OPM
    if (!(radians < 62.83184f && radians > -62.83184f)) {
        int caller;
        MIPS_STORE_RA_T7(&caller);
        Sg_AssertMsg(2, g_ChAnimAngleExpr, g_ChAnimCommonSource, 119, g_ChAnimAngleFmt, caller, radians);
        return radians;
    }
#endif
    while (radians > 3.141592f) {
        radians -= 3.141592f * 2.0f;
    }
    while (radians < -3.141592f) {
        radians += 3.141592f * 2.0f;
    }
    return radians;
}

/* Sets the bones from a clip with one sample per frame and channel: rotation, position and scale of each bone. Frames
 * have 8 fraction bits. samples[0] is the number of frames, samples[1] the number of bones. */
void SG_ApplyRawClip(Chr *chr, s16 *samples, s32 frame, s32 nextFrame)
{
    s16 *next;
    s16 *nextFirstBone;
    s16 *firstBone;
    s32 stride;
    s32 bones;
    s32 i;
    s32 j;
    u8 unused[0x80];

    if (samples == 0) {
        return;
    }
    bones = samples[1];
    if (chr->hdr->boneCount < bones) {
        bones = chr->hdr->boneCount;
    }
    stride = samples[0];
    next = samples + 8;
    samples = next + (frame >> 8);
    next += nextFrame >> 8;
    firstBone = samples;
    nextFirstBone = next;
    for (i = 0; i < bones; i++) {
        s32 offset = stride * i;
        ChrSlot *bone;
        samples = firstBone + offset * 9;
        next = nextFirstBone + offset * 9;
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
            s32 frac = frame & 0xFF;
            for (; j < 9; j++, samples += stride, next += stride) {
                s32 val;
                if (frac != 0) {
                if (j < 3 ? j >= 0 : 0) {
                    s32 a = *samples;
                    s32 b = *next;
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
                    val = *samples + (((*next - *samples) * frac) >> 8);
                }
            } else {
                val = *samples;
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
    switch (chr->boneCopyMode) {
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
        float scale = chr->param->motionScale;
        for (i = 0; i < chr->hdr->boneCount; i++) {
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
    ChrFcurve *link = chr->activeChannels;
    s32 i;

    while (link != 0) {
        for (i = 0; i < mode; i++) {
            if (link->repeat != 0) {
                link->repeat--;
            } else {
                s8 c = *link->cursor++;

                if (c & 0x80) {
                    s32 v = c & 0x3F;

                    if (c & 0x40) {
                        v |= *link->cursor++ << 6;
                        link->delta = v;
                    } else {
                        link->repeat = v;
                    }
                } else {
                    c = (c << 25) >> 25;
                    link->delta = c;
                }
            }
            link->previousValue = link->value;
            link->value += link->delta;
        }
        link = link->next;
    }
}

void SG_RewindChannels(Chr *chr)
{
    ChrFcurve *link;

    link = chr->activeChannels;
    if (link != 0)
    {
        do
        {
            link->savedValue = link->value;
            link->cursor = link->data;
            link->repeat = 0;
            link->value = 0U;
            link->delta = 0;
            link = link->next;
        } while (link != 0);
    }
    SG_StepChannels(chr, 1);
    link = chr->activeChannels;
    if (link != 0)
    {
        do
        {
            link->previousValue = link->savedValue;
            link = link->next;
        } while (link != 0);
    }
    chr->channelFrame = 1;
}

void Ch_MotionRemappingFcurve(Chr *chr, int d)
{
    int i;
    ChrFcurve *p;

    if (chr->activeChannels != 0) {
        chr->activeChannels = (ChrFcurve *)((uptr)chr->activeChannels + d);
        p = chr->channels;
        for (i = 0; i < chr->hdr->boneCount * 9; i++, p++) {
            if (p->next != 0) {
                p->next = (ChrFcurve *)((uptr)p->next + d);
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
    ChrFcurve *head;
    ChrFcurve *p;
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
        chr->motionFps = fps;
        data = (u16 *)((u8 *)hdr + data_off);
    }
    bits_left = 0;
    cur_bits = 0;
    head = 0;
    p = chr->channels;
    if (hdr->eventCount != 0) {
        chr->eventCount = hdr->eventCount;
        chr->events = (ChrMotionEvent *)((u8 *)hdr + hdr->eventsOffset);
    } else {
        chr->events = 0;
    }
    if (chr->hdr->boneCount < bones) {
        bones = chr->hdr->boneCount;
    }
    for (i = 0; i < bones * 9; i++, p++) {
        if (bits_left == 0) {
            cur_bits = *bits++;
            bits_left = 32;
        }
        p->kind = cur_bits & 3;
        switch (p->kind) {
        case 0:
            p->target = 0;
            break;
        case 1:
            p->target = 0x1000;
            break;
        case 2:
            p->target = *data++;
            break;
        case 3:
            p->isAngle = (i % 9) < 3;
            p->repeat = 0;
            p->value = 0;
            p->delta = 0;
            p->data = (s8 *)(data + 1);
            p->cursor = (s8 *)(data + 1);
            p->next = head;
            head = p;
            data += (s16)*data / 2;
            break;
        }
        p->changed = 1;
        cur_bits >>= 2;
        bits_left--;
    }
    chr->activeChannels = head;
    SG_StepChannels(chr, 1);
    p = chr->activeChannels;
    while (p != 0) {
        p->previousValue = p->value;
        p = p->next;
    }
    chr->channelFrame = 1;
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
        int d_ = (q)->target - (q)->current;    \
        if (d_ != 0) {                          \
            (q)->current += d_ / (n);           \
        }                                       \
    }

void Ch_MotionCalcHokan(Chr *chr, int n)
{
    ChrFcurve *p;
    int i;

    if ((int)(chr->flags.raw >> CHR_FLAG_HOKAN_ACTIVE) & 1) {
        for (p = chr->activeChannels; p != 0; p = p->next) {
            if (p->isAngle != 0) {
                p->current = _ch_HokanAngle(p->current, p->target, n);
            } else {
                HOKAN_LIN(p, n);
            }
            p->changed = 1;
        }
    } else {
        for (i = 0, p = chr->channels; i < chr->hdr->boneCount; i++, p += 9) {
            p[0].current = _ch_HokanAngle(p[0].current, p[0].target, n);
            p[1].current = _ch_HokanAngle(p[1].current, p[1].target, n);
            p[2].current = _ch_HokanAngle(p[2].current, p[2].target, n);
            HOKAN_LIN(&p[3], n);
            HOKAN_LIN(&p[4], n);
            HOKAN_LIN(&p[5], n);
            HOKAN_LIN(&p[6], n);
            HOKAN_LIN(&p[7], n);
            HOKAN_LIN(&p[8], n);
            p[0].changed = p[1].changed = p[2].changed = p[3].changed = p[4].changed = p[5].changed = p[6].changed = p[7].changed = p[8].changed = 1;
        }
        if (n == 1) {
            chr->flags.raw |= (1 << CHR_FLAG_HOKAN_ACTIVE);
        }
    }
}

void Ch_MotionSetLoop(Chr *chr, int v)
{
    chr->vm.nextLoop = v;
}

s16 Ch_MotionGetLoop(Chr *chr)
{
    CH_CHECK(g_ChAnim, chr, 399);
    return chr->vm.loopsLeft;
}

s8 Ch_GetWaitMotion(Chr *chr)
{
    return chr->vm.waitMotion;
}

s32 Ch_IncrementFrame(Chr *chr)
{
    s32 end;

    if (chr->motionFrame < 0) {
        chr->motionFrame = 0;
    }
    end = chr->vm.frameEnd;
    if (((chr->motionFrame + chr->currentStep + 0x1FF) >> 8) > ((end + 1) >> 8)) {
        if (chr->vm.loopsLeft == 1) {
            chr->vm.playing = 0;
            chr->motionFrame = end & 0xFFFFFF00U;
            return 1;
        }
    }
    while (chr->motionFrame > end) {
        if (chr->vm.loopsLeft != 0) {
            if (--chr->vm.loopsLeft != 0) {
                chr->motionFrame -= chr->vm.frameLength;
            } else {
                chr->motionFrame = end & 0xFFFFFF00U;
                chr->vm.playing = 0;
                chr->frameStep = 0;
                return 1;
            }
        } else {
            if (chr->vm.frameLength == 0) {
                chr->motionFrame = chr->vm.frameStart;
                return 1;
            }
            chr->motionFrame -= chr->vm.frameLength;
        }
    }
    return 0;
}

void Ch_MotionApply(Chr *chr)
{
    s32 f74C = chr->motionFrame;
    s32 frame = (f74C + 0x1FF) >> 8;
    s32 end = (chr->vm.frameEnd + 1) >> 8;
    s32 diff;
    ChrFcurve *link;

    chr->appliedFrame = f74C;
    if (frame > end) {
        if (chr->vm.loopsLeft == 1) {
            frame = end;
        } else {
            frame -= chr->vm.frameLength >> 8;
        }
    }
    diff = frame - chr->channelFrame;
    if (diff < 0) {
        SG_RewindChannels(chr);
        diff = frame - 1;
    }
    if (chr->channelFrame < frame) {
        SG_StepChannels(chr, diff);
        chr->channelFrame += diff;
    }
    f74C &= 0xFF;
    link = chr->activeChannels;
    if (f74C != 0) {
        while (link != 0) {
            if (link->isAngle != 0) {
                s32 a = link->previousValue;
                s32 b = link->value;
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
                link->target = a + ((d * f74C) >> 8);
            } else {
                link->target = link->previousValue + (((link->value - link->previousValue) * f74C) >> 8);
            }
            link = link->next;
        }
    } else {
        while (link != 0) {
            link->target = link->value;
            link = link->next;
        }
    }
}

void Ch_MotionSetupFcurve(Chr *chr, void *arg);

int Ch_SetMotionSeq(Chr *chr, void *arg, s32 id, s32 x, s32 y)
{
    ChrVm *vm = &chr->vm;

    chr->motionFps = 0x1E00;
    Ch_MotionSetupFcurve(chr, arg);
    vm->frameStart = x;
    if (y < 0) {
        y = *(s16 *)arg << 8;
    }
    vm->frameLength = y - x;
    vm->frameEnd = y - 1;
    if (vm->nextLoop == -1) {
        vm->loopsLeft = id;
    } else {
        vm->loopsLeft = vm->nextLoop;
    }
    vm->nextLoop = -1;
    chr->frameStep = 0x100;
    chr->motionFrame = vm->frameStart;
    chr->hokanFrames = vm->hokanFrames;
    if (chr->hokanFrames == 0) {
        chr->hokanFrames = 1;
    }
    chr->flags.raw &= ~(1L << CHR_FLAG_HOKAN_ACTIVE);
    vm->playing = 1;
    NO_RESULT;
}

void Ch_AnimCopy2(Chr *chr)
{
    float scale = chr->param->motionScale;
    s32 remap_cnt = 0;
    ChrFcurve *p;
    s32 i;

    p = chr->channels;
    if (chr->boneRemap != 0) {
        remap_cnt = chr->boneRemap->count;
    }
    for (i = 0; i < chr->hdr->boneCount; i++, p += 9) {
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
        if (p[0].changed != 0) {
            p[0].changed = 0;
            bone->rotation[0] = wrapMotionAngle((float)p[0].current * 3.141592f * (1.0f / 2048.0f));
        }
        if (p[1].changed != 0) {
            p[1].changed = 0;
            bone->rotation[1] = wrapMotionAngle((float)p[1].current * 3.141592f * (1.0f / 2048.0f));
        }
        if (p[2].changed != 0) {
            p[2].changed = 0;
            bone->rotation[2] = wrapMotionAngle((float)p[2].current * 3.141592f * (1.0f / 2048.0f));
        }
        if (p[3].changed != 0) {
            p[3].changed = 0;
            bone->translation[0] = (float)p[3].current * scale;
        }
        if (p[4].changed != 0) {
            p[4].changed = 0;
            bone->translation[1] = (float)p[4].current * scale;
        }
        if (p[5].changed != 0) {
            p[5].changed = 0;
            bone->translation[2] = (float)p[5].current * scale;
        }
        if (p[6].changed != 0) {
            p[6].changed = 0;
            bone->scale[0] = (float)p[6].current * (1.0f / 4096.0f);
        }
        if (p[7].changed != 0) {
            p[7].changed = 0;
            bone->scale[1] = (float)p[7].current * (1.0f / 4096.0f);
        }
        if (p[8].changed != 0) {
            p[8].changed = 0;
            bone->scale[2] = (float)p[8].current * (1.0f / 4096.0f);
        }
    }
}

int Ch_SysGetKeepSpeed(void)
{
    return Sg_GetKeepFps();
}

void Ch_SysSetKeepSpeed(int a)
{
    Sg_SetKeepFps(a);
}

s32 Ch_SetKeepFps(Chr *chr, s32 v)
{
    s32 old = FLAGS_BIT(chr, CHR_FLAG_KEEP_FPS);

    FLAGS_SET(chr, CHR_FLAG_KEEP_FPS, v);
    return old;
}

s32 Ch_GetKeepFps(Chr *chr)
{
    return FLAGS_BIT(chr, CHR_FLAG_KEEP_FPS);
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

static inline void Ch_ApplyMotionFrame(Chr *chr)
{
    Ch_MotionApply(chr);
    Ch_MotionCalcHokan(chr, chr->hokanFrames);
    Ch_AnimCopy2(chr);
    if (chr->hokanFrames >= 2) {
        chr->hokanFrames--;
        if (chr->hokanFrames <= 0) {
            chr->hokanFrames = 1;
        }
    }
}

void Ch_Anim(Chr *chr, s32 apply)
{
    s32 step;
    ChrSlot *src;
    ChrSlot *dst;

    if (FLAGS_BIT(chr, CHR_FLAG_CLIP_MOTION)) {
        if (chr->motionClip == 0) {
            return;
        }
        if (!FLAGS_BIT(chr, CHR_FLAG_RAW_CLIP)) {
            Ch_IncrementFrame(chr);
            step = (chr->frameStep * chr->motionSpeed) >> 8;
            step = step * chr->motionFps / 0x1E00;
            if (g_ChrMotionHalf != 0) {
                step /= 2;
            }
            Ch_ApplyMotionFrame(chr);
            chr->motionFrame += step;
        } else {
            s32 n;

            step = chr->frameStep;
            if (g_ChrMotionHalf != 0) {
                step /= 2;
            }
            chr->motionFrame += step;
            while (chr->motionFrame >= chr->motionClip->frameCount << 8) {
                chr->motionFrame -= chr->motionClip->frameCount << 8;
            }
            while (chr->motionFrame < 0) {
                chr->motionFrame += chr->motionClip->frameCount << 8;
            }
            n = (chr->motionFrame >> 8) + 1;
            while (n >= chr->motionClip->frameCount) {
                n -= chr->motionClip->frameCount;
            }
            while (n < 0) {
                n += chr->motionClip->frameCount;
            }
            SG_ApplyRawClip(chr, chr->motionClip->samples, chr->motionFrame, n);
        }
    } else if (chr->vm.pc != 0) {
        step = (chr->frameStep * chr->motionSpeed) >> 8;
        step = step * chr->motionFps / 0x1E00;
        if (FLAGS_BIT(chr, CHR_FLAG_KEEP_FPS)) {
            if (Sg_GetKeepFps() != 0) {
                step = (u32)(step * g_SgFrameStepFixed) >> 8;
            }
        }
        chr->currentStep = step;
        Ch_SeqFrame(chr);
        if (g_ChrMotionHalf != 0) {
            step /= 2;
        }
        if (apply != 0) {
            Ch_ApplyMotionFrame(chr);
        }
        chr->motionFrame += step;
    }
    if (chr->bindTarget != 0) {
        if ((u32)(chr->id - 0x403D) < 5) {
            src = &chr->bindTarget->slots[9];
            dst = &chr->slots[1];
            *(BoneQ16 *)&dst->rotation[0] = *(BoneQ16 *)&src->rotation[0];
            dst = &chr->slots[2];
            src = &chr->bindTarget->slots[10];
            *(BoneQ16 *)&dst->rotation[0] = *(BoneQ16 *)&src->rotation[0];
            dst = &chr->slots[3];
            src = &chr->bindTarget->slots[11];
            *(BoneQ16 *)&dst->rotation[0] = *(BoneQ16 *)&src->rotation[0];
        }
    }
}
