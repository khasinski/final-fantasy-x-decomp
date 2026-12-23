/* tu_039 0x120cf8-0x1229d0: low; ~Ch (config/tu_map.tsv) */
#include "common.h"
#include "ffx/id_map.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

float Sg_IdGetZoom(void)
{
    return g_SgIdScale;
}

GuideSrc *Sg_IdGetPtr(void)
{
    return g_SgIdMapPtr;
}

extern s32 g_SgIdTriangleCount;
void Sg_IdSetPtr(GuideSrc *map) {
    Chr *chr;

    g_SgIdMapPtr = map;
    if (map != 0) {
        GuideGrp *group = DISC_PTR(GuideGrp, map->grp);
        g_SgIdTriangleCount = group->ntri;
        g_SgIdTriangles = DISC_PTR(GuideTri, group->tri);
        g_SgIdVertices = DISC_PTR(GuideVtx, map->vtx);
        g_SgIdScale = map->scale / 10.0f;
    } else {
        g_SgIdTriangleCount = 0;
        g_SgIdTriangles = 0;
        g_SgIdVertices = 0;
        g_SgIdScale = 1.0f;
    }
    for (chr = g_ChrPool; chr != g_ChrPool + g_ChrPoolCount; chr++) {
        if (chr->active != 0) {
            chr->u828.s.triangleIndex = -1;
        }
    }
}

void sceVu0OuterProduct(void *a, void *b, void *c);

void Sg_CalcTriangleNormal(GuideVtx *v0, GuideVtx *v1, GuideVtx *v2, float *normal)
{
    float d1[4];
    float d2[4];
    float n[4];

    d1[0] = v1->x - v0->x;
    d1[1] = v1->y - v0->y;
    d1[2] = v1->z - v0->z;
    d2[0] = v2->x - v0->x;
    d2[1] = v2->y - v0->y;
    d2[2] = v2->z - v0->z;
    sceVu0OuterProduct(n, d2, d1);
    sceVu0Normalize(normal, n);
}

int Sg_IdGetNormal(float *a, int i)
{
    GuideTri *t = g_SgIdTriangles;
    GuideTri *e;
    int pad[2]; /* DEBT(PADDING): unused 16-byte frame slot in the original */

    if (t == 0) {
        return -1;
    }
    if (i == -1) {
        return -1;
    }
    e = &t[i];
    Sg_CalcTriangleNormal(&g_SgIdVertices[e->v[0]], &g_SgIdVertices[e->v[1]], &g_SgIdVertices[e->v[2]], a);
    return 0;
}

float Sg_IdGetHeight(float *a, int i)
{
    GuideTri *t = g_SgIdTriangles;
    GuideTri *e;
    GuideVtx *p;
    float v[4];
    float n[4];

    if (t == 0) {
        return 0.0f;
    }
    if (i == -1) {
        return 0.0f;
    }
    e = &t[i];
    Sg_CalcTriangleNormal(&g_SgIdVertices[e->v[0]], &g_SgIdVertices[e->v[1]], &g_SgIdVertices[e->v[2]], n);
    p = (GuideVtx *)(e->v[0] * sizeof(*p) + (uptr)g_SgIdVertices);
    v[0] = p->x;
    v[1] = p->y;
    v[2] = p->z;
    return ((v[0] * n[0] + v[1] * n[1] + v[2] * n[2]) - (a[0] * n[0] + a[2] * n[2])) / n[1];
}

s32 Sg_IdFindTriangle(float *pos)
{
    GuideTri *poly;
    GuideVtx *verts;
    s32 best;
    s32 last;
    s32 best_y;
    s32 i;
    GuideVtx *v[3];

    if (g_SgIdTriangles == 0) {
        return -1;
    }
    verts = g_SgIdVertices;
    poly = g_SgIdTriangles;
    best = -1;
    last = -1;
    best_y = 0;
    for (i = 0; i < g_SgIdTriangleCount; i++, poly++) {
        v[0] = &verts[poly->v[0]];
        v[1] = &verts[poly->v[1]];
        v[2] = &verts[poly->v[2]];
        if ((float)(v[0]->z - v[1]->z) * pos[0] + (float)(v[1]->x - v[0]->x) * pos[2] + (float)(v[0]->x * v[1]->z) - (float)(v[1]->x * v[0]->z) > 0.0f) {
            continue;
        }
        if ((float)(v[1]->z - v[2]->z) * pos[0] + (float)(v[2]->x - v[1]->x) * pos[2] + (float)(v[1]->x * v[2]->z) - (float)(v[2]->x * v[1]->z) > 0.0f) {
            continue;
        }
        if ((float)(v[2]->z - v[0]->z) * pos[0] + (float)(v[0]->x - v[2]->x) * pos[2] + (float)(v[2]->x * v[0]->z) - (float)(v[0]->x * v[2]->z) > 0.0f) {
            continue;
        }
        last = i;
        {
            s32 y = (s32)Sg_IdGetHeight(pos, last);
            if ((float)y < pos[1]) {
                continue;
            }
            if (best == -1 || y < best_y) {
                best_y = y;
                best = last;
            }
        }
    }
    if (best == -1) {
        if (last == -1) {
            return -1;
        }
        best = last;
    }
    poly = &g_SgIdTriangles[best];
    v[0] = &verts[poly->v[0]];
    v[1] = &verts[poly->v[1]];
    v[2] = &verts[poly->v[2]];
    return best;
}

float Sg_IdFindTriangleXYZOverScale(float x, float y, float z)
{
    float v[3];

    v[0] = x;
    v[1] = y;
    v[2] = z;
    return Sg_IdFindTriangle(v) / g_SgIdScale;
}

int Sg_IdMatchChr(Chr *chr, int i)
{
    u32 v = g_SgIdTriangles[i].surface & 0x7F;

again:
    switch (v) {
    case 1:
        return 1;
    case 2:
        if (chr == Sg_GetPlayer()) {
            return 0;
        }
        return 1;
    case 14:
        return chr == Sg_GetPlayer();
    case 13:
        return (u32)((u64)chr->flags.raw >> 34) & 1;
    case 0x30: case 0x31: case 0x32: case 0x33:
    case 0x34: case 0x35: case 0x36: case 0x37:
    case 0x38: case 0x39: case 0x3A: case 0x3B:
    case 0x3C: case 0x3D: case 0x3E: case 0x3F:
        v = g_ChrIdMapTable[v - 0x30];
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    default:
        return 0;
    }
}

void Sg_IdSetMaxStepHeight(float v)
{
    g_SgIdMaxStepHeight = v;
}

extern s32 g_SgIdWalkDepth;
extern GuideVtx *g_SgIdEdgeV0;
extern GuideVtx *g_SgIdEdgeV1;
extern float g_SgIdStepHeight;

s32 Sg_IdWalk(Chr *chr, float *pos, s32 idx)
{
    GuideVtx *v[3];
    float nrm[4];
    GuideTri *poly;
    GuideVtx *verts;
    s32 next_idx;
    GuideVtx *e0;
    GuideVtx *e1;
    s32 hit;

    if (idx == -1) {
        return 1;
    }
    poly = &g_SgIdTriangles[idx];
    verts = g_SgIdVertices;
    next_idx = 0;
    e0 = 0;
    e1 = 0;
    v[0] = &verts[poly->v[0]];
    v[1] = &verts[poly->v[1]];
    v[2] = &verts[poly->v[2]];
    hit = 0;
    if ((float)(v[0]->z - v[1]->z) * pos[0] + (float)(v[1]->x - v[0]->x) * pos[2] + (float)(v[0]->x * v[1]->z) - (float)(v[1]->x * v[0]->z) > 0.0f) {
        next_idx = poly->neighbor[0];
        e0 = v[0];
        e1 = v[1];
        hit = 1;
    }
    if ((float)(v[1]->z - v[2]->z) * pos[0] + (float)(v[2]->x - v[1]->x) * pos[2] + (float)(v[1]->x * v[2]->z) - (float)(v[2]->x * v[1]->z) > 0.0f) {
        if (hit != 0) {
            if ((chr->mapPosition[2] - pos[2]) * (float)v[1]->x + (pos[0] - chr->mapPosition[0]) * (float)v[1]->z + chr->mapPosition[0] * pos[2] - pos[0] * chr->mapPosition[2] < 0.0f) {
                goto check_next; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        next_idx = poly->neighbor[1];
        e0 = v[1];
        e1 = v[2];
        hit = 2;
    }
    if ((float)(v[2]->z - v[0]->z) * pos[0] + (float)(v[0]->x - v[2]->x) * pos[2] + (float)(v[2]->x * v[0]->z) - (float)(v[0]->x * v[2]->z) > 0.0f) {
        switch (hit) {
        case 1:
            if ((chr->mapPosition[2] - pos[2]) * (float)v[0]->x + (pos[0] - chr->mapPosition[0]) * (float)v[0]->z + chr->mapPosition[0] * pos[2] - pos[0] * chr->mapPosition[2] > 0.0f) {
                goto check_next; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        case 2:
            if ((chr->mapPosition[2] - pos[2]) * (float)v[2]->x + (pos[0] - chr->mapPosition[0]) * (float)v[2]->z + chr->mapPosition[0] * pos[2] - pos[0] * chr->mapPosition[2] < 0.0f) {
                goto check_next; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        }
        e0 = v[2];
        e1 = v[0];
        next_idx = poly->neighbor[2];
    } else if (hit == 0) {
        chr->triangle[0][0] = (float)v[0]->x;
        chr->triangle[0][1] = (float)v[0]->y;
        chr->triangle[0][2] = (float)v[0]->z;
        chr->triangle[1][0] = (float)v[1]->x;
        chr->triangle[1][1] = (float)v[1]->y;
        chr->triangle[1][2] = (float)v[1]->z;
        chr->triangle[2][0] = (float)v[2]->x;
        chr->triangle[2][1] = (float)v[2]->y;
        chr->triangle[2][2] = (float)v[2]->z;
        chr->u828.s.triangleIndex = idx;
        return 0;
    }
check_next:
    if (next_idx != -1 && Sg_IdMatchChr(chr, next_idx) != 0) {
        g_SgIdEdgeV0 = e0;
        g_SgIdEdgeV1 = e1;
        return 1;
    }
    if (g_SgIdWalkDepth >= 11) {
        g_SgIdEdgeV0 = e0;
        g_SgIdEdgeV1 = e1;
        return 1;
    }
    if (next_idx == -1) {
        g_SgIdEdgeV0 = e0;
        g_SgIdEdgeV1 = e1;
        return 1;
    }
    Sg_IdGetNormal(nrm, next_idx);
    if (nrm[1] != 0.0f && Sg_IdGetHeight(pos, next_idx) < chr->mapPosition[1] - g_SgIdStepHeight) {
        g_SgIdEdgeV0 = e0;
        g_SgIdEdgeV1 = e1;
        return 1;
    }
    g_SgIdWalkDepth++;
    return Sg_IdWalk(chr, pos, next_idx);
}


void Sg_IdSlideEdge(float *pos, float *out)
{
    float pad00[8]; /* DEBT(PADDING): unused 32-byte frame area in the original */
    float dir[4];
    float d[4];
    float n[4];
    float v[4];
    float w[4];
    float pad70[4]; /* DEBT(PADDING): unused 16-byte frame slot in the original */
    float m[4][4];
    float inv[4][4];
    float zero = 0.0f;
    GuideVtx *e0;
    GuideVtx *e1;

    e0 = g_SgIdEdgeV0;
    e1 = g_SgIdEdgeV1;
    dir[0] = (float)(e1->x - e0->x);
    dir[2] = (float)(e1->z - e0->z);
    dir[1] = zero;
    d[0] = out[0] - pos[0];
    d[2] = out[2] - pos[2];
    d[1] = zero;
    sceVu0Normalize(n, dir);
    sceVu0UnitMatrix(m);
    m[1][2] = zero;
    m[2][1] = zero;
    m[0][1] = zero;
    m[1][0] = zero;
    m[1][1] = 1.0f;
    m[2][2] = n[0];
    m[0][0] = n[0];
    m[2][0] = n[2];
    m[0][2] = -n[2];
    sceVu0ApplyMatrix(v, m, d);
    sceVu0InversMatrix(inv, m);
    v[2] = zero;
next:
    sceVu0ApplyMatrix(w, inv, v);
    if (-n[2] * w[0] + n[0] * w[2] > 0.0f) {
        v[2] -= 1.0f;
        goto next; /* DEBT(GOTO): a structured loop hoists the float constants out of it */
    }
    out[0] = pos[0] + w[0];
    out[2] = pos[2] + w[2];
}

s32 Ch_IdGetMapB(Chr *chr)
{
    return chr->surface & 0x7F;
}

s32 Ch_IdGetMap(Chr *chr)
{
    s32 v = chr->surface & 0x7F;

    if (v >= 0x30 && v < 0x40) {
        return g_ChrIdMapTable[v - 0x30];
    }
    return v;
}

s32 Ch_IdGetSound(Chr *chr)
{
    return (chr->surface >> 15) & 0x3;
}

s32 Ch_IdGetDictionary(Chr *chr)
{
    return (chr->surface >> 11) & 0x3;
}

s32 Ch_IdGetEncount(Chr *chr)
{
    return (chr->surface >> 7) & 0x3;
}

s32 Ch_IdGetWater(Chr *chr)
{
    return (chr->surface >> 13) & 0x3;
}

u32 Ch_IdGetShade0(Chr *chr)
{
    u32 v = chr->surface;
    u16 c;

    if (Sg_IdExistShade()) {
        c = v >> 17;
    } else {
        c = 0x4210;
    }
    return c & 0x1F;
}

u32 Ch_IdGetShade1(Chr *chr)
{
    u32 v = chr->surface;
    s16 c;

    if (Sg_IdExistShade()) {
        c = v >> 17;
    } else {
        c = 0x4210;
    }
    return (c >> 5) & 0x1F;
}

u32 Ch_IdGetShade2(Chr *chr)
{
    u32 v = chr->surface;
    u16 c;

    if (Sg_IdExistShade()) {
        c = v >> 17;
    } else {
        c = 0x4210;
    }
    return c >> 10;
}

void Sg_IdSetMapTable(s32 i, s32 v)
{
    g_ChrIdMapTable[i - 0x30] = v;
}

s32 Sg_IdGetMapTable(s32 i)
{
    return g_ChrIdMapTable[i - 0x30];
}

void func_00121BC8(void)
{
    s32 remaining;

    remaining = 0xF;
    do
    {
        remaining -= 1;
    } while (remaining >= 0);
}

void Ch_IdSetDefPid(Chr *chr)
{
    chr->surface = 0xFFFE0000;
}

s32 Ch_IdGetEffect(Chr *chr)
{
    return (chr->surface >> 9) & 0x3;
}

void Sg_IdSetEffectTableIndex(s8 v)
{
    g_SgIdEffectTableIndex = v;
}

void Sg_IdSetEffectTable(s32 i, int vArg)
{
    u8 v = vArg;
    g_SgIdEffectTables[i + g_SgIdEffectTableIndex * 4] = v;
}

int Ch_IdGetEffectTable(Chr *chr)
{
    if (chr->motionType == 2) {
        return (((int)(chr->flags.raw >> 29) & 1) == 0) ? 9 : 8;
    }
    return g_SgIdEffectTables[Ch_IdGetEffect(chr) + g_SgIdEffectTableIndex * 4];
}

void Sg_IdEventInitAll(void)
{
    int i;

    for (i = 19; i >= 0; i--) {
        g_ChrIdMapTable[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        g_SgIdEffectTables[i] = 0;
        g_SgIdEffectTables[i + 4] = 0;
    }
    Sg_IdSetEffectTableIndex(0);
}

void Sg_IdChrMove(Chr *chr)
{
    float pos[4];
    float scale;
    s32 flag;
    s16 saved_idx;
    s32 i;

    if (g_SgIdTriangles == 0) {
        chr->position.value.x += chr->displacement[0];
        chr->position.value.z += chr->displacement[2];
        chr->surface = 0xFFFE0000;
        chr->normal[0] = 0.0f;
        chr->normal[1] = -1.0f;
        chr->normal[2] = 0.0f;
        chr->groundY = 0.0f;
        return;
    }
    scale = g_SgIdScale;
    flag = 0;
    {
        float x = chr->position.value.x * scale;
        register float y __asm__("$f2") = chr->position.value.y * scale; /* DEBT(REG): keep scaled Y in f2 through the position stores */
        pos[0] = x;
        pos[1] = y;
        pos[2] = chr->position.value.z * scale;
        g_SgIdStepHeight = g_SgIdMaxStepHeight * scale;
        chr->mapPosition[0] = x;
        chr->mapPosition[1] = y;
        /* DEBT(ORDER): keep the three scaled coordinates live before storing Z. */
        __asm__("" : : "f"(x), "f"(y), "f"(pos[2]));
        chr->mapPosition[2] = pos[2];
    }
    if (Sg_GetIgnoreID() != 0 && chr->flags.collision.b9 != 0) {
        flag = 1;
        chr->u828.s.triangleIndex = -1;
    }
    if (chr->u828.s.triangleIndex == -1) {
        chr->u828.s.triangleIndex = Sg_IdFindTriangle(pos);
    }
    saved_idx = chr->u828.s.triangleIndex;
    pos[0] += chr->displacement[0] * scale;
    pos[1] = 0.0f;
    pos[2] += chr->displacement[2] * scale;
    if (saved_idx == -1) {
        if (flag != 0) {
            chr->position.value.x += chr->displacement[0];
            chr->position.value.z += chr->displacement[2];
        } else {
            chr->position.value.x += chr->displacement[0] * 10.0f;
            chr->position.value.z += chr->displacement[2] * 10.0f;
        }
        return;
    }
    if (flag == 0) {
        for (i = 0; ; i++) {
            if (i >= 4) {
                return;
            }
            g_SgIdWalkDepth = 0;
            if (Sg_IdWalk(chr, pos, chr->u828.s.triangleIndex) == 0) {
                goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (Sg_GetIgnoreID() != 0 && chr->flags.collision.b9 != 0) {
                goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (chr->u828.s.triangleIndex != -1) {
                Sg_IdSlideEdge(chr->mapPosition, pos);
            }
            chr->u828.s.triangleIndex = saved_idx;
        }
    }
done:
    if (chr->u828.s.triangleIndex != -1 && g_SgIdTriangles != 0) {
        chr->surface = g_SgIdTriangles[chr->u828.s.triangleIndex].surface;
    } else {
        chr->surface = 0xFFFE0000;
    }
    Sg_IdGetNormal(chr->normal, chr->u828.s.triangleIndex);
    chr->groundY = Sg_IdGetHeight(pos, chr->u828.s.triangleIndex) / scale;
    chr->position.value.x = pos[0] / scale;
    chr->position.value.z = pos[2] / scale;
}

float Sg_VectorGetLengthXZ(float *a, float *b)
{
    float d[3];

    d[0] = b[0] - a[0];
    d[2] = b[2] - a[2];
    return sqrtf(d[0] * d[0] + d[2] * d[2]);
}

s32 Sg_ChrPushApart(Chr *a, Chr *b, float r, float d)
{
    s32 mode = 0;
    float w1 = 1.0f;
    float w0 = 1.0f;
    float pad00[4]; /* DEBT(PADDING): unused 16-byte frame slot in the original */
    float diff[4];
    register float p1 __asm__("$f12"); /* DEBT(REG): normalize both collision weights against the maximum in f12 */

    if (b->weight < 0.0f) {
        w0 = 0.0f;
        if (a->weight < 0.0f) {
            w0 = Sg_VectorGetLengthXZ(&a->previousPosition.value.x, &a->position.value.x);
            mode = 1;
            w1 = Sg_VectorGetLengthXZ(&b->previousPosition.value.x, &b->position.value.x);
            if (w0 == w1) {
                return 0;
            }
            p1 = (w0 < w1) ? w1 : w0;
            w0 /= p1;
            w1 /= p1;
        }
    } else {
        if (a->weight < 0.0f) {
            w1 = 0.0f;
        } else {
            w0 = a->weight;
            w1 = b->weight;
            if (w0 == 0.0f && w1 == 0.0f) {
                w1 = 1.0f;
                w0 = 1.0f;
            }
        }
    }
    r -= d;
    diff[0] = a->position.value.x - b->position.value.x;
    diff[1] = 0.0f;
    diff[2] = a->position.value.z - b->position.value.z;
    sceVu0Normalize(diff, diff);
    d = (w0 * r) / (w0 + w1);
    if (d < 0.0f) {
        return 0;
    }
    p1 = r - d;
    if (mode != 0) {
        if (d != 0.0f) {
            a->displacement[0] += diff[0] * d;
            a->displacement[2] += diff[2] * d;
            if (a->displacement[0] != 0.0f || a->displacement[2] != 0.0f) {
                a->flags.raw |= 0x20;
            }
        }
        if (p1 != 0.0f) {
            b->displacement[0] -= diff[0] * p1;
            b->displacement[2] -= diff[2] * p1;
            if (b->displacement[0] != 0.0f || b->displacement[2] != 0.0f) {
                b->flags.raw |= 0x20;
            }
        }
    } else {
        if (p1 != 0.0f) {
            a->displacement[0] += diff[0] * p1;
            a->displacement[2] += diff[2] * p1;
            if (a->displacement[0] != 0.0f || a->displacement[2] != 0.0f) {
                a->flags.raw |= 0x20;
            }
        }
        if (d != 0.0f) {
            b->displacement[0] -= diff[0] * d;
            b->displacement[2] -= diff[2] * d;
            if (b->displacement[0] != 0.0f || b->displacement[2] != 0.0f) {
                b->flags.raw |= 0x20;
            }
        }
    }
    return a->flags.collision.b5 | b->flags.collision.b5;
}

extern Chr *g_SgPushChrs[];

void Sg_ChrSortByZ(s32 n)
{
    s32 i, j, k;
    Chr *tmp;

    for (i = 0; i < n; i++) {
        k = i;
        for (j = i; j < n; j++) {
            if (g_SgPushChrs[k]->position.value.z >= g_SgPushChrs[j]->position.value.z) {
                k = j;
            }
        }
        tmp = g_SgPushChrs[i];
        g_SgPushChrs[i] = g_SgPushChrs[k];
        g_SgPushChrs[k] = tmp;
    }
}

void func_00122430(s32 a, s32 b)
{
    if (a == 0x1113) {
        D_00308908 = b;
    } else {
        func_002EA328(0);
    }
}

extern s32 g_SgPushChrCount;

void Sg_ChrMovePushApart(void)
{
    Chr *c;
    s32 iter;
    s32 moved;
    s32 i;
    s32 j;

    for (c = g_ChrPool; c != g_ChrPool + g_ChrPoolCount; c++) {
        if (c->active != 0 && (c->hideFlags == 0 || c->hideCalc != 0)) {
            c->flags.raw &= ~0x4000ULL;
        }
    }
    iter = 0;
    do {
        g_SgPushChrCount = 0;
        for (c = g_ChrPool; c != g_ChrPool + g_ChrPoolCount; c++) {
            if (c->active != 0 && (c->hideFlags == 0 || c->hideCalc != 0)) {
                if (c->flags.collision.b8 == 0) {
                    g_SgPushChrs[g_SgPushChrCount++] = c;
                }
                if (c->flags.collision.b7 != 0) {
                    c->position.value.x += c->displacement[0];
                    c->position.value.y += c->displacement[1];
                    c->position.value.z += c->displacement[2];
                } else {
                    Sg_IdChrMove(c);
                    c->position.value.y += c->displacement[1];
                }
                {
                    float *v = c->displacement;
                    v[0] = v[1] = v[2] = 0.0f;
                }
                c->collisionRadius = c->thickness * ((c->scaleX + c->scaleZ) * 0.5f);
                if (c->hitHeight != 0.0f) {
                    c->collisionTop = c->position.value.y - c->hitHeight;
                } else {
                    c->collisionTop = c->top.value.y;
                }
            }
        }
        Sg_ChrSortByZ(g_SgPushChrCount);
        moved = 0;
        for (i = 0; i < g_SgPushChrCount; i++) {
            Chr *b;
            c = g_SgPushChrs[i];
            for (j = i + 1; j < g_SgPushChrCount && (b = g_SgPushChrs[j], !(c->position.value.z + c->collisionRadius * 2.0f < b->position.value.z - b->collisionRadius * 2.0f)); j++) {
                float rsum;
                float dist;
                if (c->position.value.x + c->collisionRadius * 2.0f < b->position.value.x - b->collisionRadius * 2.0f) {
                    continue;
                }
                if (c->position.value.x - c->collisionRadius * 2.0f > b->position.value.x + b->collisionRadius * 2.0f) {
                    continue;
                }
                if (c->flags.collision.b30 != 0 && b->flags.collision.b30 != 0) {
                    if (c->collisionTop > b->bottom.value.y || c->bottom.value.y < b->collisionTop) {
                        continue;
                    }
                }
                rsum = c->collisionRadius + b->collisionRadius;
                dist = Sg_VectorGetLengthXZ(&c->position.value.x, &b->position.value.x);
                if (rsum <= dist) {
                    continue;
                }
                moved += Sg_ChrPushApart(c, b, rsum, dist);
                if (c->flags.collision.b9 != 0 && c->speed != 0.0f) {
                    b->flags.raw |= 0x4000;
                }
                if (b->flags.collision.b9 != 0 && b->speed != 0.0f) {
                    c->flags.raw |= 0x4000;
                }
            }
        }
        iter++;
    } while (moved != 0 && iter < 2);
    for (c = g_ChrPool; c != g_ChrPool + g_ChrPoolCount; c++) {
        if (c->active != 0 && (c->hideFlags == 0 || c->hideCalc != 0)) {
            if ((c->flags.raw & 0xC000) == 0x4000) {
                AtelEventSystemRequestByChar(c, 2);
            }
            c->flags.collision.b15 = c->flags.collision.b14;
        }
    }
}
