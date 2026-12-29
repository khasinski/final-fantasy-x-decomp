/* tu_007 0x106dc8-0x1074a8: low; ~Ch (config/tu_map.tsv) */
/* Two groups of character helpers. The first plays the sound of a motion event: footsteps, with the step effect
 * placed at the lower foot, and other motion and event sounds through SndKickFoot, or a sound effect of the battle
 * character. The second binds a character to a bone of another one, with offset and scale, and returns the matrix,
 * position or parent of a bone. The binding is applied by Ch_CalcElement in ch_calc.c. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/chr_motion_names.h"

void Ch_SoundSetId(Chr *chr, int vArg)
{
    s8 v = vArg;
    chr->soundId = v;
}

struct Chr;
void op_et_bindeff2_walk(Chr *chr, void *pos, int a, int b);

void Ch_SoundFootEffect(Chr *chr)
{
    float a[4];
    float b[4];

    Ch_OptposGet(chr, 8, a);
    Ch_OptposGet(chr, 7, b);
    if (a[1] > b[1]) {
        op_et_bindeff2_walk(chr, a, 0, 0);
    } else {
        op_et_bindeff2_walk(chr, b, 0, 0);
    }
}

/* A view of Chr with the counters that alternate the sounds of an event. */
typedef struct ChrSeView {
    u8 pad000[0x190];
    s8 soundId;
    u8 pad191[7];
    s32 battleChrNum;
    u8 pad19C[4];
    struct {
        u64 pad0 : 29;
        u32 bit29 : 1;
    } flagBits;
    u8 pad1A8[0x830 - 0x1A8];
    struct {
        u64 pad0 : 32;
        u32 footstep : 2;
        u32 landing : 1;
        u32 swim : 2;
    } variants;
} ChrSeView;

void SndKickFoot(int a, int b, int c, int d);
int MsChrSEplayMotion(s32 a, s32 b);

#ifdef FFX_TARGET_OPM
extern char g_ChSoundSwimFmt[], g_ChSoundEventFmt[];
void DebugPrintf(char *fmt, ...);
#endif

void Ch_Sound(Chr *chr, s32 event)
{
    ChrSeView *v = (ChrSeView *)chr;
    s32 kind = event & 0xFF;
    s32 group = (event >> 8) & 0xFF;
    s32 cnt = 0;

    if (group == 0) {
        switch (kind) {
        case 1:
            SndKickFoot(1, v->soundId, Ch_IdGetSound(chr), v->variants.footstep++);
            Ch_SoundFootEffect(chr);
            break;
        case 2:
            SndKickFoot(0, v->soundId, Ch_IdGetSound(chr), v->variants.footstep++);
            Ch_SoundFootEffect(chr);
            break;
        case 10:
        case 11:
            SndKickFoot(0, v->soundId, Ch_IdGetSound(chr), v->variants.footstep++);
            break;
        case 3:
            SndKickFoot(4, v->soundId, Ch_IdGetSound(chr), v->variants.landing++);
            break;
        case 4:
#ifdef FFX_TARGET_OPM
            if (Ch_GetDumpMotEv()) {
                DebugPrintf(g_ChSoundSwimFmt, chr->name, g_SgFrameCount, v->flagBits.bit29 ? '2' : '1',
                            v->soundId, Ch_IdGetSound(chr), v->variants.swim);
            }
#else
            Ch_GetDumpMotEv();
#endif
            if (v->flagBits.bit29 != 0) {
                SndKickFoot(3, v->soundId, Ch_IdGetSound(chr), v->variants.swim++);
            } else {
                SndKickFoot(2, v->soundId, Ch_IdGetSound(chr), v->variants.swim++);
            }
            break;
        case 5:
            SndKickFoot(5, v->soundId, Ch_IdGetSound(chr), 0);
            break;
        case 17:
            cnt++;
        case 16:
            cnt++;
        case 15:
            cnt++;
        case 14:
            cnt++;
        case 13:
            cnt++;
        case 12:
            cnt += 2;
#ifdef FFX_TARGET_OPM
            if (Ch_GetDumpMotEv()) {
                DebugPrintf(g_ChSoundEventFmt, chr->name, g_SgFrameCount, v->soundId, cnt);
            }
#else
            Ch_GetDumpMotEv();
#endif
            SndKickFoot(0xFF, v->soundId, 0, cnt);
            break;
        }
    } else if (group == 1) {
        MsChrSEplayMotion(v->battleChrNum, kind);
        if (kind == 6) {
            Ch_SoundFootEffect(chr);
        }
    }
}

void Ch_BindToElemDirect(Chr *chr, Chr *other, s32 v)
{
    float *p;

    chr->bindTarget = other;
    if (other) {
        chr->bindTargetId = other->eventCharId;
    } else {
        chr->bindTargetId = -1;
    }
    chr->bindElement = v;
    p = chr->bindOffset;
    p[0] = p[1] = p[2] = 0.0f;
    chr->bindOffset[3] = 1.0f;
}

void Ch_BindToElemDirectOfs(Chr *chr, Chr *other, s32 v, float x, float y, float z)
{
    chr->bindTarget = other;
    if (other) {
        chr->bindTargetId = other->eventCharId;
    } else {
        chr->bindTargetId = -1;
    }
    chr->bindElement = v;
    chr->bindOffset[0] = x * 100.0f * chr->param->motionScale;
    chr->bindOffset[1] = y * 100.0f * chr->param->motionScale;
    chr->bindOffset[2] = z * 100.0f * chr->param->motionScale;
    chr->bindOffset[3] = 1.0f;
}

void Ch_BindSetScale(Chr *chr, float v)
{
    chr->bindScale = v;
}

void Ch_BindToElem(Chr *chr, Chr *target, s32 v)
{
    chr->bindTarget = target;
    if (target) {
        chr->bindTargetId = target->eventCharId;
        Ch_ElemGetAttr(target, v, &chr->bindElement, chr->bindOffset);
    } else {
        chr->bindTargetId = -1;
    }
}

void Ch_ElemGetMatrix(Chr *chr, int i, void *dst)
{
    ChrSlot *s = &chr->slots[i];

    if (dst) {
        sceVu0MulMatrix(dst, chr->rootBone.matrix10, s->baseMatrix);
    }
}

void *Ch_ElemGetBaseMatrix(Chr *chr, s32 i, void *src)
{
    ChrSlot *slot = &chr->slots[i];
    void *dst;

    if (src) {
        dst = &slot->baseMatrix;
        sceVu0CopyMatrix(src, dst);
    } else {
        dst = &slot->baseMatrix;
    }
    return dst;
}

void *Ch_GetRootGlobalMatrix(Chr *chr, void *src)
{
    void *dst;

    if (src) {
        dst = &chr->rootBone.matrix10;
        sceVu0CopyMatrix(src, dst);
    } else {
        dst = &chr->rootBone.matrix10;
    }
    return dst;
}

void *Ch_GetRootLightMatrix(Chr *chr, void *src)
{
    void *dst;

    if (src) {
        dst = &chr->rootBone.matrix50;
        sceVu0CopyMatrix(src, dst);
    } else {
        dst = &chr->rootBone.matrix50;
    }
    return dst;
}

s32 Ch_ElemGetParent(Chr *chr, s32 i)
{
    return chr->slots[i].parent->index;
}

void Ch_ElemGetPos(Chr *chr, int bone, Vec4 *in, Vec4 *out)
{
    float matrix[4][4];
    sceVu0MulMatrix(matrix, chr->rootBone.matrix10, chr->slots[bone].baseMatrix);
    if (in != 0) {
        sceVu0ApplyMatrix(out, matrix, in);
    } else {
        out->x = matrix[3][0];
        out->y = matrix[3][1];
        out->z = matrix[3][2];
    }
}
