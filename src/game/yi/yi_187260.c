/* tu_134 0x187260-0x188d98: low; ~yiAnimInfo_init (config/tu_map.tsv) */
#define yiKeyFrame_attachChrDObj _hdr_yiKeyFrame_attachChrDObj
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"
#undef yiKeyFrame_attachChrDObj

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

void yiAnimInfo_init(YiAnimInfo *info) {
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

    g_YiUseVCount = ((int (*)(void))Sg_GetKeepFps)(); /* DEBT(TYPE): compiled against an int-returning prototype */
    info->activeCount = 0;
    do {
        i--;
        yiAnimEnt_Clear(entry);
        entry++;
    } while (i >= 0);
    info->wA08 = 0;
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
}

void yiTexSwap_init(S2ClrBig *p) {
    int i, j;
    p->e[0].w00 = 0;
    for (i = 0; i < 64; i++) {
        p->e[i].w04 = 0;
        p->e[i].w08 = 0;
        p->e[i].w0C = 0;
        p->e[i].w10 = 0;
        p->e[i].w14 = 0;
        p->e[i].w18 = 0;
        p->e[i].w1C = 0;
        p->e[i].w20 = 0;
        for (j = 0; j < 64; j++) {
            p->e[i].in[j].a = 0;
            p->e[i].in[j].b = 0;
            p->e[i].in[j].c = 0;
            p->e[i].in[j].d = 0;
        }
    }
}

void yiAnimAttachDefault(Sys597F00 *s) {
    u32 i;
    u32 j;

    for (i = 0; i < s->w687B8; i++) {
        for (j = 0; j < s->ent[i].n8C; j++) {
            yiKeyFrame_attachDObj(s, i, s->ent[i].id90[j], 0);
        }
    }
    for (i = 0; i < s->wA0108; i++) {
        for (j = 0; j < s->grp[i].n; j++) {
            yiAnim_StartGroupAnim(s, i, s->grp[i].id[j], 0);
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


typedef union {
    float f[16];
    u64 d[8];
} YiMat64;

typedef struct {
    u8 pad00[0x10];
    YiMat64 m10;
    float v50[4];
    float v60[4];
    u8 pad70[0x16];
    u16 h86;
    u8 pad88[0x10];
    float f98;
    float f9C;
    u8 padA0[0x20];
} YiDObj188450;

typedef struct {
    u8 pad00[8];
    s32 w08;
    u8 pad0C[0x10];
} YiGrpSub188450;

typedef struct {
    u32 flags;
    s32 cur;
    u8 pad08[0x18];
    YiGrpSub188450 sub[64];
} YiGrp188450;

typedef struct {
    u8 pad0[0x687B8];
    u32 w687B8;
    u8 pad687BC[4];
    YiDObj188450 dobj[0x40];
    u8 pad6B7C0[0x9F1FC - 0x6B7C0];
    YiAnimInfo anim;
    u32 wA0108;
    YiGrp188450 grp[0x40];
    u8 padBC90C[0xBCB20 - (0xA010C + 0x40 * 0x720)];
    u32 wBCB20;
    u32 wBCB24;
} YiAnimSysFull;

void yiAnimSys_ClearEntries(YiAnimSysFull *t) {
    int i;

    t->anim.activeCount = 0;
    for (i = 63; i >= 0; i--) {
        t->anim.entries[i].flags = 0;
    }
}


u32 yiGetFCount(void);
u32 yiGetVCount(void);

int yiKeyFrame_attachDObj(void *arg0, int id, int animIdx, int loop)
{
    YiAnimSysFull *s = (YiAnimSysFull *)arg0;
    int i;
    int one; /* DEBT(FAKE): constant 1 held in a variable; it is not given a register, so the else branch reloads it as `li a0,1` */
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
            BREAK();
            return 0;
        }
    }
    one = 1;
    if ((u32)id >= s->w687B8) {
        BREAK();
        return 0;
    }
    for (i = 0; i < 0x40; i++) {
        if ((s->anim.entries[i].flags & one) == 0) {
            /* DEBT(FAKE): no-op self-stores (emit no code); they keep s + 0x68000 and its constant live in v1/a0
               from the id check up to here, which shapes the choice of the hoisted loop invariants */
            s->dobj[id].h86 = s->dobj[id].h86;
            s->dobj[id].f98 = s->dobj[id].f98;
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
                yiAnimDetach(s, id, s->anim.headers[animIdx]->h8);
                s->anim.entries[i].flags = one;
                s->anim.entries[i].loop = loop;
                s->anim.entries[i].type = s->anim.headers[animIdx]->h8;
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
        BREAK();
        return 0;
    }
}

int yiAnim_StartGroupAnim(void *arg0, int grpIdx, int animIdx, int loop)
{
    YiAnimSysFull *s = (YiAnimSysFull *)arg0;
    u32 t;
    int i;

    if (g_YiUseVCount == 0) {
        t = yiGetFCount();
    } else {
        t = yiGetVCount();
    }
    if (s->anim.headers[animIdx] == 0) {
        BREAK();
        return 0;
    }
    if ((u32)grpIdx >= s->wA0108) {
        BREAK();
        return 0;
    }
    for (i = 0; i < 0x40; i++) {
        if ((s->anim.entries[i].flags & 1) == 0) {
            s->anim.entries[i].flags = 1;
            s->anim.entries[i].loop = loop;
            s->anim.entries[i].type = s->anim.headers[animIdx]->h8;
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
        BREAK();
        return 0;
    }
}

int yiKeyFrame_attachChrDObj(void *arg0, int id, sptr a, int b)
{
    YiAnimSysFull *s = (YiAnimSysFull *)arg0;
    u32 t;
    int i;

    if ((u32)id >= s->w687B8) {
        BREAK();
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
            s->dobj[id].h86 &= ~0x10000; /* bit 16 of a u16: no-op in the original too (see yiAnim_UpdateAll) */
            s->anim.entries[i].flags = 5;
            s->anim.entries[i].w0C = a;
            s->anim.entries[i].loop = 0;
            s->anim.entries[i].targetId = id;
            s->anim.entries[i].w10 = b;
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
        BREAK();
        return 0;
    }
}

int yiAnimDetachAll(void *p, int id, int unused) { /* DEBT(TYPE): funcs.h declares int and a third argument the body ignores */
    YiAnimSysFull *t = p;
    u32 seen = 0;
    int i;
    int u;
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

int yiAnimDetach(void *p, int id, int id2) { /* DEBT(TYPE): funcs.h declares int; the body leaves v0 undefined */
    YiAnimSysFull *t = p;
    u32 seen = 0;
    int i;
    int u;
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

void yiKeyFrameAdvanceLinked(YiAnimSysFull *s, YiAnimEnt *e, u32 t)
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
    while (t >= e->interpKey->w04 + e->keyStart) {
        if ((e->interpKey->h00 & 1) != 0) {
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
            e->keyStart = e->interpKey->w04 + e->keyStart;
            e->sampleTime = t;
            e->interpKey = (YiAnimInterpKey *)((u8 *)e->interpKey + 0x80);
            if (e->interpKey->w04 == 0) {
                break;
            }
        } else if (e->loop != 0) {
            if (t > e->interpKey->w04 + e->keyStart) {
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
            e->keyStart = e->interpKey->w04 + e->keyStart;
            e->sampleTime = t;
            e->interpKey = (YiAnimInterpKey *)s->anim.headers[e->animIndex];
            e->keyIndex = 0;
            if (e->interpKey->w04 == 0) {
                break;
            }
        }
    }
}

void yiKeyFrame_main(YiAnimSysFull *s, YiAnimEnt *e, u32 t)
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
    while (t >= (k->w04 << 1) + e->keyStart) {
        e->keyIndex++;
        if (e->keyIndex < s->anim.keyCounts[e->animIndex]) {
            e->keyStart = (k->w04 << 1) + e->keyStart;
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
            e->keyStart = (k->w04 << 1) + e->keyStart;
            e->sampleTime = t;
            e->keyIndex = 0;
        }
    }
}

void sceVu0TransMatrix(void *d, void *a, void *b);

void yiAnim_UpdateAll(void *arg0)
{
    YiAnimSysFull *s = arg0;
    YiMat64 m0;
    float m40[16];
    YiMat64 m80;
    float vC0[4];
    YiMat64 mD0;
    float v110[4];
    YiMat64 m120;
    float v160[4];
    YiMat64 m170;
    float v1B0[4];
    YiAnimEnt *e;
    YiAnimKey *key;
    u32 t;
    int i;
    int j;
    float r;
    float f;

    s->wBCB24 = s->wBCB20;
    if (g_YiUseVCount == 0) {
        t = yiGetFCount();
    } else {
        t = yiGetVCount();
    }
    /* The original masks bit 16 on u16 fields here and below (0x10000): the stores and the test fold to
       no-ops late (combine/reload), leaving the empty loop, the dead type == 3 compare and the
       constant-zero test in case 3. */
    for (i = 0; i < s->w687B8; i++) {
        s->dobj[i].h86 &= ~0x10000;
    }
    for (i = 0; i < 0x40; i++) {
        e = &s->anim.entries[i];
        if (!(e->flags & 1)) {
            continue;
        }
        if (e->interpKey != 0) {
            r = (float)(e->sampleTime - e->keyStart) / (float)e->interpKey->w04;
            if (r > 1.0f) {
                r = 1.0f;
            }
        }
        if (e->type == 3) {
            s->dobj[e->targetId].h86 &= ~0x10000;
        }
        switch (e->type) {
        case 4:
            Ch_ElemGetMatrix((void *)e->w0C, e->w10, &m0);
            sceVu0UnitMatrix(m40);
            f = 1.0f / Ch_GetDataScale((void *)e->w0C) * 100.0f;
            m40[0] = m40[5] = m40[10] = f;
            sceVu0MulMatrix(&m0, &m0, m40);
            *(YiMat64 *)&s->dobj[e->targetId].m10 = m0;
            break;
        case 5:
            if (e->targetId < s->w687B8) {
                key = &s->anim.keys[e->animIndex][e->keyIndex];
                sceVu0UnitMatrix(&m80);
                vC0[3] = 1.0f;
                for (j = 0; j < 3; j++) {
                    vC0[j] = key->rot[j];
                }
                yiRotMatrixSeq(&m80, vC0, s->dobj[e->targetId].h86);
                for (j = 0; j < 3; j++) {
                    vC0[j] = key->pos[j] + s->dobj[e->targetId].v60[j];
                }
                sceVu0TransMatrix(&m80, &m80, vC0);
                *(YiMat64 *)&s->dobj[e->targetId].m10 = m80;
                yiKeyFrame_main(s, e, t);
            }
            break;
        case 0:
            if (e->targetId < s->w687B8) {
                switch (e->interpKey->h02) {
                case 0:
                    yiLerpVec4(r, e->interpKey->f30, e->interpKey->f40, v110);
                    break;
                case 1:
                    yiHermiteVec4(r, e->interpKey->f30, e->interpKey->f40, e->interpKey->f10, e->interpKey->f20, v110);
                    break;
                case 2:
                    sceVu0CopyVector(v110, e->interpKey->f40);
                    break;
                }
                v110[3] = 1.0f;
                sceVu0CopyVector(s->dobj[e->targetId].v60, v110);
                sceVu0UnitMatrix(&mD0);
                yiRotMatrixSeq(&mD0, s->dobj[e->targetId].v50, s->dobj[e->targetId].h86);
                sceVu0TransMatrix(&mD0, &mD0, s->dobj[e->targetId].v60);
                *(YiMat64 *)&s->dobj[e->targetId].m10 = mD0;
                yiKeyFrameAdvanceLinked(s, e, t);
            }
            break;
        case 1:
            if (e->targetId < s->w687B8) {
                switch (e->interpKey->h02) {
                case 0:
                    yiLerpVec4(r, e->interpKey->f30, e->interpKey->f40, v160);
                    break;
                case 1:
                    yiHermiteVec4(r, e->interpKey->f30, e->interpKey->f40, e->interpKey->f10, e->interpKey->f20, v160);
                    break;
                case 2:
                    sceVu0CopyVector(v160, e->interpKey->f40);
                    break;
                }
                v160[3] = 1.0f;
                sceVu0CopyVector(s->dobj[e->targetId].v50, v160);
                yiKeyFrameWrapAngles(s->dobj[e->targetId].v50);
                sceVu0UnitMatrix(&m120);
                yiRotMatrixSeq(&m120, s->dobj[e->targetId].v50, s->dobj[e->targetId].h86);
                sceVu0TransMatrix(&m120, &m120, s->dobj[e->targetId].v60);
                *(YiMat64 *)&s->dobj[e->targetId].m10 = m120;
                yiKeyFrameAdvanceLinked(s, e, t);
            }
            break;
        case 2:
            if (e->targetId < s->w687B8) {
                switch (e->interpKey->h02) {
                case 0:
                    yiLerpVec2(e->interpKey->f30, e->interpKey->f40, v1B0, r);
                    break;
                case 1:
                    yiHermiteVec2(r, e->interpKey->f30, e->interpKey->f40, e->interpKey->f10, e->interpKey->f20, v1B0);
                    break;
                case 2:
                    sceVu0CopyVector(v1B0, e->interpKey->f40);
                    break;
                }
                s->dobj[e->targetId].f98 = v1B0[0];
                s->dobj[e->targetId].f9C = v1B0[1];
                yiKeyFrameAdvanceLinked(s, e, t);
            }
            break;
        case 3:
            if (e->targetId < s->wA0108) {
                if ((e->flags & 0x10000) == 0) {
                    int idx = e->interpKey->f40[0];
                    if (s->grp[e->targetId].sub[idx].w08 != 0) {
                        s->grp[e->targetId].flags |= 1;
                        s->grp[e->targetId].cur = idx;
                    }
                }
                yiKeyFrameAdvanceLinked(s, e, t);
            }
            break;
        default:
            BREAK();
            break;
        }
    }
}

