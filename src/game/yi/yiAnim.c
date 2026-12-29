/* tu_134 0x187260-0x188d98: low; ~yiAnimInfo_init (config/tu_map.tsv) */
/* Animation of the map objects. Up to 64 running animations move or turn a map object by key frames, set its morph
 * weight or texture offset, fix it to a bone of a character, or pick the frame of a texture animation. The default
 * animations of a map are attached after it is loaded, others by the Atel script. The main loop updates all of them
 * once per frame; the time comes from the frame or the vblank counter. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"

void yiHermiteVec4(float t, float *p0, float *p1, float *m0, float *m1, float *out) {
    float t2 = t * t;
    float h00 = (t - 1.0f) * (t - 1.0f) * (2.0f * t + 1.0f);
    float h01 = t2 * (3.0f - 2.0f * t);
    float h10 = (1.0f - t) * (1.0f - t) * t;
    float h11 = (t - 1.0f) * t2;
    int i;
    for (i = 0; i < 4; i++) {
        out[i] = p0[i] * h00 + p1[i] * h01 + m0[i] * h10 + m1[i] * h11;
    }
}

void yiHermiteVec2(float t, float *p0, float *p1, float *m0, float *m1, float *out) {
    float t2 = t * t;
    float h00 = (t - 1.0f) * (t - 1.0f) * (2.0f * t + 1.0f);
    float h01 = t2 * (3.0f - 2.0f * t);
    float h10 = (1.0f - t) * (1.0f - t) * t;
    float h11 = (t - 1.0f) * t2;
    int i;
    for (i = 0; i < 2; i++) {
        out[i] = p0[i] * h00 + p1[i] * h01 + m0[i] * h10 + m1[i] * h11;
    }
}

float yiLerpFloat(float t, float a, float b) {
    return (b - a) * t + a;
}

void yiLerpVec4(float t, float *a, float *b, float *out) {
    int i;

    for (i = 0; i < 4; i++) {
        out[i] = (b[i] - a[i]) * t + a[i];
    }
}

void yiLerpVec2(float *a, float *b, float *out, float t) {
    int i;

    for (i = 0; i < 2; i++) {
        out[i] = (b[i] - a[i]) * t + a[i];
    }
}

void yiKeyFrameWrapAngles(float *v)
{
    double current;
    const double period = 6.283185307179586;
    int i;

    for (i = 0; i < 4; i++) {
        if (v[i] > 3.141592653589793) {
            int count = (int)(v[i] / period) + 1;
            current = v[i];
            v[i] = current - (float)count * period;
        }
        if (v[i] < -3.141592653589793) {
            int count = (int)(v[i] / period) + 1;
            current = v[i];
            v[i] = current + (float)count * period;
        }
    }
}

void yiAnimEnt_Clear(YiAnimEnt *o) {
    o->flags = 0;
    o->loop = 0;
    o->type = 0;
    o->keyStart = 0;
    o->sampleTime = 0;
    o->targetId = 0;
    o->animIndex = 0;
    o->keyIndex = 0;
    o->interpKey = 0;
}

extern s32 g_YiUseVCount; /* != 0: animation timing follows the vblank counter (Sg_GetKeepFps) */

int yiAnimInfo_init(YiAnimInfo *info) {
    u32 *headers;
    u32 *keys;
    u32 *counts;
    u32 *d;
    u32 *e;
    u32 *headerBase;
    u32 *keyBase;
    u32 *countBase;
    u32 *dBase;
    u32 *eBase;
    YiAnimEnt *entry;
    int i;

    headerBase = (u32 *)info->headers;
    keyBase = (u32 *)info->keys;
    countBase = info->keyCounts;
    dBase = info->aD0C;
    eBase = info->aE0C;
    i = 63;
    entry = info->entries;

    g_YiUseVCount = Sg_GetKeepFps();
    info->activeCount = 0;
    do {
        i--;
        yiAnimEnt_Clear(entry);
        entry++;
    } while (i >= 0);
    info->count = 0;
    e = eBase;
    d = dBase;
    counts = countBase;
    keys = keyBase;
    headers = headerBase;
    i = 63;
    do {
        *d = 0;
        i--;
        *headers = 0;
        d++;
        *keys = 0;
        headers++;
        *counts = 0;
        keys++;
        *e = 0;
        counts++;
        e++;
    } while (i >= 0);
    NO_RESULT;
}

int yiTexSwap_init(YiRenderWork *s) {
    int i, j;
    s->texSwapCount = 0;
    for (i = 0; i < 64; i++) {
        s->grp[i].flags = 0;
        s->grp[i].frame = 0;
        s->grp[i].animCount = 0;
        s->grp[i].anims[0] = 0;
        s->grp[i].anims[1] = 0;
        s->grp[i].anims[2] = 0;
        s->grp[i].anims[3] = 0;
        s->grp[i].frameCount = 0;
        for (j = 0; j < 64; j++) {
            s->grp[i].frames[j].w00 = 0;
            s->grp[i].frames[j].p04 = 0;
            s->grp[i].frames[j].packet = 0;
            s->grp[i].frames[j].qwc = 0;
        }
    }
    NO_RESULT;
}

void yiAnimAttachDefault(YiRenderWork *s) {
    u32 i;
    u32 j;

    for (i = 0; i < s->dobjCount; i++) {
        for (j = 0; j < s->ent[i].animCount; j++) {
            yiKeyFrame_attachDObj(s, i, s->ent[i].anims[j], 0);
        }
    }
    for (i = 0; i < s->texSwapCount; i++) {
        for (j = 0; j < s->grp[i].animCount; j++) {
            yiAnim_StartGroupAnim(s, i, s->grp[i].anims[j], 0);
        }
    }
}

void yiRotMatrixSeq(void *m, float *rot, u32 order) {
    if (order == 0 || order == 3) {
        sceVu0RotMatrixX(m, m, rot[0]);
    } else if (order == 4 || order == 1) {
        sceVu0RotMatrixY(m, m, rot[1]);
    } else if (order == 2 || order == 5) {
        sceVu0RotMatrixZ(m, m, rot[2]);
    }
    if (order == 1 || order == 2) {
        sceVu0RotMatrixX(m, m, rot[0]);
    } else if (order == 0 || order == 5) {
        sceVu0RotMatrixY(m, m, rot[1]);
    } else if (order == 3 || order == 4) {
        sceVu0RotMatrixZ(m, m, rot[2]);
    }
    if (order == 4 || order == 5) {
        sceVu0RotMatrixX(m, m, rot[0]);
    } else if (order == 2 || order == 3) {
        sceVu0RotMatrixY(m, m, rot[1]);
    } else if (order == 0 || order == 1) {
        sceVu0RotMatrixZ(m, m, rot[2]);
    }
}


void yiAnimSys_ClearEntries(YiRenderWork *t) {
    int i;

    t->anim.activeCount = 0;
    for (i = 63; i >= 0; i--) {
        t->anim.entries[i].flags = 0;
    }
}


u32 yiGetFCount(void);
u32 yiGetVCount(void);

int yiKeyFrame_attachDObj(void *render, int id, int animIdx, int loop)
{
    YiRenderWork *s = render;
    int i;
    u32 t;
    int key;

    if (g_YiUseVCount == 0) {
        t = yiGetFCount();
    } else {
        t = yiGetVCount();
    }
    key = 0;
    if (s->anim.headers[animIdx] == 0) {
        if (s->anim.keys[animIdx] != 0) {
            key = 1;
        } else {
            YI_BREAK();
            return 0;
        }
    }
    if ((u32)id >= s->dobjCount) {
        YI_BREAK();
        return 0;
    }
    for (i = 0; i < 0x40; i++) {
        if ((s->anim.entries[i].flags & 1) == 0) {
            s->ent[id].rotationOrder &= ~0x10000; /* bit 16 of a u16: no-op in the original too (see yiAnim_UpdateAll) */
            if (key) {
                yiAnimDetach(s, id, 5);
                s->anim.entries[i].flags = 1;
                s->anim.entries[i].loop = loop;
                s->anim.entries[i].type = 5;
                s->anim.entries[i].keyStart = t;
                s->anim.entries[i].sampleTime = t;
                s->anim.activeCount++;
                s->anim.entries[i].targetId = id;
                s->anim.entries[i].animIndex = animIdx;
                s->anim.entries[i].keyIndex = 0;
                s->anim.entries[i].interpKey = 0;
            } else {
                yiAnimDetach(s, id, s->anim.headers[animIdx]->type);
                s->anim.entries[i].flags = 1;
                s->anim.entries[i].loop = loop;
                s->anim.entries[i].type = s->anim.headers[animIdx]->type;
                s->anim.entries[i].keyStart = t;
                s->anim.entries[i].sampleTime = t;
                s->anim.entries[i].interpKey = (YiAnimInterpKey *)s->anim.headers[animIdx];
                s->anim.activeCount++;
                s->anim.entries[i].targetId = id;
                s->anim.entries[i].animIndex = animIdx;
                s->anim.entries[i].keyIndex = 0;
            }
            break;
        }
    }
    if (i >= 0x40) {
        YI_BREAK();
        return 0;
    }
    NO_RESULT;
}

int yiAnim_StartGroupAnim(void *render, int grpIdx, int animIdx, int loop)
{
    YiRenderWork *s = render;
    u32 t;
    int i;

    if (g_YiUseVCount == 0) {
        t = yiGetFCount();
    } else {
        t = yiGetVCount();
    }
    if (s->anim.headers[animIdx] == 0) {
        YI_BREAK();
        return 0;
    }
    if ((u32)grpIdx >= s->texSwapCount) {
        YI_BREAK();
        return 0;
    }
    for (i = 0; i < 0x40; i++) {
        if ((s->anim.entries[i].flags & 1) == 0) {
            s->anim.entries[i].flags = 1;
            s->anim.entries[i].loop = loop;
            s->anim.entries[i].type = s->anim.headers[animIdx]->type;
            s->anim.entries[i].keyStart = t;
            s->anim.entries[i].sampleTime = t;
            s->anim.entries[i].interpKey = (YiAnimInterpKey *)s->anim.headers[animIdx];
            s->anim.activeCount++;
            s->anim.entries[i].targetId = grpIdx;
            s->anim.entries[i].animIndex = animIdx;
            s->anim.entries[i].keyIndex = 0;
            break;
        }
    }
    if (i >= 0x40) {
        YI_BREAK();
        return 0;
    }
    NO_RESULT;
}

int yiKeyFrame_attachChrDObj(void *render, int id, sptr a, int b)
{
    YiRenderWork *s = render;
    u32 t;
    int i;

    if ((u32)id >= s->dobjCount) {
        YI_BREAK();
        return 0;
    }
    for (i = 0; i < 0x40; i++) {
        if ((s->anim.entries[i].flags & 1) && s->anim.entries[i].targetId == id) {
            return 0;
        }
    }
    if (g_YiUseVCount == 0) {
        t = yiGetFCount();
    } else {
        t = yiGetVCount();
    }
    for (i = 0; i < 0x40; i++) {
        if ((s->anim.entries[i].flags & 1) == 0) {
            s->ent[id].rotationOrder &= ~0x10000; /* bit 16 of a u16: no-op in the original too (see yiAnim_UpdateAll) */
            s->anim.entries[i].flags = 5;
            s->anim.entries[i].chr = a;
            s->anim.entries[i].loop = 0;
            s->anim.entries[i].targetId = id;
            s->anim.entries[i].element = b;
            s->anim.entries[i].animIndex = 0;
            s->anim.entries[i].type = 4;
            s->anim.entries[i].keyStart = t;
            s->anim.entries[i].sampleTime = t;
            s->anim.entries[i].keyIndex = 0;
            s->anim.entries[i].interpKey = 0;
            s->anim.activeCount++;
            break;
        }
    }
    if (i >= 0x40) {
        YI_BREAK();
        return 0;
    }
    NO_RESULT;
}

void yiAnimDetachAll(void *p, int id, int unused) {
    YiRenderWork *t = p;
    u32 seen = 0;
    int i;
    int u HOST_ONLY(= 0); /* never set: the times of a removed entry are not used */
    for (i = 0; i < 0x40; i++) {
        if ((t->anim.entries[i].flags & 1) != 0) {
            if (t->anim.entries[i].targetId == id) {
                t->anim.entries[i].keyStart = u;
                t->anim.entries[i].sampleTime = u;
                t->anim.entries[i].flags = 0;
                t->anim.activeCount--;
                t->anim.entries[i].animIndex = 0;
                t->anim.entries[i].keyIndex = 0;
                t->anim.entries[i].targetId = 0;
            }
            seen++;
            if (!(seen < t->anim.activeCount)) {
                break;
            }
        }
    }
}

void yiAnimDetach(void *p, int id, int id2) {
    YiRenderWork *t = p;
    u32 seen = 0;
    int i;
    int u HOST_ONLY(= 0); /* never set: the times of a removed entry are not used */
    for (i = 0; i < 0x40; i++) {
        if ((t->anim.entries[i].flags & 1) != 0) {
            if (t->anim.entries[i].targetId == id && t->anim.entries[i].type == id2) {
                t->anim.entries[i].keyStart = u;
                t->anim.entries[i].sampleTime = u;
                t->anim.entries[i].flags = 0;
                t->anim.activeCount--;
                t->anim.entries[i].animIndex = 0;
                t->anim.entries[i].keyIndex = 0;
                t->anim.entries[i].targetId = 0;
            }
            seen++;
            if (!(seen < t->anim.activeCount)) {
                break;
            }
        }
    }
}

void yiKeyFrameAdvanceLinked(YiRenderWork *s, YiAnimEnt *e, u32 t)
{
    if (Sg_GetPause() != 0) {
        u32 d = t - e->sampleTime;
        e->sampleTime = t;
        e->keyStart += d;
        return;
    }
    if (t < e->keyStart) {
        e->keyStart = t;
    }
    e->sampleTime = t;
    while (t >= e->interpKey->duration + e->keyStart) {
        if ((e->interpKey->flags & 1) != 0) {
            e->flags = 0;
            e->keyStart = t;
            e->sampleTime = t;
            e->animIndex = 0;
            e->keyIndex = 0;
            e->targetId = 0;
            e->interpKey = 0;
            break;
        }
        e->keyIndex++;
        if (e->keyIndex < s->anim.keyCounts[e->animIndex]) {
            e->keyStart = e->interpKey->duration + e->keyStart;
            e->sampleTime = t;
            e->interpKey = (YiAnimInterpKey *)((u8 *)e->interpKey + 0x80);
            if (e->interpKey->duration == 0) {
                break;
            }
        } else if (e->loop != 0) {
            if (t > e->interpKey->duration + e->keyStart) {
                e->keyStart = t;
                e->sampleTime = t;
                e->flags = 0;
                s->anim.activeCount--;
                e->animIndex = 0;
                e->keyIndex = 0;
                e->targetId = 0;
                e->interpKey = 0;
            }
            break;
        } else {
            e->keyStart = e->interpKey->duration + e->keyStart;
            e->sampleTime = t;
            e->interpKey = (YiAnimInterpKey *)s->anim.headers[e->animIndex];
            e->keyIndex = 0;
            if (e->interpKey->duration == 0) {
                break;
            }
        }
    }
}

void yiKeyFrame_main(YiRenderWork *s, YiAnimEnt *e, u32 t)
{
    YiAnimKey *k;

    if (Sg_GetPause() != 0) {
        u32 d = t - e->sampleTime;
        e->sampleTime = t;
        e->keyStart += d;
        return;
    }
    if (t < e->keyStart) {
        e->keyStart = t;
    }
    k = s->anim.keys[e->animIndex];
    e->sampleTime = t;
    k += e->keyIndex;
    while (t >= (k->halfDuration << 1) + e->keyStart) {
        e->keyIndex++;
        if (e->keyIndex < s->anim.keyCounts[e->animIndex]) {
            e->keyStart = (k->halfDuration << 1) + e->keyStart;
            e->sampleTime = t;
        } else if (e->loop != 0) {
            e->keyStart = t;
            e->sampleTime = t;
            e->flags = 0;
            s->anim.activeCount--;
            e->animIndex = 0;
            e->keyIndex = 0;
            e->targetId = 0;
            e->interpKey = 0;
            return;
        } else {
            e->keyStart = (k->halfDuration << 1) + e->keyStart;
            e->sampleTime = t;
            e->keyIndex = 0;
        }
    }
}


void yiAnim_UpdateAll(void *render)
{
    YiRenderWork *s = render;
    Blk64 m0;
    float m40[16];
    Blk64 m80;
    float vC0[4];
    Blk64 mD0;
    float v110[4];
    Blk64 m120;
    float v160[4];
    Blk64 m170;
    float v1B0[4];
    YiAnimEnt *e;
    YiAnimKey *key;
    u32 t;
    int i;
    int j;
    float r;
    float f;

    s->packetCursor = s->packetBuffer;
    if (g_YiUseVCount == 0) {
        t = yiGetFCount();
    } else {
        t = yiGetVCount();
    }
    /* The original masks bit 16 on u16 fields here and below (0x10000): the stores and the test fold to
       no-ops late (combine/reload), leaving the empty loop, the dead type == 3 compare and the
       constant-zero test in case 3. */
    for (i = 0; i < s->dobjCount; i++) {
        s->ent[i].rotationOrder &= ~0x10000;
    }
    for (i = 0; i < 0x40; i++) {
        e = &s->anim.entries[i];
        if (!(e->flags & 1)) {
            continue;
        }
        if (e->interpKey != 0) {
            r = (float)(e->sampleTime - e->keyStart) / (float)e->interpKey->duration;
            if (r > 1.0f) {
                r = 1.0f;
            }
        }
        if (e->type == 3) {
            s->ent[e->targetId].rotationOrder &= ~0x10000;
        }
        switch (e->type) {
        case 4:
            Ch_ElemGetMatrix((void *)e->chr, e->element, &m0);
            sceVu0UnitMatrix(m40);
            f = 1.0f / Ch_GetDataScale((void *)e->chr) * 100.0f;
            m40[0] = m40[5] = m40[10] = f;
            sceVu0MulMatrix(&m0, &m0, m40);
            *s->ent[e->targetId].matrix = m0;
            break;
        case 5:
            if (e->targetId < s->dobjCount) {
                key = &s->anim.keys[e->animIndex][e->keyIndex];
                sceVu0UnitMatrix(&m80);
                vC0[3] = 1.0f;
                for (j = 0; j < 3; j++) {
                    vC0[j] = key->rot[j];
                }
                yiRotMatrixSeq(&m80, vC0, s->ent[e->targetId].rotationOrder);
                for (j = 0; j < 3; j++) {
                    vC0[j] = key->pos[j] + s->ent[e->targetId].translation[j];
                }
                sceVu0TransMatrix(&m80, &m80, vC0);
                *s->ent[e->targetId].matrix = m80;
                yiKeyFrame_main(s, e, t);
            }
            break;
        case 0:
            if (e->targetId < s->dobjCount) {
                switch (e->interpKey->interpolation) {
                case 0:
                    yiLerpVec4(r, e->interpKey->from, e->interpKey->to, v110);
                    break;
                case 1:
                    yiHermiteVec4(r, e->interpKey->from, e->interpKey->to, e->interpKey->tangentFrom, e->interpKey->tangentTo, v110);
                    break;
                case 2:
                    sceVu0CopyVector(v110, e->interpKey->to);
                    break;
                }
                v110[3] = 1.0f;
                sceVu0CopyVector(s->ent[e->targetId].translation, v110);
                sceVu0UnitMatrix(&mD0);
                yiRotMatrixSeq(&mD0, s->ent[e->targetId].rotation, s->ent[e->targetId].rotationOrder);
                sceVu0TransMatrix(&mD0, &mD0, s->ent[e->targetId].translation);
                *s->ent[e->targetId].matrix = mD0;
                yiKeyFrameAdvanceLinked(s, e, t);
            }
            break;
        case 1:
            if (e->targetId < s->dobjCount) {
                switch (e->interpKey->interpolation) {
                case 0:
                    yiLerpVec4(r, e->interpKey->from, e->interpKey->to, v160);
                    break;
                case 1:
                    yiHermiteVec4(r, e->interpKey->from, e->interpKey->to, e->interpKey->tangentFrom, e->interpKey->tangentTo, v160);
                    break;
                case 2:
                    sceVu0CopyVector(v160, e->interpKey->to);
                    break;
                }
                v160[3] = 1.0f;
                sceVu0CopyVector(s->ent[e->targetId].rotation, v160);
                yiKeyFrameWrapAngles(s->ent[e->targetId].rotation);
                sceVu0UnitMatrix(&m120);
                yiRotMatrixSeq(&m120, s->ent[e->targetId].rotation, s->ent[e->targetId].rotationOrder);
                sceVu0TransMatrix(&m120, &m120, s->ent[e->targetId].translation);
                *s->ent[e->targetId].matrix = m120;
                yiKeyFrameAdvanceLinked(s, e, t);
            }
            break;
        case 2:
            if (e->targetId < s->dobjCount) {
                switch (e->interpKey->interpolation) {
                case 0:
                    yiLerpVec2(e->interpKey->from, e->interpKey->to, v1B0, r);
                    break;
                case 1:
                    yiHermiteVec2(r, e->interpKey->from, e->interpKey->to, e->interpKey->tangentFrom, e->interpKey->tangentTo, v1B0);
                    break;
                case 2:
                    sceVu0CopyVector(v1B0, e->interpKey->to);
                    break;
                }
                s->ent[e->targetId].uvOffset[0] = v1B0[0];
                s->ent[e->targetId].uvOffset[1] = v1B0[1];
                yiKeyFrameAdvanceLinked(s, e, t);
            }
            break;
        case 3:
            if (e->targetId < s->texSwapCount) {
                if ((e->flags & 0x10000) == 0) {
                    int idx = e->interpKey->to[0];
                    if (s->grp[e->targetId].frames[idx].packet != 0) {
                        s->grp[e->targetId].flags |= 1;
                        s->grp[e->targetId].frame = idx;
                    }
                }
                yiKeyFrameAdvanceLinked(s, e, t);
            }
            break;
        default:
            YI_BREAK();
            break;
        }
    }
}

