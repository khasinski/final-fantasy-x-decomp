/* tu_282 0x258140-0x25aeb0: low; ~ei (config/tu_map.tsv) */
#include "common.h"
#include "ffx/oef2_range.h"
#include "vu0.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/op_sif_ext.h"
#include "ffx/status_history.h"
#include "ffx/particle_work_ext.h"

WorkEnt2 *abmap_find_link(u16 id, WorkEnt2 *from, u16 *other, u8 mask, u8 val)
{
    GlobalWork *w = lpamng;
    WorkEnt2 *end = &w->ents2[w->count2];
    WorkEnt2 *p = w->ents2;

    if (from != 0) {
        p = from + 1;
    }
    for (; p < end; p++) {
        if ((p->linkFlags & mask) == val) {
            if (p->nodeA == id) {
                *other = p->nodeB;
                return p;
            }
            if (p->nodeB == id) {
                *other = p->nodeA;
                return p;
            }
        }
    }
    return 0;
}

void abmap_mask_link_flags(u8 mask)
{
    WorkEnt2 *e = lpamng->ents2;
    int n = lpamng->count2;

    while (--n != -1) {
        e->linkFlags &= mask;
        e++;
    }
}

void abmap_set_link_flags(u8 mask)
{
    WorkEnt2 *e = lpamng->ents2;
    int n = lpamng->count2;

    while (--n != -1) {
        e->linkFlags |= mask;
        e++;
    }
}

void AbmapFlagConnectedLinks(u8 mask)
{
    WorkEnt *e = lpamng->ents;
    WorkEnt2 *p;
    u16 other;
    u8 *out;
    int i;

    for (i = 0; i < lpamng->count; e++, i++) {
        if (e->parameterId != 0xFFFF && (abmap_get_node_param(e->parameterId, &out)->flags & 0x8000)) {
            p = 0;
            while ((p = abmap_find_link(i, p, &other, 0, 0)) != 0) {
                p->linkFlags |= mask;
            }
        }
    }
}

void AbmapMaskNodeFlags(u8 mask)
{
    WorkEnt *e = lpamng->ents;
    int n = lpamng->count;

    while (--n != -1) {
        if (e->parameterId != 0xFFFF) {
            e->selectionFlags &= mask;
        }
        e++;
    }
}

void abmap_set_node_flags(u8 mask)
{
    WorkEnt *e = lpamng->ents;
    int n = lpamng->count;

    while (--n != -1) {
        if (e->parameterId != 0xFFFF) {
            e->selectionFlags |= mask;
        }
        e++;
    }
}

void abmap_select_nodes_by_cost(int a, u8 mask)
{
    u32 lim = (a * 4) & 0xFFFC;
    WorkEnt *e = lpamng->ents;
    int n = lpamng->count;

    while (--n != -1) {
        if (e->parameterId != 0xFFFF && e->quarterCost <= lim) {
            e->selectionFlags |= mask;
        }
        e++;
    }
}

void abmap_set_node_costs(u16 val)
{
    WorkEnt *e = lpamng->ents;
    int n = lpamng->count;

    while (--n != -1) {
        if (e->parameterId != 0xFFFF) {
            e->quarterCost = val;
        }
        e++;
    }
}

/* Relax the cost of each reachable node. A link on the recursion stack
 * cannot be reused until we backtrack. A cheaper route can revisit a node. */
int AbmapCalcMoveCost(u16 id, u16 dist)
{
    u16 next_dist = (u16)(g_AbmapMoveLinkCost + dist);
    WorkEnt2 **links;
    int i;

    if (next_dist > g_AbmapMoveCostLimit) {
        return 1;
    }
    if (next_dist >= lpamng->ents[id].quarterCost) {
        return 1;
    }
    lpamng->ents[id].quarterCost = next_dist;
    links = lpamng->ents[id].links;
    i = ABM_MAX_LINKS;
    do {
        WorkEnt2 *e = *links++;
        if (e == 0) {
            break;
        }
        if ((e->linkFlags & (ABM_LINK_VISITING | ABM_LINK_BLOCKED)) == 0) {
            u16 next_id;
            if (e->traversedMask & g_AbmapMoveTraversedBit) {
                g_AbmapMoveLinkCost = 1;
            } else {
                g_AbmapMoveLinkCost = ABM_COST_PER_LEVEL;
            }
            e->linkFlags |= ABM_LINK_VISITING | ABM_LINK_REACHABLE;
            if (e->nodeA == id) {
                next_id = e->nodeB;
            } else {
                next_id = e->nodeA;
            }
            if (AbmapCalcMoveCost(next_id, next_dist) != 0) {
                e->linkFlags &= ~ABM_LINK_REACHABLE;
            }
            e->linkFlags &= ~ABM_LINK_VISITING;
        }
    } while (--i != 0);
    return 0;
}

void AbmapCalcMoveCosts(u16 id, u16 n, int bit)
{
    abmap_set_node_costs(0xFFFF);
    abmap_mask_link_flags(0xF0);
    AbmapFlagConnectedLinks(ABM_LINK_BLOCKED);
    g_AbmapMoveCostLimit = n * ABM_COST_PER_LEVEL;
    g_AbmapMoveTraversedBit = 1 << bit;
    g_AbmapMoveLinkCost = 0;
    AbmapCalcMoveCost(id, 0);
}

/* Walk downhill from cur until *out is the first link from start. */
u16 AbmapFindNextConnectingNode(u16 start, u16 cur, WorkEnt2 **out)
{
    u16 other;
    u16 best_id;
    u16 best_cost;
    WorkEnt2 *p;

    if (start == cur) {
        return cur;
    }
    for (;;) {
        best_id = 0xFFFF;
        best_cost = 0xFFFF;
        p = 0;
        while ((p = abmap_find_link(cur, p, &other, 0, 0)) != 0) {
            if (lpamng->ents[other].quarterCost < best_cost) {
                best_cost = lpamng->ents[other].quarterCost;
                best_id = other;
                *out = p;
            }
        }
        if (best_id == 0xFFFF) {
            return 0xFFFF;
        }
        if (best_id == start) {
            break;
        }
        cur = best_id;
    }
    return cur;
}

void abmap_store_save_and_para(void)
{
    AbmapStoreSave();
    abmap_update_all_para();
}

int AbmapItemEffectAtNode(int ch, int idx, int id);
int abmap_para_get_special(int action, int nodeIndex, int player);
void abmap_get_panel(int ch, int idx);

void AbmapTryUseItem(int ch, int idx, int item)
{
    u8 *out;
    AbmSphereParam *p;

    if ((lpamng->ents[idx].selectionFlags & 3) != 0) {
        if (AbmapItemEffectAtNode(ch, idx, item) != 0) {
            if (MsSaveItemUse(item, -1) == 0) {
                p = abmap_get_item_sphere_param(item, &out);
                if (p->special != 0) {
                    abmap_para_get_special(p->special, idx, ch);
                } else {
                    abmap_get_panel(ch, idx);
                }
            }
        }
    }
}

typedef struct {
    int v[7];
} EiArr7;

extern EiArr7 g_EiAbmParaChrIds;

void eiAbmParaGet(int a)
{
    int i;
    EiArr7 tbl = g_EiAbmParaChrIds;
    u8 *out;
    s64 s0 = 0;
    s64 s1 = 0;
    int b0 = 0;
    int b1 = 0;
    int b2 = 0;
    int b3 = 0;
    int b4 = 0;
    int b5 = 0;
    int b6 = 0;
    int b7 = 0;
    SphereGridBonuses *dst = MsGetAbilityMap(tbl.v[a]);
    SaveSphereGrid *save = (SaveSphereGrid *)MsGetSaveAbilityMap();

    for (i = 0; i < 0x400; i++) {
        if ((save->nodes[i].activatedBy >> a) & 1) {
            AbmNodeParam *ent = abmap_get_node_param(save->nodes[i].content, &out);
            u16 f = ent->flags;

            if (f & 1) b0 += ent->amount;
            if (f & 2) b1 += ent->amount;
            if (f & 4) b2 += ent->amount;
            if (f & 8) b3 += ent->amount;
            if (f & 0x10) b4 += ent->amount;
            if (f & 0x20) b5 += ent->amount;
            if (f & 0x40) b6 += ent->amount;
            if (f & 0x80) b7 += ent->amount;
            if (f & 0x100) s0 += ent->amount;
            if (f & 0x200) s1 += ent->amount;
            MsAbilityMapSetCommand(tbl.v[a], ent->commandId);
        }
    }
    if (s0 > 0xFFFFFFFF) s0 = 0xFFFFFFFF;
    if (s1 > 0xFFFFFFFF) s1 = 0xFFFFFFFF;
    if (b0 > 0xFF) b0 = 0xFF;
    if (b1 > 0xFF) b1 = 0xFF;
    if (b2 > 0xFF) b2 = 0xFF;
    if (b3 > 0xFF) b3 = 0xFF;
    if (b4 > 0xFF) b4 = 0xFF;
    if (b5 > 0xFF) b5 = 0xFF;
    if (b6 > 0xFF) b6 = 0xFF;
    if (b7 > 0xFF) b7 = 0xFF;
    dst->hpUnits = s0;
    dst->mpUnits = s1;
    dst->stats[0] = b0;
    dst->stats[1] = b1;
    dst->stats[2] = b2;
    dst->stats[3] = b3;
    dst->stats[4] = b4;
    dst->stats[5] = b5;
    dst->stats[6] = b6;
    dst->stats[7] = b7;
}

void abmap_update_all_para(void)
{
    int i;

    MsInitChrAbilityMap();
    for (i = 0; i < 7; i++) {
        eiAbmParaGet(i);
    }
    MsSetSaveParamAll();
}

float AbmapGetNodePosRadius(u16 id, float *out)
{
    if (id != 0xFFFF) {
        WorkEnt *e = &lpamng->ents[id];
        s16 v;

        out[0] = e->x;
        out[1] = e->y;
        out[2] = 0.0f;
        out[3] = 1.0f;
        v = lpamng->icons[e->parameterId].width;
        return v / 2;
    }
    out[3] = 1.0f;
    return out[2] = out[0] = out[1] = 0.0f;
}

extern float eff_sin_t[];

void AbmapUpdateMovingChrPos(float *out, float *p0, float *p1, float *center, float t)
{
    float v0[4];
    float v1[4];
    float a0;
    float a1;
    float da;
    register float l0 __asm__("$f5"); /* DEBT(REG): match the length temporary across normalization */
    float l1;
    float rad;
    s16 idx;
    u32 tmp_l0;
    u32 tmp_l1;

    v0[0] = p0[0] - center[0];
    v0[1] = p0[1] - center[1];
    v0[2] = 0;
    v0[3] = 1.0f;
    a0 = func_002E94A0(v0[1], v0[0]);

    v1[0] = p1[0] - center[0];
    v1[1] = p1[1] - center[1];
    v1[2] = 0;
    v1[3] = 1.0f;
    a1 = func_002E94A0(v1[1], v1[0]);

    {
        register u32 r2 __asm__("$2"); /* DEBT(REG): preserve the VU0 normalization result register */
        __asm__ volatile("lqc2     $vf10, 0(%1)\n"
                         "vadd.xyz $vf8, $vf0, $vf10\n"
                         "vmul.xyz $vf10, $vf10, $vf10\n"
                         "vmove.xyz $vf9, $vf10\n"
                         "vaddx.y  $vf9, $vf9, $vf9x\n"
                         "vaddy.z  $vf9, $vf9, $vf9y\n"
                         "vsqrt    Q, $vf9z\n"
                         "vwaitq\n"
                         "vaddq.x  $vf10, $vf0, Q\n"
                         "qmfc2.ni %0, $vf10\n"
                         "vdiv     Q, $vf0w, $vf10x\n"
                         "vwaitq\n"
                         "vmulq.xyz $vf9, $vf8, Q\n"
                         "sqc2     $vf9, 0(%1)"
                         : "=&r"(r2)
                         : "r"(v0)
                         : "memory");
        tmp_l0 = r2;
    }
    l0 = *(float *)&tmp_l0;
    {
        float *p = v1;
        register u32 r3 __asm__("$3"); /* DEBT(REG): preserve the VU0 normalization result register */
        __asm__ volatile("lqc2     $vf10, 0(%1)\n"
                         "vadd.xyz $vf8, $vf0, $vf10\n"
                         "vmul.xyz $vf10, $vf10, $vf10\n"
                         "vmove.xyz $vf9, $vf10\n"
                         "vaddx.y  $vf9, $vf9, $vf9x\n"
                         "vaddy.z  $vf9, $vf9, $vf9y\n"
                         "vsqrt    Q, $vf9z\n"
                         "vwaitq\n"
                         "vaddq.x  $vf10, $vf0, Q\n"
                         "qmfc2.ni %0, $vf10\n"
                         "vdiv     Q, $vf0w, $vf10x\n"
                         "vwaitq\n"
                         "vmulq.xyz $vf9, $vf8, Q\n"
                         "sqc2     $vf9, 0(%1)"
                         : "=&r"(r3)
                         : "r"(p)
                         : "memory");
        tmp_l1 = r3;
    }
    l1 = *(float *)&tmp_l1;

    da = a1 - a0;
    if (a1 >= a0) {
        if (da > 3.1415927f) {
            da -= 6.2831855f;
        }
    } else {
        if (da < -3.1415927f) {
            da += 6.2831855f;
        }
    }
    a0 += da * t;
    rad = l0 + (l1 - l0) * t;
    idx = (s16)(s32)(a0 * 32768.0f / 3.1415927f);
    out[0] = eff_sin_t[((u16)(idx + 0x4000)) >> 4] * rad + center[0];
    out[1] = eff_sin_t[((u16)idx) >> 4] * rad + center[1];
    out[2] = center[2];
    out[3] = 1.0f;
}

AbmLinkSample *AbmapCalcLinkPointsStraight(AbmLinkSample *sample, float *v0, float *v1, float r0, float r1, u8 *p)
{
    float diff[4];
    int tmp;
    float nx, ny, nnx, nny;

    *p = 2;
    diff[0] = v1[0] - v0[0];
    diff[1] = v1[1] - v0[1];
    diff[2] = 0.0f;
    diff[3] = 1.0f;
    __asm__ volatile("lqc2     $vf10, 0(%1)\n"
                     "vadd.xyz $vf8, $vf0, $vf10\n"
                     "vmul.xyz $vf10, $vf10, $vf10\n"
                     "vmove.xyz $vf9, $vf10\n"
                     "vaddx.y  $vf9, $vf9, $vf9x\n"
                     "vaddy.z  $vf9, $vf9, $vf9y\n"
                     "vsqrt    Q, $vf9z\n"
                     "vwaitq\n"
                     "vaddq.x  $vf10, $vf0, Q\n"
                     "qmfc2.ni %0, $vf10\n"
                     "vdiv     Q, $vf0w, $vf10x\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf9, $vf8, Q\n"
                     "sqc2     $vf9, 0(%1)"
                     : "=&r"(tmp)
                     : "r"(diff)
                     : "memory");

    nx = diff[0];
    ny = diff[1];
    v0[0] += nx * r0;
    v0[1] += ny * r0;
    v1[0] -= nx * r1;
    v1[1] -= ny * r1;

    nnx = -nx;
    nny = -ny;
    sample->point.x = v0[0];
    sample->point.y = v0[1];
    sample->point.rightX = ny;
    sample->point.rightY = nnx;
    sample->point.leftX = nny;
    sample->point.leftY = nx;
    sample++;
    sample->point.x = v1[0];
    sample->point.y = v1[1];
    sample->point.rightX = ny;
    sample->point.rightY = nnx;
    sample->point.leftX = nny;
    sample->point.leftY = nx;
    return sample + 1;
}

/* normalize the xyz of *p in place (VU0), len = its length (raw float bits); one macro per instruction */
#define NORMALIZE_258FB8(p, len) \
    VU0_LQC2(10, 0, p); \
    VU0_OP("vadd.xyz $vf8, $vf0, $vf10"); \
    VU0_OP("vmul.xyz $vf10, $vf10, $vf10"); \
    VU0_OP("vmove.xyz $vf9, $vf10"); \
    VU0_OP("vaddx.y $vf9, $vf9, $vf9x"); \
    VU0_OP("vaddy.z $vf9, $vf9, $vf9y"); \
    VU0_OP("vsqrt Q, $vf9z"); \
    VU0_OP("vwaitq"); \
    VU0_OP("vaddq.x $vf10, $vf0, Q"); \
    VU0_QMFC2_NI(len, 10); \
    VU0_OP("vdiv Q, $vf0w, $vf10x"); \
    VU0_OP("vwaitq"); \
    VU0_OP("vmulq.xyz $vf9, $vf8, Q"); \
    VU0_SQC2(9, 0, p)

AbmLinkSample *AbmapCalcLinkPointsCurved(AbmLinkSample *sample, float *p0, float *p1, float *center, float r0, float r1, u8 *cnt)
{
    float pts[10][2];
    float v0[4];
    float v1[4];
    float t0[4];
    float t1[4];
    float a0;
    float a1;
    register float da __asm__("$f1"); /* DEBT(REG): keep the angle delta in the original FPU register */
    float a;
    float l0;
    float l1;
    float rad;
    float step;
    float rstep;
    float len;
    s16 n;
    s16 i;
    s16 idx;
    float *q;
    float *nq;
    float nx, ny, nnx, nny;
    float dd;
    u32 tmp_l0;
    u32 tmp_l1;
    u32 dummy;

    v0[0] = p0[0] - center[0];
    v0[1] = p0[1] - center[1];
    v0[2] = 0;
    v0[3] = 1.0f;
    a0 = func_002E94A0(v0[1], v0[0]);

    v1[0] = p1[0] - center[0];
    v1[1] = p1[1] - center[1];
    v1[2] = 0;
    v1[3] = 1.0f;
    a1 = func_002E94A0(v1[1], v1[0]);

    {
        float *p = v0;
        register u32 r3 __asm__("$3"); /* DEBT(REG): preserve the VU0 normalization result register */
        NORMALIZE_258FB8(p, r3);
        tmp_l0 = r3;
    }
    l0 = *(float *)&tmp_l0;
    {
        float *p = v1;
        register u32 r2 __asm__("$2"); /* DEBT(REG): preserve the VU0 normalization result register */
        NORMALIZE_258FB8(p, r2);
        tmp_l1 = r2;
    }
    l1 = *(float *)&tmp_l1;

    da = a1 - a0;
    if (a1 >= a0) {
        if (da > 3.1415927f) {
            da -= 6.2831855f;
        }
    } else {
        if (da < -3.1415927f) {
            da += 6.2831855f;
        }
    }
    if (da > 0.0f) {
        float d0 = r0 / l0;
        float d1 = r1 / l1;
        da -= d0;
        a = a0 + d0;
        dd = da - d1;
    } else {
        float d0 = r0 / l0;
        float d1 = r1 / l1;
        da += d0;
        a = a0 - d0;
        dd = da + d1;
    }
    len = dd * (l0 + l1);
    if (len < 0.0f) {
        len = -len;
    }
    n = (s32)(len / 20.0f);
    if (n < 2) {
        n = 2;
    } else if (n >= 7) {
        n = 6;
    }
    rstep = 1.0f / (float)(n + 1);
    n += 3;
    pts[0][0] = p0[0];
    pts[0][1] = p0[1];
    pts[n][0] = p1[0];
    pts[n][1] = p1[1];
    n--;
    step = dd * rstep;
    rstep = rstep * (l1 - l0);
    i = n;
    *cnt = i;
    rad = l0;
    q = pts[1];
    do {
        i--;
        idx = (s16)(s32)(a * 32768.0f / 3.1415927f);
        a += step;
        q[0] = eff_sin_t[((u16)(idx + 0x4000)) >> 4] * rad + center[0];
        q[1] = eff_sin_t[((u16)idx) >> 4] * rad + center[1];
        rad += rstep;
        q += 2;
    } while (i != 0);
    q = pts[1];
    i = n;
    do {
        t0[0] = q[0] - *(q - 2); /* not q[-2]: two negative array indices get a shared -0x8000 base from this cc1 */
        nq = q + 2;
        t0[1] = q[1] - *(q - 1);
        t0[2] = 0;
        t0[3] = 1.0f;
        NORMALIZE_258FB8(t0, dummy);
        t1[0] = q[2] - q[0];
        t1[1] = nq[1] - q[1];
        t1[2] = 0;
        t1[3] = 1.0f;
        NORMALIZE_258FB8(t1, dummy);
        t0[0] = t0[0] + t1[0];
        t0[1] = t0[1] + t1[1];
        t0[2] = 0;
        t0[3] = 1.0f;
        NORMALIZE_258FB8(t0, dummy);
        sample->point.x = q[0];
        i--;
        sample->point.y = q[1];
        q = nq;
        ny = t0[1];
        sample->point.rightX = ny;
        nny = -ny;
        nx = t0[0];
        nnx = -nx;
        sample->point.leftX = nny;
        sample->point.leftY = nx;
        sample->point.rightY = nnx;
        sample++;
    } while (i != 0);
    return sample;
}


AbmLinkSample *abmap_calc_one_link_points(WorkEnt2 *l)
{
    float v0[4];
    float v1[4];
    float v2[4];
    AbmLinkSample *sample = l->samples;
    float r0 = AbmapGetNodePosRadius(l->nodeA, v0);
    float r1 = AbmapGetNodePosRadius(l->nodeB, v1);

    if (l->centerNode == 0xFFFF) {
        sample = AbmapCalcLinkPointsStraight(sample, v0, v1, r0, r1, &l->sampleCount);
    } else {
        AbmapGetNodePosRadius(l->centerNode, v2);
        sample = AbmapCalcLinkPointsCurved(sample, v0, v1, v2, r0, r1, &l->sampleCount);
    }
    return sample;
}

void AbmapCalcLinkPoints(void)
{
    WorkEnt2 *l = lpamng->ents2;
    int n = lpamng->count2;
    AbmLinkSample *v = lpamng->nextSample;

    while (--n != -1) {
        l->samples = v;
        v = abmap_calc_one_link_points(l);
        l++;
    }
    lpamng->nextSample = v;
}

void abmap_reset_link_points(void)
{
    lpamng->nextSample = (AbmLinkSample *)0x1E52998;
    AbmapCalcLinkPoints();
}

float abmap_get_icon_radius(int a)
{
    s16 v = lpamng->icons[a].width;

    return (v >> 1) + 3.0f;
}

float AbmapNodeRadius(int i)
{
    return abmap_get_icon_radius(lpamng->ents[i].parameterId);
}

AbmGridPoint *AbmapInitPlyTag(int i, int idx, float f, int a2, int a3, int a4)
{
    AbmGridPoint *p = &lpamng->points[i];
    WorkEnt *e = &lpamng->ents[idx];
    int w;
    int h;

    p->nodeIndex = idx;
    p->x = e->x;
    p->y = e->y;
    p->w8 = 0;
    p->wC = 1.0f;
    p->radius = AbmapNodeRadius(idx);
    p->f40 = f;
    p->w20 = a2;
    p->w24 = a3;
    p->w28 = a4;
    p->placement = 0;
    if (i < 7) {
        if (FFXGetLang() == 0 && MsGetSaveConfigEnglish() == 0) {
            p->name = (u8 *)MsGetSaveChrName(i);
        } else {
            p->name = TOGetSaveChrName(i);
        }
        if (FFXGetLang() == 0 && MsGetSaveConfigEnglish() == 0) {
            w = TOGetTextWidth(p->name, 1);
            if (w < 0x20) {
                w = 0x20;
            }
            p->nameWidth = w;
            p->nameHeight = 15;
        } else {
            TOGetEasyMesWHFontL(p->name, &w, &h);
            if (w < 0x20) {
                w = 0x20;
            }
            p->nameWidth = w;
            switch (FFXGetLang()) {
            case 0:
            case 1:
                p->nameHeight = 15;
                break;
            default:
                p->nameHeight = 18;
                break;
            }
        }
    }
    return p;
}

extern s32 g_AbmapPlyTagNameWidth;
extern s32 g_AbmapPlyTagNameHeight;
extern s32 g_AbmapPlyTagLabelWidth;
extern s32 g_AbmapPlyTagLabelHeight;
extern s32 g_AbmapPlyTagLabelOffsetX;
extern s32 g_AbmapPlyTagLabelOffsetY;
extern s32 g_AbmapPlyTagLabelOffsetXAlt;
extern s32 g_AbmapPlyTagLabelOffsetYAlt;
extern s32 g_AbmapPlyTagTextOffsetXRight;
extern s32 g_AbmapPlyTagTextMarginLeft;
extern s32 g_AbmapPlyTagTextOffsetYUpper;
extern s32 g_AbmapPlyTagTextOffsetYLower;


void AbmapSetupPlyTag(AbmGridPoint *h)
{
    s32 w = 14;
    /* DEBT(REG): Keep the name width in s5 so the height store uses s4 for its address. */
    register s32 x __asm__("$21") = h->nameWidth;
    s32 y = h->nameHeight;

    g_AbmapPlyTagNameWidth = x;
    g_AbmapPlyTagLabelHeight = y + 2;
    h->labelHeight = (s16)g_AbmapPlyTagLabelHeight;
    g_AbmapPlyTagNameHeight = y;
    g_AbmapPlyTagLabelWidth = x + w;
    g_AbmapPlyTagLabelOffsetX = 0;
    g_AbmapPlyTagLabelOffsetY = 0;
    g_AbmapPlyTagLabelOffsetXAlt = ((y + 4) / 2) << 4;
    g_AbmapPlyTagLabelOffsetYAlt = (y + 4) << 4;
    g_AbmapPlyTagTextOffsetXRight = 11;
    g_AbmapPlyTagTextMarginLeft = 10;
    g_AbmapPlyTagTextOffsetYUpper = -18;
    g_AbmapPlyTagTextOffsetYLower = 0;
    h->halfLabelHeight = g_AbmapPlyTagLabelHeight >> 1;
    h->labelPadding = w;
}

AbmGridPoint *AbmapPositionPlyTag(int i)
{
    AbmGridPoint *p = &lpamng->points[i];
    u32 ang = ((p->placement & 3) << 14) | 0x2000;
    s32 dx;
    s32 dy;

    AbmapSetupPlyTag(p);
    p->v10[0] = eff_sin_t[((ang + 0x4000) & 0xFFFF) >> 4] * p->radius + p->x;
    p->v10[1] = -eff_sin_t[ang >> 4] * p->radius + p->y;
    p->v10[2] = 0.0f;
    p->v10[3] = 1.0f;
    if ((p->placement & 4) == 0) {
        dx = g_AbmapPlyTagLabelOffsetX;
        dy = g_AbmapPlyTagLabelOffsetY;
    } else {
        dx = g_AbmapPlyTagLabelOffsetXAlt;
        dy = g_AbmapPlyTagLabelOffsetYAlt;
    }
    switch (p->placement & 3) {
    case 0:
        p->labelOffsetX16 = dx;
        p->labelOffsetY16 = -dy;
        p->textOffsetX = g_AbmapPlyTagTextOffsetXRight;
        p->textOffsetY = g_AbmapPlyTagTextOffsetYUpper;
        break;
    case 1:
        p->labelOffsetX16 = -dx;
        p->labelOffsetY16 = -dy;
        p->textOffsetX = -g_AbmapPlyTagTextMarginLeft - g_AbmapPlyTagNameWidth;
        p->textOffsetY = g_AbmapPlyTagTextOffsetYUpper;
        break;
    case 2:
        p->labelOffsetX16 = -dx;
        p->labelOffsetY16 = dy;
        p->textOffsetX = -g_AbmapPlyTagTextMarginLeft - g_AbmapPlyTagNameWidth;
        p->textOffsetY = g_AbmapPlyTagTextOffsetYLower;
        break;
    case 3:
        p->labelOffsetX16 = dx;
        p->labelOffsetY16 = dy;
        p->textOffsetX = g_AbmapPlyTagTextOffsetXRight;
        p->textOffsetY = g_AbmapPlyTagTextOffsetYLower;
        break;
    }
    return p;
}



void AbmapPlyTagRect(AbmGridPoint *obj, float *out)
{
    float v[4];
    float x;
    float y;

    AbmapSetupPlyTag(obj);
    {
        u8 *m = lpamng->m113D0;
        float *p = obj->v10;
        __asm__ volatile("lqc2     $vf27, 0(%0)\n"
                         "lqc2     $vf28, 0(%1)\n"
                         "lqc2     $vf29, 0x10(%1)\n"
                         "lqc2     $vf30, 0x20(%1)\n"
                         "lqc2     $vf31, 0x30(%1)\n"
                         "vmulax.xyzw ACC, $vf28, $vf27x\n"
                         "vmadday.xyzw ACC, $vf29, $vf27y\n"
                         "vmaddaz.xyzw ACC, $vf30, $vf27z\n"
                         "vmaddw.xyzw $vf26, $vf31, $vf0w\n"
                         "sqc2     $vf26, 0(%2)"
                         :
                         : "r"(p), "r"(m), "r"(v)
                         : "memory");
    }
    if (v[3] <= 0.0f) {
        out[0] = 100000000000.0f;
        return;
    }
    {
        u32 w;
        __asm__ volatile("mfc1     %0, %1\n"
                         "lqc2     $vf4, 0(%2)\n"
                         "qmtc2.ni %0, $vf5\n"
                         "vdiv     Q, $vf0w, $vf5x\n"
                         "vwaitq\n"
                         "vmulq.xyz $vf4, $vf4, Q\n"
                         "sqc2     $vf4, 0(%2)"
                         : "=&r"(w)
                         : "f"(v[3]), "r"(v)
                         : "memory");
    }
    x = v[0] + (float)(obj->labelOffsetX16 >> 4);
    y = v[1] + (float)(obj->labelOffsetY16 >> 4);
    v[0] = x;
    v[1] = y;
    switch (obj->placement & 3) {
    case 0: {
        float h = (float)g_AbmapPlyTagLabelHeight;
        float w = (float)g_AbmapPlyTagLabelWidth;
        float t1;
        ((float *)out)[0] = x;
        ((float *)out)[3] = y;
        __asm__ volatile("" :  : "f"(w) : "memory"); /* DEBT(ORDER): preserve the order of projected label bounds calculations */
        t1 = y - h;
        out[1] = t1;
        out[2] = x + w;
        break;
    }
    case 1: {
        float w = (float)g_AbmapPlyTagLabelWidth;
        float h = (float)g_AbmapPlyTagLabelHeight;
        out[3] = y;
        out[2] = x;
        out[0] = x - w;
        out[1] = y - h;
        break;
    }
    case 2: {
        float w = (float)g_AbmapPlyTagLabelWidth;
        float h = (float)g_AbmapPlyTagLabelHeight;
        out[2] = x;
        out[1] = y;
        out[0] = x - w;
        out[3] = y + h;
        break;
    }
    case 3: {
        float w = (float)g_AbmapPlyTagLabelWidth;
        register float h __asm__("$f0") = (float)g_AbmapPlyTagLabelHeight; /* DEBT(REG): keep label height live across the output stores */
        ((float *)out)[0] = x;
        ((float *)out)[1] = y;
        __asm__(""); /* DEBT(ORDER): preserve the order of projected label bounds calculations */
        out[2] = x + w;
        out[3] = y + h;
        break;
    }
    }
}

int AbmapRangesOverlap(float a, float b, float c, float d) {
    if (a < c) {
        return c <= b;
    }
    if (c < a) {
        return a <= d;
    }
    return 1;
}

int AbmapRectsOverlap(float *a, float *b)
{
    if (a[0] == 99999997952.0f) {
        return 0;
    }
    if (b[0] == 99999997952.0f) {
        return 0;
    }
    if (AbmapRangesOverlap(a[0], a[2], b[0], b[2]) == 0) {
        return 0;
    }
    return AbmapRangesOverlap(a[1], a[3], b[1], b[3]) != 0;
}

void AbmapSpreadPlyTags(void)
{
    float box[7][4];
    int i;
    int j;
    int idx;

    {
        for (i = 0; i < 7; i++) {
            lpamng->points[i].placement = 0;
            AbmapPositionPlyTag(i);
        }
    }

    idx = lpamng->currentPlayer;
    for (i = 0; i < 7; i++) {
        AbmGridPoint *ent = &lpamng->points[idx];
        float *bi = box[i];
        AbmapPlyTagRect(ent, bi);
        while (1) {
            for (j = 0; j < i; j++) {
                if (AbmapRectsOverlap(bi, box[j]) != 0) {
                    ent->placement++;
                    AbmapPositionPlyTag(idx);
                    AbmapPlyTagRect(ent, bi);
                    break;
                }
            }
            if (j >= i || ent->placement >= 7) {
                break;
            }
        }
        idx++;
        if (idx >= 7) {
            idx = 0;
        }
    }

    idx = lpamng->currentPlayer;
    for (i = 0; i < 7; i++) {
        AbmGridPoint *ent = &lpamng->points[idx];
        float *bi = box[i];
    retry2:
        for (j = 0; j < 7; j++) {
            if (i != j && AbmapRectsOverlap(bi, box[j]) != 0) {
                ent->placement++;
                AbmapPositionPlyTag(idx);
                AbmapPlyTagRect(ent, bi);
                if (ent->placement < 7) {
                    goto retry2; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                break;
            }
        }
        idx++;
        if (idx >= 7) {
            idx = 0;
        }
    }
}

AbmGridPoint *AbmapSetChrMarker(int i)
{
    AbmGridPoint *p = &lpamng->points[i];
    WorkEnt *e = &lpamng->ents[p->nodeIndex];

    p->x = e->x;
    p->y = e->y;
    p->w8 = 0;
    p->wC = 1.0f;
    p->radius = AbmapNodeRadius(p->nodeIndex);
    return p;
}

void abmap_load_cd_file(int id, void *buf)
{
    SysVt *vt = GetCD();

    vt->f10(0x25);
    vt->readFile(id + 8, buf, 0, 0);
    vt->f8(0);
}

void AbmapCalcBounds(void)
{
    AbmMarker *e = lpamng->markers;
    int n = lpamng->markerCount;

    lpamng->gridMinX = lpamng->gridMinY = lpamng->gridMaxX = lpamng->gridMaxY = 0.0f;
    while (--n != -1) {
        s16 *pt = lpamng->ptsF808[e->sizeIndex];
        int hw = pt[0] / 2;
        int hh = pt[1] / 2;
        float x0 = e->x - hw;
        float y0 = e->y - hh;
        float x1 = e->x + hw;
        float y1 = e->y + hh;

        if (x0 < lpamng->gridMinX) {
            lpamng->gridMinX = x0;
        }
        if (y0 < lpamng->gridMinY) {
            lpamng->gridMinY = y0;
        }
        if (x1 > lpamng->gridMaxX) {
            lpamng->gridMaxX = x1;
        }
        if (y1 > lpamng->gridMaxY) {
            lpamng->gridMaxY = y1;
        }
        e++;
    }
    lpamng->limitMinX = lpamng->gridMinX;
    lpamng->limitMaxX = lpamng->gridMaxX;
    lpamng->limitMinY = lpamng->gridMinY;
    lpamng->limitMaxY = lpamng->gridMaxY;
}

extern char g_AbmapMaxSpheConeErrFmt[];

void setSpheConePrim(void)
{
    int i;
    int j;
    u16 other;
    WorkEnt *e;
    WorkEnt2 *p;

    for (i = 0, e = lpamng->ents; i < lpamng->count; e++, i++) {
        if (e->parameterId != 0xFFFF) {
            j = 0;
            p = 0;
            while ((p = abmap_find_link(i, p, &other, 0, 0)) != 0) {
                if (j >= ABM_MAX_LINKS) {
                    func_002EF240(g_AbmapMaxSpheConeErrFmt, ABM_MAX_LINKS);
                }
                e->links[j++] = p;
            }
            for (; j < ABM_MAX_LINKS; j++) {
                e->links[j] = 0;
            }
        }
    }
}

u8 *abmap_copy_bytes(u8 *dst, u8 *src, int n)
{
    while (n--) {
        *dst++ = *src++;
    }
    return src;
}

typedef struct AbmMapHeader {
    u8 magic;
    u8 pad01;
    u16 markerCount;
    u16 nodeCount;
    u16 linkCount;
    u8 pad08[8];
} AbmMapHeader;

void LoadAbmap(void)
{
    AbmMapHeader *map = (AbmMapHeader *)0x01F00000;
    u8 *src = (u8 *)(map + 1);
    SaveMenu *menu = MsGetSaveMenu();

    map->magic = 0;
    switch ((menu->options.flags >> 14) & 3) {
    case 0:
        abmap_load_cd_file(1, map);
        break;
    case 1:
        abmap_load_cd_file(2, map);
        break;
    default:
        abmap_load_cd_file(3, map);
        break;
    }
    if (map->magic == 0x31) {
        int remainingMarkers;
        int n;
        AbmMarker *marker;
        WorkEnt *node;
        WorkEnt2 *link;
        int validLinks;

        lpamng->markerCount = map->markerCount;
        marker = lpamng->markers;
        remainingMarkers = lpamng->markerCount;
        lpamng->count = map->nodeCount;
        lpamng->count2 = map->linkCount;
        while (--remainingMarkers != -1) {
            src = abmap_copy_bytes((u8 *)marker, src, sizeof(*marker));
            marker++;
        }
        /* Only the first 12 bytes of each node and 8 of each link are on disk. */
        node = lpamng->ents;
        n = lpamng->count;
        while (--n != -1) {
            int rev = 0;

            if (n & 1) rev |= 0x200;
            if (n & 2) rev |= 0x100;
            if (n & 4) rev |= 0x80;
            if (n & 8) rev |= 0x40;
            if (n & 0x10) rev |= 0x20;
            if (n & 0x20) rev |= 0x10;
            if (n & 0x40) rev |= 8;
            if (n & 0x80) rev |= 4;
            if (n & 0x100) rev |= 2;
            if (n & 0x200) rev |= 1;
            src = abmap_copy_bytes((u8 *)node, src, 0xC);
            node->reversedIndex = rev << 6;
            abmap_set_node_cell(node);
            node++;
        }
        validLinks = 0;
        link = lpamng->ents2;
        n = lpamng->count2;
        while (--n != -1) {
            src = abmap_copy_bytes((u8 *)link, src, 8);
            if (link->nodeA != link->nodeB && link->nodeA < lpamng->count && link->nodeB < lpamng->count) {
                validLinks++;
                abmap_set_link_cells(link);
                link++;
            }
        }
        lpamng->count2 = validLinks;
    }
    setSpheConePrim();
    AbmapCalcBounds();
}

float abmap_get_tilt_angle(void);
float AbmapZoomScale(void);

void LoadSaveAbmap(void)
{
    SaveSphereGrid *save = (SaveSphereGrid *)MsGetSaveAbilityMap();
    int i;
    int j;
    int k;

    for (i = 0; i < lpamng->count; i++) {
        WorkEnt *e = &lpamng->ents[i];
        if (e->parameterId != 0xFFFF) {
            SaveSphereNode *sn = &save->nodes[i];
            if (sn->content == 0xFF) {
                e->parameterId = 0xFFFF;
            } else {
                e->parameterId = sn->content;
            }
            e->flags = sn->activatedBy;
        }
    }
    for (j = 0; j < lpamng->count2; j++) {
        WorkEnt2 *e = &lpamng->ents2[j];
        e->traversedMask = save->linkTraversed[j];
    }
    for (k = 0; k < 7; k++) {
        lpamng->points[k].nodeIndex = save->position[k];
    }
    lpamng->tiltPreset = save->tiltPreset;
    lpamng->zoomPreset = save->zoomPreset;
    lpamng->rotation[0] = abmap_get_tilt_angle();
    lpamng->scale[0] = lpamng->scale[1] = AbmapZoomScale();
}

void AbmapStoreSave(void)
{
    SaveSphereGrid *save = (SaveSphereGrid *)MsGetSaveAbilityMap();
    int i;
    int j;

    for (i = 0; i < lpamng->count; i++) {
        WorkEnt *e = &lpamng->ents[i];
        SaveSphereNode *sn = &save->nodes[i];
        sn->content = e->parameterId;
        sn->activatedBy = e->flags;
    }
    for (i = 0; i < lpamng->count2; i++) {
        WorkEnt2 *e = &lpamng->ents2[i];
        save->linkTraversed[i] = e->traversedMask;
    }
    for (j = 0; j < 7; j++) {
        save->position[j] = lpamng->points[j].nodeIndex;
    }
    save->tiltPreset = lpamng->tiltPreset;
    save->zoomPreset = lpamng->zoomPreset;
}

void AbmapSetKindSizes(int a)
{
    unsigned int i;
    S6Hdr *src;
    s16 *dst;

    for (i = 0; i < 8; i++) {
        dst = lpamng->ptsF808[i];
        src = (S6Hdr *)op_oef2_a_get((struct Oef2Hdr *)a, 2, g_AbmapKindSizeIndexTable[i]);
        dst[0] = src->x;
        dst[1] = src->y;
    }
}

extern ShapeAnimation *g_AbmapIconShapePrimaryTable[];
extern ShapeAnimation *g_AbmapIconShapeSecondaryTable[];
extern ShapeAnimation g_AbmapNodeHighlightShapeSmall;
extern ShapeAnimation g_AbmapNodeHighlightShapeMedium;
extern ShapeAnimation g_AbmapNodeHighlightShapeLarge;

void AbmapSetupKindShapes(void)
{
    int i;
    int j;
    u8 *out;
    int c16 = 0x10;

    for (i = 0; i < 0x82; i++) {
        AbmNodeIcon *dst = &lpamng->icons[i];
        AbmNodeParam *p = abmap_get_node_param(i, &out);
        ShapeAnimation *hdr;
        OpShapePacket *tex;
        int off;
        OpShapePacket *tmp;
        register int wshift __asm__("$6"); /* DEBT(REG): match the register used for icon width arithmetic */
        u32 flags;
        int wcmp;
        register u32 w __asm__("$3"); /* DEBT(REG): match the register used for icon width arithmetic */

        hdr = g_AbmapIconShapePrimaryTable[p->icon];
        off = hdr->frames[0].offset;
        tmp = (OpShapePacket *)((u8 *)hdr + off);
        dst->active = tmp;
        tex = tmp;
        hdr = g_AbmapIconShapeSecondaryTable[p->icon];
        off = hdr->frames[0].offset;
        tmp = (OpShapePacket *)((u8 *)hdr + off);
        dst->inactive = tmp;
        if (tex != 0) {
            s16 *v = tex->vertices;
            dst->width = (v[6] - v[0]) >> 4;
            dst->height = (v[7] - v[1]) >> 4;
        } else {
            dst->width = c16;
            dst->height = c16;
        }
        wcmp = dst->width;
        w = (u16)dst->width;
        if (wcmp < 0x18) {
            hdr = &g_AbmapNodeHighlightShapeSmall;
        } else if (wcmp < 0x20) {
            hdr = &g_AbmapNodeHighlightShapeMedium;
        } else {
            hdr = &g_AbmapNodeHighlightShapeLarge;
        }
        wshift = w << 16;
        off = hdr->frames[0].offset;
        flags = p->flags;
        tmp = (OpShapePacket *)((u8 *)hdr + off);
        dst->highlight = tmp;
        dst->scale = (float)(wshift >> 16) * 0.000078125f;
        if (flags == 0 || (flags & 0x8000)) {
            dst->offsets[0].x = 0x1000;
        } else {
            AbmOffset *q = dst->offsets;
            float rad;
            float ang = 0.0f;
            w = wshift >> 17;
            rad = (float)(int)w + 3.0f;
            j = 7;
            do {
                int idx = (int)ang;
                ang += 65536.0f / 7.0f;
                q->x = (int)(eff_sin_t[((u16)idx) >> 4] * rad);
                q->y = -(int)(eff_sin_t[((u16)(idx + 0x4000)) >> 4] * rad);
                q++;
            } while (--j != 0);
        }
    }
}

void AbmapLoadOef(void)
{
    SaveMenu *menu;

    menu = MsGetSaveMenu();
    if (FFXGetLang() != 0) {
        if (((menu->options.flags >> 14) & 3) == 2) {
            abmap_load_cd_file(0xC, g_OpEffectPacketBufPtr);
        } else {
            abmap_load_cd_file(0, g_OpEffectPacketBufPtr);
        }
    } else if (FFXGetLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        if (((menu->options.flags >> 14) & 3) == 2) {
            abmap_load_cd_file(0xC, g_OpEffectPacketBufPtr);
        } else {
            abmap_load_cd_file(0, g_OpEffectPacketBufPtr);
        }
    } else {
        if (((menu->options.flags >> 14) & 3) == 2) {
            abmap_load_cd_file(0xE, g_OpEffectPacketBufPtr);
        } else {
            abmap_load_cd_file(0xD, g_OpEffectPacketBufPtr);
        }
    }
    g_AbmapOef = (int)g_OpEffectPacketBufPtr;
    op_oef2_set2((char *)g_AbmapOef);
    op_oef2_tex_clut_cue_multi((struct Oef2Hdr *)g_AbmapOef, 0, 0x23, 0x100);
    op_oef2_tex_clut_cue_trans(0x100);
    op_oef2_tex_clut_cue_multi((struct Oef2Hdr *)g_AbmapOef, 0x24, 1000, 0x100);
    op_oef2_tex_clut_cue_trans(0x100);
    op_oef2_tex_clut_ovl_trans(0x100);
    op_oef2_tex_clut_ovl_clear(0x100);
    AbmapSetKindSizes(g_AbmapOef);
    AbmapSetupKindShapes();
}

void abmap_init_ppp(void)
{
    g_AbmapRunning = 0;
    op_et_tex_load_triger(0);
    op_tex_vdisp_load_triger(0);
    if (g_AbmapPppInitDone == 0) {
        g_AbmapPppInitDone = 1;
        _pppInitData(&g_AbmapPppHeapCfg, &g_AbmapPppProps);
    }
}

void eiAbmTerm(void) {
    op_et_tex_load_triger(1);
    op_tex_vdisp_load_triger(1);
}
