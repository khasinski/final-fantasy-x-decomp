/* tu_282 0x258140-0x25aeb0: low; ~ei (config/tu_map.tsv) */
/* Data side of the Sphere Grid screen. It loads the map of nodes and links and the textures for the grid type in the
 * save, and copies activated nodes, links and positions from and to the save. It finds the S.Lv cost of the nodes a
 * character can reach and the path to one, uses a sphere on a node, and builds the curves of the links and the places
 * of the name tags. It also sums the activated nodes into each character's stat bonuses and commands. */
#include "common.h"
#include "ffx/abmap_ids.h"
#include "ffx/battle_ids.h"
#include "ffx/menu_work_addr.h"
#include "ffx/oef2_range.h"
#include "abm_vu0.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/op_sif_ext.h"
#include "ffx/status_history.h"
#include "ffx/particle_work_ext.h"

AbmLink *abmap_find_link(u16 id, AbmLink *from, u16 *other, u8 mask, u8 val)
{
    AbmWork *w = lpamng;
    AbmLink *end = &w->links[w->linkCount];
    AbmLink *p = w->links;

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
    AbmLink *e = lpamng->links;
    int n = lpamng->linkCount;

    while (--n != -1) {
        e->linkFlags &= mask;
        e++;
    }
}

void abmap_set_link_flags(u8 mask)
{
    AbmLink *e = lpamng->links;
    int n = lpamng->linkCount;

    while (--n != -1) {
        e->linkFlags |= mask;
        e++;
    }
}

void AbmapFlagConnectedLinks(u8 mask)
{
    AbmNode *e = lpamng->nodes;
    AbmLink *p;
    u16 other;
    u8 *out;
    int i;

    for (i = 0; i < lpamng->nodeCount; e++, i++) {
        if (e->parameterId != ABM_NO_PARAM && (abmap_get_node_param(e->parameterId, &out)->flags & ABM_NODE_LOCKED)) {
            p = 0;
            while ((p = abmap_find_link(i, p, &other, 0, 0)) != 0) {
                p->linkFlags |= mask;
            }
        }
    }
}

void AbmapMaskNodeFlags(u8 mask)
{
    AbmNode *e = lpamng->nodes;
    int n = lpamng->nodeCount;

    while (--n != -1) {
        if (e->parameterId != ABM_NO_PARAM) {
            e->selectionFlags &= mask;
        }
        e++;
    }
}

void abmap_set_node_flags(u8 mask)
{
    AbmNode *e = lpamng->nodes;
    int n = lpamng->nodeCount;

    while (--n != -1) {
        if (e->parameterId != ABM_NO_PARAM) {
            e->selectionFlags |= mask;
        }
        e++;
    }
}

void abmap_select_nodes_by_cost(int levels, u8 mask)
{
    u32 lim = (levels * ABM_COST_PER_LEVEL) & 0xFFFC;
    AbmNode *e = lpamng->nodes;
    int n = lpamng->nodeCount;

    while (--n != -1) {
        if (e->parameterId != ABM_NO_PARAM && e->quarterCost <= lim) {
            e->selectionFlags |= mask;
        }
        e++;
    }
}

void abmap_set_node_costs(u16 val)
{
    AbmNode *e = lpamng->nodes;
    int n = lpamng->nodeCount;

    while (--n != -1) {
        if (e->parameterId != ABM_NO_PARAM) {
            e->quarterCost = val;
        }
        e++;
    }
}

/* Relax the cost of each reachable node. A link on the recursion stack
 * cannot be reused until we backtrack. A cheaper route can revisit a node. */
int AbmapCalcMoveCost(u16 id, u16 dist)
{
    u16 next_dist = g_AbmapMoveLinkCost + dist;
    AbmLink **links;
    int i;

    if (next_dist > g_AbmapMoveCostLimit) {
        return 1;
    }
    if (next_dist >= lpamng->nodes[id].quarterCost) {
        return 1;
    }
    lpamng->nodes[id].quarterCost = next_dist;
    links = lpamng->nodes[id].links;
    i = ABM_MAX_LINKS;
    do {
        AbmLink *e = *links++;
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

void AbmapCalcMoveCosts(u16 start, u16 levels, int player)
{
    abmap_set_node_costs(ABM_UNREACHABLE);
    abmap_mask_link_flags(~(ABM_LINK_VISITING | ABM_LINK_BLOCKED | ABM_LINK_REACHABLE | ABM_LINK_PENDING));
    AbmapFlagConnectedLinks(ABM_LINK_BLOCKED);
    g_AbmapMoveCostLimit = levels * ABM_COST_PER_LEVEL;
    g_AbmapMoveTraversedBit = 1 << player;
    g_AbmapMoveLinkCost = 0;
    AbmapCalcMoveCost(start, 0);
}

/* Walk downhill from cur until *out is the first link from start. */
u16 AbmapFindNextConnectingNode(u16 start, u16 cur, AbmLink **out)
{
    u16 other;
    u16 best_id;
    u16 best_cost;
    AbmLink *p;

    if (start == cur) {
        return cur;
    }
    for (;;) {
        best_id = ABM_NO_NODE;
        best_cost = ABM_UNREACHABLE;
        p = 0;
        while ((p = abmap_find_link(cur, p, &other, 0, 0)) != 0) {
            if (lpamng->nodes[other].quarterCost < best_cost) {
                best_cost = lpamng->nodes[other].quarterCost;
                best_id = other;
                *out = p;
            }
        }
        if (best_id == ABM_NO_NODE) {
            return ABM_NO_NODE;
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

int AbmapItemEffectAtNode(int player, int nodeIndex, int itemId);
int abmap_para_get_special(int action, int nodeIndex, int player);
void abmap_get_panel(int ch, int idx);

void AbmapTryUseItem(int ch, int idx, int item)
{
    u8 *out;
    AbmSphereParam *p;

    if ((lpamng->nodes[idx].selectionFlags & ABM_TARGET) != 0) {
        if (AbmapItemEffectAtNode(ch, idx, item) != 0) {
            if (MsSaveItemUse(item, -1) == 0) {
                p = abmap_get_item_sphere_param(item, &out);
                if (p->special != ABM_SPHERE_ACTIVATE) {
                    abmap_para_get_special(p->special, idx, ch);
                } else {
                    abmap_get_panel(ch, idx);
                }
            }
        }
    }
}

typedef struct {
    int v[BTL_MAIN_PARTY];
} EiArr7;

extern EiArr7 g_EiAbmParaChrIds;

/* Node parameters store HP in units of 50 and MP in units of 5. The remaining
 * bonuses occupy single bytes in the player's battle parameters. */
void eiAbmParaGet(int player)
{
    int i;
    EiArr7 characters = g_EiAbmParaChrIds;
    u8 *out;
    s64 hpUnits = 0;
    s64 mpUnits = 0;
    int strength = 0;
    int defense = 0;
    int magic = 0;
    int magicDefense = 0;
    int agility = 0;
    int luck = 0;
    int evasion = 0;
    int accuracy = 0;
    SphereGridBonuses *dst = MsGetAbilityMap(characters.v[player]);
    SaveSphereGrid *save = MsGetSaveAbilityMap();

    for (i = 0; i < ABM_NODE_CAPACITY; i++) {
        if ((save->nodes[i].activatedBy >> player) & 1) {
            AbmNodeParam *ent = abmap_get_node_param(save->nodes[i].content, &out);
            u16 f = ent->flags;

            if (f & ABM_NODE_STRENGTH) strength += ent->amount;
            if (f & ABM_NODE_DEFENSE) defense += ent->amount;
            if (f & ABM_NODE_MAGIC) magic += ent->amount;
            if (f & ABM_NODE_MAGIC_DEFENSE) magicDefense += ent->amount;
            if (f & ABM_NODE_AGILITY) agility += ent->amount;
            if (f & ABM_NODE_LUCK) luck += ent->amount;
            if (f & ABM_NODE_EVASION) evasion += ent->amount;
            if (f & ABM_NODE_ACCURACY) accuracy += ent->amount;
            if (f & ABM_NODE_HP) hpUnits += ent->amount;
            if (f & ABM_NODE_MP) mpUnits += ent->amount;
            MsAbilityMapSetCommand(characters.v[player], ent->commandId);
        }
    }
    if (hpUnits > 0xFFFFFFFF) hpUnits = 0xFFFFFFFF;
    if (mpUnits > 0xFFFFFFFF) mpUnits = 0xFFFFFFFF;
    if (strength > 0xFF) strength = 0xFF;
    if (defense > 0xFF) defense = 0xFF;
    if (magic > 0xFF) magic = 0xFF;
    if (magicDefense > 0xFF) magicDefense = 0xFF;
    if (agility > 0xFF) agility = 0xFF;
    if (luck > 0xFF) luck = 0xFF;
    if (evasion > 0xFF) evasion = 0xFF;
    if (accuracy > 0xFF) accuracy = 0xFF;
    dst->hpUnits = hpUnits;
    dst->mpUnits = mpUnits;
    dst->stats[0] = strength;
    dst->stats[1] = defense;
    dst->stats[2] = magic;
    dst->stats[3] = magicDefense;
    dst->stats[4] = agility;
    dst->stats[5] = luck;
    dst->stats[6] = evasion;
    dst->stats[7] = accuracy;
}

void abmap_update_all_para(void)
{
    int i;

    MsInitChrAbilityMap();
    for (i = 0; i < BTL_MAIN_PARTY; i++) {
        eiAbmParaGet(i);
    }
    MsSetSaveParamAll();
}

float AbmapGetNodePosRadius(u16 id, float *out)
{
    if (id != ABM_NO_NODE) {
        AbmNode *e = &lpamng->nodes[id];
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

/* Follow the shorter arc around the link center. The end nodes may be
 * at different distances from it, so interpolate the radius too. */
void AbmapUpdateMovingChrPos(float *out, float *p0, float *p1, float *center, float t)
{
    float v0[4];
    float v1[4];
    float startAngle;
    float endAngle;
    float delta;
    float startRadius;
    float endRadius;
    s16 idx;

    v0[0] = p0[0] - center[0];
    v0[1] = p0[1] - center[1];
    v0[2] = 0;
    v0[3] = 1.0f;
    startAngle = atan2f(v0[1], v0[0]);

    v1[0] = p1[0] - center[0];
    v1[1] = p1[1] - center[1];
    v1[2] = 0;
    v1[3] = 1.0f;
    endAngle = atan2f(v1[1], v1[0]);

    VU0_ABM_NORMALIZE_XYZ(startRadius, v0);
    VU0_ABM_NORMALIZE_XYZ(endRadius, v1);

    delta = endAngle - startAngle;
    if (endAngle >= startAngle) {
        if (delta > 3.1415927f) {
            delta -= 6.2831855f;
        }
    } else {
        if (delta < -3.1415927f) {
            delta += 6.2831855f;
        }
    }
    startAngle += delta * t;
    startRadius += (endRadius - startRadius) * t;
    idx = (s32)(startAngle * 32768.0f / 3.1415927f);
    out[0] = eff_sin_t[((u16)(idx + 0x4000)) >> 4] * startRadius + center[0];
    out[1] = eff_sin_t[((u16)idx) >> 4] * startRadius + center[1];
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
    VU0_ABM_NORMALIZE_XYZ(tmp, diff);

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

/* Trim the arc at both node rims. Average adjacent tangents to orient
 * the left and right edges of the strip at each interior sample. */
AbmLinkSample *AbmapCalcLinkPointsCurved(AbmLinkSample *sample, float *p0, float *p1, float *center, float r0, float r1, u8 *cnt)
{
    float pts[10][2];
    float v0[4];
    float v1[4];
    float t0[4];
    float t1[4];
    float startAngle;
    float endAngle;
    float delta;
    float angle;
    float startRadius;
    float endRadius;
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
    float arc;
    u32 dummy;

    v0[0] = p0[0] - center[0];
    v0[1] = p0[1] - center[1];
    v0[2] = 0;
    v0[3] = 1.0f;
    startAngle = atan2f(v0[1], v0[0]);

    v1[0] = p1[0] - center[0];
    v1[1] = p1[1] - center[1];
    v1[2] = 0;
    v1[3] = 1.0f;
    endAngle = atan2f(v1[1], v1[0]);

    VU0_ABM_NORMALIZE_XYZ(startRadius, v0);
    VU0_ABM_NORMALIZE_XYZ(endRadius, v1);

    delta = endAngle - startAngle;
    if (endAngle >= startAngle) {
        if (delta > 3.1415927f) {
            delta -= 6.2831855f;
        }
    } else {
        if (delta < -3.1415927f) {
            delta += 6.2831855f;
        }
    }
    if (delta > 0.0f) {
        angle = startAngle + r0 / startRadius;
        arc = delta - r0 / startRadius - r1 / endRadius;
    } else {
        angle = startAngle - r0 / startRadius;
        arc = delta + r0 / startRadius + r1 / endRadius;
    }
    len = arc * (startRadius + endRadius);
    if (len < 0.0f) {
        len = -len;
    }
    n = (s32)(len / 20.0f);
    if (n < 2) {
        n = 2;
    } else if (n >= 7) {
        n = 6;
    }
    rstep = 1.0f / (n + 1);
    n += 3;
    pts[0][0] = p0[0];
    pts[0][1] = p0[1];
    pts[n][0] = p1[0];
    pts[n][1] = p1[1];
    n--;
    step = arc * rstep;
    rstep = rstep * (endRadius - startRadius);
    i = n;
    *cnt = i;
    rad = startRadius;
    q = pts[1];
    do {
        i--;
        idx = (s32)(angle * 32768.0f / 3.1415927f);
        angle += step;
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
        VU0_ABM_NORMALIZE_XYZ(dummy, t0);
        t1[0] = q[2] - q[0];
        t1[1] = nq[1] - q[1];
        t1[2] = 0;
        t1[3] = 1.0f;
        VU0_ABM_NORMALIZE_XYZ(dummy, t1);
        t0[0] = t0[0] + t1[0];
        t0[1] = t0[1] + t1[1];
        t0[2] = 0;
        t0[3] = 1.0f;
        VU0_ABM_NORMALIZE_XYZ(dummy, t0);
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


AbmLinkSample *abmap_calc_one_link_points(AbmLink *l)
{
    float v0[4];
    float v1[4];
    float v2[4];
    AbmLinkSample *sample = l->samples;
    float r0 = AbmapGetNodePosRadius(l->nodeA, v0);
    float r1 = AbmapGetNodePosRadius(l->nodeB, v1);

    if (l->centerNode == ABM_NO_NODE) {
        sample = AbmapCalcLinkPointsStraight(sample, v0, v1, r0, r1, &l->sampleCount);
    } else {
        AbmapGetNodePosRadius(l->centerNode, v2);
        sample = AbmapCalcLinkPointsCurved(sample, v0, v1, v2, r0, r1, &l->sampleCount);
    }
    return sample;
}

void AbmapCalcLinkPoints(void)
{
    AbmLink *l = lpamng->links;
    int n = lpamng->linkCount;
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
    lpamng->nextSample = (AbmLinkSample *)ABM_SAMPLE_ADDR;
    AbmapCalcLinkPoints();
}

float abmap_get_icon_radius(int parameterId)
{
    s16 v = lpamng->icons[parameterId].width;

    return (v >> 1) + 3.0f;
}

float AbmapNodeRadius(int i)
{
    return abmap_get_icon_radius(lpamng->nodes[i].parameterId);
}

AbmGridPoint *AbmapInitPlyTag(int i, int idx, float f40, int color0, int color1, int color2)
{
    AbmGridPoint *p = &lpamng->points[i];
    AbmNode *e = &lpamng->nodes[idx];
#ifndef FFX_ABM_FIXED_TAGS
    int w;
    int h;
#endif

    p->nodeIndex = idx;
    p->x = e->x;
    p->y = e->y;
    p->z = 0;
    p->w = 1.0f;
    p->radius = AbmapNodeRadius(idx);
    p->f40 = f40;
    p->initialColors[0] = color0;
    p->initialColors[1] = color1;
    p->initialColors[2] = color2;
    p->placement = 0;
    if (i < BTL_MAIN_PARTY) {
#ifdef FFX_ABM_FIXED_TAGS
        p->name = (u8 *)MsGetSaveChrName(i);
#else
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
#endif
    }
    return p;
}

#ifdef FFX_ABM_FIXED_TAGS
/* Each side of the marker has its own pre-drawn label background. */
extern ShapeAnimation *g_AbmapActiveTags[4];
extern ShapeAnimation *g_AbmapOtherTags[4];
#ifndef FFX_TARGET_JP
extern ShapeAnimation *g_AbmapActiveTagsWide[4];
extern ShapeAnimation *g_AbmapOtherTagsWide[4];
#endif

void AbmapSetTagShape(int i)
{
    AbmGridPoint *p = &lpamng->points[i];
    ShapeAnimation *anim;

    if (i == lpamng->currentPlayer) {
#ifdef FFX_TARGET_JP
        anim = g_AbmapActiveTags[p->placement & ABM_TAG_SIDE_MASK];
#else
        if (FFXGetLang() == 0) {
            anim = g_AbmapActiveTags[p->placement & ABM_TAG_SIDE_MASK];
        } else {
            anim = g_AbmapActiveTagsWide[p->placement & ABM_TAG_SIDE_MASK];
        }
#endif
    } else {
#ifdef FFX_TARGET_JP
        anim = g_AbmapOtherTags[p->placement & ABM_TAG_SIDE_MASK];
#else
        if (FFXGetLang() == 0) {
            anim = g_AbmapOtherTags[p->placement & ABM_TAG_SIDE_MASK];
        } else {
            anim = g_AbmapOtherTagsWide[p->placement & ABM_TAG_SIDE_MASK];
        }
#endif
    }
    p->labelShape = shapePacketAt(anim, anim->frames[0].offset);
}

void AbmapRefreshTagShapes(void)
{
    int i;

    for (i = 0; i < BTL_MAIN_PARTY; i++) {
        AbmapSetTagShape(i);
    }
}
#else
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
    h->labelPadding = 14;
    g_AbmapPlyTagNameWidth = h->nameWidth;
    g_AbmapPlyTagNameHeight = h->nameHeight;
    g_AbmapPlyTagLabelWidth = g_AbmapPlyTagNameWidth + 14;
    g_AbmapPlyTagLabelHeight = g_AbmapPlyTagNameHeight + 2;
    g_AbmapPlyTagLabelOffsetX = 0;
    g_AbmapPlyTagLabelOffsetY = 0;
    g_AbmapPlyTagLabelOffsetXAlt = (g_AbmapPlyTagLabelHeight + 2) / 2 * 16;
    g_AbmapPlyTagLabelOffsetYAlt = (g_AbmapPlyTagLabelHeight + 2) * 16;
    g_AbmapPlyTagTextOffsetXRight = 11;
    g_AbmapPlyTagTextMarginLeft = 10;
    g_AbmapPlyTagTextOffsetYUpper = -18;
    g_AbmapPlyTagTextOffsetYLower = 0;
    h->halfLabelHeight = g_AbmapPlyTagLabelHeight >> 1;
    h->labelHeight = g_AbmapPlyTagLabelHeight;
}

#endif

static inline void abmap_tag_position(AbmGridPoint *p, u32 ang)
{
    p->labelPos[0] = eff_sin_t[((ang + 0x4000) & 0xFFFF) >> 4] * p->radius + p->x;
    p->labelPos[1] = -eff_sin_t[ang >> 4] * p->radius + p->y;
    p->labelPos[2] = 0.0f;
    p->labelPos[3] = 1.0f;
}

#ifdef FFX_ABM_FIXED_TAGS
static inline AbmGridPoint *abmap_fixed_tag(int i, int wide)
{
    AbmGridPoint *p = &lpamng->points[i];
    u32 ang = ((p->placement & ABM_TAG_SIDE_MASK) << 14) | 0x2000;
    s32 dx, dy;

    abmap_tag_position(p, ang);
    if ((p->placement & ABM_TAG_SHIFTED) == 0) {
        dx = 0;
        dy = 0;
    } else {
        dx = wide ? 160 : 128;
        dy = wide ? 336 : 256;
    }
    switch (p->placement & ABM_TAG_SIDE_MASK) {
    case ABM_TAG_UPPER_RIGHT:
        p->labelOffsetX16 = wide ? dx + 32 : dx;
        p->labelOffsetY16 = -dy;
        p->textOffsetX = wide ? 8 : 6;
        p->textOffsetY = wide ? -16 : -13;
        break;
    case ABM_TAG_UPPER_LEFT:
        p->labelOffsetX16 = -dx;
        p->labelOffsetY16 = -dy;
        p->textOffsetX = wide ? -120 : -76;
        p->textOffsetY = wide ? -16 : -13;
        break;
    case ABM_TAG_LOWER_LEFT:
        p->labelOffsetX16 = -dx;
        p->labelOffsetY16 = dy;
        p->textOffsetX = wide ? -120 : -76;
        p->textOffsetY = 0;
        break;
    case ABM_TAG_LOWER_RIGHT:
        p->labelOffsetX16 = wide ? dx + 32 : dx;
        p->labelOffsetY16 = dy;
        p->textOffsetX = wide ? 8 : 6;
        p->textOffsetY = 0;
        break;
    }
    AbmapSetTagShape(i);
    return p;
}

#ifndef FFX_TARGET_JP
AbmGridPoint *AbmapPositionPlyTagNarrow(int i)
{
    return abmap_fixed_tag(i, 0);
}

AbmGridPoint *AbmapPositionPlyTagWide(int i)
{
    return abmap_fixed_tag(i, 1);
}
#endif

AbmGridPoint *AbmapPositionPlyTag(int i)
{
#ifdef FFX_TARGET_JP
    return abmap_fixed_tag(i, 0);
#else
    if (FFXGetLang() == 0) {
        return AbmapPositionPlyTagNarrow(i);
    }
    return AbmapPositionPlyTagWide(i);
#endif
}
#else
AbmGridPoint *AbmapPositionPlyTag(int i)
{
    AbmGridPoint *p = &lpamng->points[i];
    u32 ang = ((p->placement & ABM_TAG_SIDE_MASK) << 14) | 0x2000;
    s32 dx;
    s32 dy;

    AbmapSetupPlyTag(p);
    abmap_tag_position(p, ang);
    if ((p->placement & ABM_TAG_SHIFTED) == 0) {
        dx = g_AbmapPlyTagLabelOffsetX;
        dy = g_AbmapPlyTagLabelOffsetY;
    } else {
        dx = g_AbmapPlyTagLabelOffsetXAlt;
        dy = g_AbmapPlyTagLabelOffsetYAlt;
    }
    switch (p->placement & ABM_TAG_SIDE_MASK) {
    case ABM_TAG_UPPER_RIGHT:
        p->labelOffsetX16 = dx;
        p->labelOffsetY16 = -dy;
        p->textOffsetX = g_AbmapPlyTagTextOffsetXRight;
        p->textOffsetY = g_AbmapPlyTagTextOffsetYUpper;
        break;
    case ABM_TAG_UPPER_LEFT:
        p->labelOffsetX16 = -dx;
        p->labelOffsetY16 = -dy;
        p->textOffsetX = -g_AbmapPlyTagTextMarginLeft - g_AbmapPlyTagNameWidth;
        p->textOffsetY = g_AbmapPlyTagTextOffsetYUpper;
        break;
    case ABM_TAG_LOWER_LEFT:
        p->labelOffsetX16 = -dx;
        p->labelOffsetY16 = dy;
        p->textOffsetX = -g_AbmapPlyTagTextMarginLeft - g_AbmapPlyTagNameWidth;
        p->textOffsetY = g_AbmapPlyTagTextOffsetYLower;
        break;
    case ABM_TAG_LOWER_RIGHT:
        p->labelOffsetX16 = dx;
        p->labelOffsetY16 = dy;
        p->textOffsetX = g_AbmapPlyTagTextOffsetXRight;
        p->textOffsetY = g_AbmapPlyTagTextOffsetYLower;
        break;
    }
    return p;
}
#endif

/* A label behind the camera cannot overlap another label. */
#define ABM_TAG_HIDDEN 1.0e11f
typedef struct AbmTagRect {
    float left, top, right, bottom;
} AbmTagRect;

#ifdef FFX_ABM_FIXED_TAGS
#define TAG_WIDTH (wide ? 128.0f : 70.0f)
#define TAG_HEIGHT (wide ? 20.0f : 14.0f)
#else
#define TAG_WIDTH ((float)g_AbmapPlyTagLabelWidth)
#define TAG_HEIGHT ((float)g_AbmapPlyTagLabelHeight)
#endif

static inline void abmap_tag_rect(AbmGridPoint *obj, AbmTagRect *out, int wide)
{
    float v[4];
    float x;
    float y;

#ifndef FFX_ABM_FIXED_TAGS
    AbmapSetupPlyTag(obj);
#endif
    {
        u8 *m = lpamng->gridToScreen;
        float *p = obj->labelPos;
        VU0_ABM_APPLY_POINT_SRC_FIRST(v, m, p);
    }
    if (v[3] <= 0.0f) {
        out->left = ABM_TAG_HIDDEN;
        return;
    }
    VU0_ABM_PERSP_DIV_TO(v, v, v[3]);
    x = v[0] + (float)(obj->labelOffsetX16 >> 4);
    y = v[1] + (float)(obj->labelOffsetY16 >> 4);
    v[0] = x;
    v[1] = y;
    switch (obj->placement & ABM_TAG_SIDE_MASK) {
    case ABM_TAG_UPPER_RIGHT:
        out->left = wide ? x + 32.0f : x;
        out->top = y - TAG_HEIGHT;
        out->right = x + TAG_WIDTH;
        out->bottom = y;
        break;
    case ABM_TAG_UPPER_LEFT:
        out->left = x - TAG_WIDTH;
        out->top = y - TAG_HEIGHT;
        out->right = x;
        out->bottom = y;
        break;
    case ABM_TAG_LOWER_LEFT:
        out->left = x - TAG_WIDTH;
        out->top = y;
        out->right = x;
        out->bottom = y + TAG_HEIGHT;
        break;
    case ABM_TAG_LOWER_RIGHT:
        out->left = wide ? x + 32.0f : x;
        out->top = y;
        out->right = x + TAG_WIDTH;
        out->bottom = y + TAG_HEIGHT;
        break;
    }
}

#undef TAG_WIDTH
#undef TAG_HEIGHT

#if defined(FFX_ABM_FIXED_TAGS) && !defined(FFX_TARGET_JP)
void AbmapPlyTagRectNarrow(AbmGridPoint *obj, AbmTagRect *out)
{
    abmap_tag_rect(obj, out, 0);
}

void AbmapPlyTagRectWide(AbmGridPoint *obj, AbmTagRect *out)
{
    abmap_tag_rect(obj, out, 1);
}

void AbmapPlyTagRect(AbmGridPoint *obj, AbmTagRect *out)
{
    if (FFXGetLang() == 0) {
        AbmapPlyTagRectNarrow(obj, out);
    } else {
        AbmapPlyTagRectWide(obj, out);
    }
}
#else
void AbmapPlyTagRect(AbmGridPoint *obj, AbmTagRect *out)
{
    abmap_tag_rect(obj, out, 0);
}
#endif

int AbmapRangesOverlap(float minA, float maxA, float minB, float maxB) {
    if (minA < minB) {
        return minB <= maxA;
    }
    if (minB < minA) {
        return minA <= maxB;
    }
    return 1;
}

int AbmapRectsOverlap(AbmTagRect *a, AbmTagRect *b)
{
    if (a->left == ABM_TAG_HIDDEN) {
        return 0;
    }
    if (b->left == ABM_TAG_HIDDEN) {
        return 0;
    }
    if (AbmapRangesOverlap(a->left, a->right, b->left, b->right) == 0) {
        return 0;
    }
    return AbmapRangesOverlap(a->top, a->bottom, b->top, b->bottom) != 0;
}

/* Place the current player first. Each label tries four corners, then
 * the same corners shifted outward. The second pass checks all pairs. */
void AbmapSpreadPlyTags(void)
{
    AbmTagRect box[BTL_MAIN_PARTY];
    AbmGridPoint *ent;
    int i;
    int idx;

    for (i = 0; i < BTL_MAIN_PARTY; i++) {
        lpamng->points[i].placement = 0;
        AbmapPositionPlyTag(i);
    }

    idx = lpamng->currentPlayer;
    for (i = 0; i < BTL_MAIN_PARTY; i++) {
        AbmTagRect *bi = &box[i];
        int j;

        ent = &lpamng->points[idx];
        AbmapPlyTagRect(ent, bi);
        while (1) {
            for (j = 0; j < i; j++) {
                if (AbmapRectsOverlap(bi, &box[j]) != 0) {
                    ent->placement++;
                    AbmapPositionPlyTag(idx);
                    AbmapPlyTagRect(ent, bi);
                    break;
                }
            }
            if (j >= i || ent->placement >= ABM_TAG_LAST) {
                break;
            }
        }
        if (++idx >= BTL_MAIN_PARTY) {
            idx = 0;
        }
    }

    idx = lpamng->currentPlayer;
    for (i = 0; i < BTL_MAIN_PARTY; i++) {
        AbmTagRect *bi = &box[i];
        int j;

        ent = &lpamng->points[idx];
        while (1) {
            for (j = 0; j < BTL_MAIN_PARTY; j++) {
                if (i != j && AbmapRectsOverlap(bi, &box[j]) != 0) {
                    ent->placement++;
                    AbmapPositionPlyTag(idx);
                    AbmapPlyTagRect(ent, bi);
                    break;
                }
            }
            if (j >= BTL_MAIN_PARTY || ent->placement >= ABM_TAG_LAST) {
                break;
            }
        }
        if (++idx >= BTL_MAIN_PARTY) {
            idx = 0;
        }
    }
}

AbmGridPoint *AbmapSetChrMarker(int i)
{
    AbmGridPoint *p = &lpamng->points[i];
    AbmNode *e = &lpamng->nodes[p->nodeIndex];

    p->x = e->x;
    p->y = e->y;
    p->z = 0;
    p->w = 1.0f;
    p->radius = AbmapNodeRadius(p->nodeIndex);
    return p;
}

void abmap_load_cd_file(int id, void *buf)
{
    SysVt *vt = GetCD();

    vt->selectGroup(ABM_ASSET_GROUP);
    vt->readFile(id + ABM_ASSET_BASE, buf, 0, 0);
    vt->sync(0);
}

void AbmapCalcBounds(void)
{
    AbmMarker *e = lpamng->markers;
    int n = lpamng->markerCount;

    lpamng->gridMinX = lpamng->gridMinY = lpamng->gridMaxX = lpamng->gridMaxY = 0.0f;
    while (--n != -1) {
        s16 *pt = lpamng->markerSizes[e->sizeIndex];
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
    AbmNode *e;
    AbmLink *p;

    for (i = 0, e = lpamng->nodes; i < lpamng->nodeCount; e++, i++) {
        if (e->parameterId != ABM_NO_PARAM) {
            j = 0;
            p = 0;
            while ((p = abmap_find_link(i, p, &other, 0, 0)) != 0) {
                if (j >= ABM_MAX_LINKS) {
                    printf(g_AbmapMaxSpheConeErrFmt, ABM_MAX_LINKS);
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
    AbmMapHeader *map = (AbmMapHeader *)TO_BUF_CMD_REC_ADDR;
    u8 *src = (u8 *)(map + 1);
#ifndef FFX_TARGET_JP
    SaveMenu *menu = MsGetSaveMenu();
#endif

    map->magic = 0;
#ifdef FFX_TARGET_JP
    abmap_load_cd_file(ABM_FILE_LAYOUT_0, map);
#else
    switch ((menu->options.flags >> SAVE_OPTION_SPHERE_GRID) & SAVE_OPTION_SPHERE_GRID_MASK) {
    case ABM_GRID_TYPE_0:
        abmap_load_cd_file(ABM_FILE_LAYOUT_0, map);
        break;
    case ABM_GRID_TYPE_1:
        abmap_load_cd_file(ABM_FILE_LAYOUT_1, map);
        break;
    default:
        abmap_load_cd_file(ABM_FILE_LAYOUT_2, map);
        break;
    }
#endif
    if (map->magic == ABM_MAP_MAGIC) {
        int remainingMarkers;
        int n;
        AbmMarker *marker;
        AbmNode *node;
        AbmLink *link;
        int validLinks;

        lpamng->markerCount = map->markerCount;
        marker = lpamng->markers;
        remainingMarkers = lpamng->markerCount;
        lpamng->nodeCount = map->nodeCount;
        lpamng->linkCount = map->linkCount;
        while (--remainingMarkers != -1) {
            src = abmap_copy_bytes((u8 *)marker, src, sizeof(*marker));
            marker++;
        }
        /* Only the first 12 bytes of each node and 8 of each link are on disk. */
        node = lpamng->nodes;
        n = lpamng->nodeCount;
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
            src = abmap_copy_bytes((u8 *)node, src, offsetof(AbmNode, links));
            node->reversedIndex = rev << 6;
            abmap_set_node_cell(node);
            node++;
        }
        validLinks = 0;
        link = lpamng->links;
        n = lpamng->linkCount;
        while (--n != -1) {
            src = abmap_copy_bytes((u8 *)link, src, offsetof(AbmLink, cellA));
            if (link->nodeA != link->nodeB && link->nodeA < lpamng->nodeCount && link->nodeB < lpamng->nodeCount) {
                validLinks++;
                abmap_set_link_cells(link);
                link++;
            }
        }
        lpamng->linkCount = validLinks;
    }
    setSpheConePrim();
    AbmapCalcBounds();
}

float abmap_get_tilt_angle(void);
float AbmapZoomScale(void);

void LoadSaveAbmap(void)
{
    SaveSphereGrid *save = MsGetSaveAbilityMap();
    int i;
    int j;
    int k;

    for (i = 0; i < lpamng->nodeCount; i++) {
        AbmNode *e = &lpamng->nodes[i];
        if (e->parameterId != ABM_NO_PARAM) {
            SaveSphereNode *sn = &save->nodes[i];
            if (sn->content == 0xFF) {
                e->parameterId = ABM_NO_PARAM;
            } else {
                e->parameterId = sn->content;
            }
            e->activatedBy = sn->activatedBy;
        }
    }
    for (j = 0; j < lpamng->linkCount; j++) {
        AbmLink *e = &lpamng->links[j];
        e->traversedMask = save->linkTraversed[j];
    }
    for (k = 0; k < BTL_MAIN_PARTY; k++) {
        lpamng->points[k].nodeIndex = save->position[k];
    }
    lpamng->tiltPreset = save->tiltPreset;
    lpamng->zoomPreset = save->zoomPreset;
    lpamng->rotation[0] = abmap_get_tilt_angle();
    lpamng->scale[0] = lpamng->scale[1] = AbmapZoomScale();
}

void AbmapStoreSave(void)
{
    SaveSphereGrid *save = MsGetSaveAbilityMap();
    int i;
    int j;

    for (i = 0; i < lpamng->nodeCount; i++) {
        AbmNode *e = &lpamng->nodes[i];
        SaveSphereNode *sn = &save->nodes[i];
        sn->content = e->parameterId;
        sn->activatedBy = e->activatedBy;
    }
    for (i = 0; i < lpamng->linkCount; i++) {
        AbmLink *e = &lpamng->links[i];
        save->linkTraversed[i] = e->traversedMask;
    }
    for (j = 0; j < BTL_MAIN_PARTY; j++) {
        save->position[j] = lpamng->points[j].nodeIndex;
    }
    save->tiltPreset = lpamng->tiltPreset;
    save->zoomPreset = lpamng->zoomPreset;
}

void AbmapSetKindSizes(struct Oef2Hdr *oef)
{
    unsigned int i;
    Oef2Texture *src;
    s16 *dst;

    for (i = 0; i < 8; i++) {
        dst = lpamng->markerSizes[i];
        src = op_oef2_a_get(oef, 2, g_AbmapKindSizeIndexTable[i]);
        dst[0] = src->width;
        dst[1] = src->height;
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
    int fallbackSize = 0x10;

    for (i = 0; i < ABM_ICON_COUNT; i++) {
        AbmNodeIcon *dst = &lpamng->icons[i];
        AbmNodeParam *p = abmap_get_node_param(i, &out);
        ShapeAnimation *anim;
        OpShapePacket *shape;

        /* shapePacketAt moves the active pointer to a1 before its store.
         * Keep the byte offsets explicit for the three first frames. */
        anim = g_AbmapIconShapePrimaryTable[p->icon];
        shape = (OpShapePacket *)((u8 *)anim + anim->frames[0].offset);
        dst->active = shape;
        anim = g_AbmapIconShapeSecondaryTable[p->icon];
        shape = (OpShapePacket *)((u8 *)anim + anim->frames[0].offset);
        dst->inactive = shape;
        if (dst->active != 0) {
            s16 *v = dst->active->vertices;
            dst->width = (v[6] - v[0]) >> 4;
            dst->height = (v[7] - v[1]) >> 4;
        } else {
            dst->width = fallbackSize;
            dst->height = fallbackSize;
        }
        if (dst->width < 0x18) {
            anim = &g_AbmapNodeHighlightShapeSmall;
        } else if (dst->width < 0x20) {
            anim = &g_AbmapNodeHighlightShapeMedium;
        } else {
            anim = &g_AbmapNodeHighlightShapeLarge;
        }
        shape = (OpShapePacket *)((u8 *)anim + anim->frames[0].offset);
        dst->highlight = shape;
        dst->scale = dst->width * 0.000078125f;
        if (p->flags == 0 || (p->flags & ABM_NODE_LOCKED)) {
            dst->offsets[0].x = ABM_NO_PLAYER_MARKS;
        } else {
            AbmOffset *q = dst->offsets;
            float rad;
            float ang = 0.0f;
            rad = (dst->width >> 1) + 3.0f;
            j = BTL_MAIN_PARTY;
            do {
                int idx = (int)ang;
                ang += 65536.0f / BTL_MAIN_PARTY;
                q->x = (int)(eff_sin_t[((u16)idx) >> 4] * rad);
                q->y = -(int)(eff_sin_t[((u16)(idx + 0x4000)) >> 4] * rad);
                q++;
            } while (--j != 0);
        }
    }
}

void AbmapLoadOef(void)
{
#ifdef FFX_TARGET_JP
    abmap_load_cd_file(ABM_FILE_OEF, g_OpEffectPacketBufPtr);
#else
    SaveMenu *menu = MsGetSaveMenu();

#ifndef FFX_ABM_FOUR_LINKS
    if (FFXGetLang() != 0) {
        if (((menu->options.flags >> SAVE_OPTION_SPHERE_GRID) & SAVE_OPTION_SPHERE_GRID_MASK) == ABM_GRID_TYPE_2) {
            abmap_load_cd_file(ABM_FILE_OEF_TYPE_2, g_OpEffectPacketBufPtr);
        } else {
            abmap_load_cd_file(ABM_FILE_OEF, g_OpEffectPacketBufPtr);
        }
    } else if (FFXGetLang() == 0 && MsGetSaveConfigEnglish() == 0)
#endif
    {
        if (((menu->options.flags >> SAVE_OPTION_SPHERE_GRID) & SAVE_OPTION_SPHERE_GRID_MASK) == ABM_GRID_TYPE_2) {
            abmap_load_cd_file(ABM_FILE_OEF_TYPE_2, g_OpEffectPacketBufPtr);
        } else {
            abmap_load_cd_file(ABM_FILE_OEF, g_OpEffectPacketBufPtr);
        }
    }
#ifndef FFX_ABM_FOUR_LINKS
    else {
        if (((menu->options.flags >> SAVE_OPTION_SPHERE_GRID) & SAVE_OPTION_SPHERE_GRID_MASK) == ABM_GRID_TYPE_2) {
            abmap_load_cd_file(ABM_FILE_OEF_TYPE_2_ENGLISH, g_OpEffectPacketBufPtr);
        } else {
            abmap_load_cd_file(ABM_FILE_OEF_ENGLISH, g_OpEffectPacketBufPtr);
        }
    }
#endif
#endif
    g_AbmapOef = (struct Oef2Hdr *)g_OpEffectPacketBufPtr;
    op_oef2_set2(g_AbmapOef);
    op_oef2_tex_clut_cue_multi(g_AbmapOef, 0, 0x23, 0x100);
    op_oef2_tex_clut_cue_trans(0x100);
    op_oef2_tex_clut_cue_multi(g_AbmapOef, 0x24, 1000, 0x100);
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
        _pppInitData(&g_AbmapPppHeapCfg, g_AbmapPppProps);
    }
}

void eiAbmTerm(void) {
    op_et_tex_load_triger(1);
    op_tex_vdisp_load_triger(1);
}

#ifndef FFX_PARTIAL_EE
/* AbmapSetupKindShapes reads frame zero of each of these disc assets. */
extern ShapeAnimation g_AbmapIconActiveLock3, g_AbmapIconActiveEmpty;
extern ShapeAnimation g_AbmapIconActiveStrength, g_AbmapIconActiveMagic;
extern ShapeAnimation g_AbmapIconActiveDefense, g_AbmapIconActiveMagicDefense;
extern ShapeAnimation g_AbmapIconActiveAccuracy, g_AbmapIconActiveEvasion;
extern ShapeAnimation g_AbmapIconActiveLuck, g_AbmapIconActiveAgility;
extern ShapeAnimation g_AbmapIconActiveHp, g_AbmapIconActiveMp;
extern ShapeAnimation g_AbmapIconActiveWhiteMagic, g_AbmapIconActiveBlackMagic;
extern ShapeAnimation g_AbmapIconActiveSkill, g_AbmapIconActiveSpecial;
extern ShapeAnimation g_AbmapIconActiveLock4, g_AbmapIconActiveLock2, g_AbmapIconActiveLock1;
extern ShapeAnimation g_AbmapIconInactiveLock3, g_AbmapIconInactiveEmpty;
extern ShapeAnimation g_AbmapIconInactiveStrength, g_AbmapIconInactiveMagic;
extern ShapeAnimation g_AbmapIconInactiveDefense, g_AbmapIconInactiveMagicDefense;
extern ShapeAnimation g_AbmapIconInactiveAccuracy, g_AbmapIconInactiveEvasion;
extern ShapeAnimation g_AbmapIconInactiveLuck, g_AbmapIconInactiveAgility;
extern ShapeAnimation g_AbmapIconInactiveHp, g_AbmapIconInactiveMp;
extern ShapeAnimation g_AbmapIconInactiveWhiteMagic, g_AbmapIconInactiveBlackMagic;
extern ShapeAnimation g_AbmapIconInactiveSkill, g_AbmapIconInactiveSpecial;
extern ShapeAnimation g_AbmapIconInactiveLock4, g_AbmapIconInactiveLock2, g_AbmapIconInactiveLock1;
ShapeAnimation *g_AbmapIconShapePrimaryTable[19] PAL_DATA("icons_primary") = {
    &g_AbmapIconActiveLock3, &g_AbmapIconActiveEmpty,
    &g_AbmapIconActiveStrength, &g_AbmapIconActiveMagic,
    &g_AbmapIconActiveDefense, &g_AbmapIconActiveMagicDefense,
    &g_AbmapIconActiveAccuracy, &g_AbmapIconActiveEvasion,
    &g_AbmapIconActiveLuck, &g_AbmapIconActiveAgility,
    &g_AbmapIconActiveHp, &g_AbmapIconActiveMp,
    &g_AbmapIconActiveWhiteMagic, &g_AbmapIconActiveBlackMagic,
    &g_AbmapIconActiveSkill, &g_AbmapIconActiveSpecial,
    &g_AbmapIconActiveLock4, &g_AbmapIconActiveLock2, &g_AbmapIconActiveLock1
};
ShapeAnimation *g_AbmapIconShapeSecondaryTable[19] PAL_DATA("icons_secondary") = {
    &g_AbmapIconInactiveLock3, &g_AbmapIconInactiveEmpty,
    &g_AbmapIconInactiveStrength, &g_AbmapIconInactiveMagic,
    &g_AbmapIconInactiveDefense, &g_AbmapIconInactiveMagicDefense,
    &g_AbmapIconInactiveAccuracy, &g_AbmapIconInactiveEvasion,
    &g_AbmapIconInactiveLuck, &g_AbmapIconInactiveAgility,
    &g_AbmapIconInactiveHp, &g_AbmapIconInactiveMp,
    &g_AbmapIconInactiveWhiteMagic, &g_AbmapIconInactiveBlackMagic,
    &g_AbmapIconInactiveSkill, &g_AbmapIconInactiveSpecial,
    &g_AbmapIconInactiveLock4, &g_AbmapIconInactiveLock2, &g_AbmapIconInactiveLock1
};
#endif

#ifndef FFX_PARTIAL_EE
#include "../particle/eiProg/ppp_property_ops.h"

/* Property numbers in the Sphere Grid effects have their own ordering. */
T6_PrOps g_AbmapPppProps[32] PAL_DATA("ppp_abm") = {
    { PPP_CREATE(pppKeThRes48Con) },
    { PPP_FRAME(pppFloat4KeyIntegrateB), PPP_CREATE(pppFloat4KeyClearRateB), PPP_LOOP(pppFloat4KeyClearRateB) },
    { PPP_FRAME(pppInt4KeyIntegrateB), PPP_CREATE(pppInt4KeyClearRateB), PPP_LOOP(pppInt4KeyClearRateB) },
    { PPP_FRAME(pppFloat4Key2IntegrateB), PPP_CREATE(pppFloat4Key2ClearRateB), PPP_LOOP(pppFloat4Key2ClearRateB) },
    { PPP_FRAME(pppShort4KeyIntegrateB), PPP_CREATE(pppShort4KeyClearRateB), PPP_LOOP(pppShort4KeyClearRateB) },
    { PPP_FRAME(pppFloat4KeyIntegrate), PPP_CREATE(pppFloat4KeyClearRate), PPP_LOOP(pppFloat4KeyClearRate) },
    { PPP_FRAME(pppInt4KeyIntegrate), PPP_CREATE(pppInt4KeyClearRate), PPP_LOOP(pppInt4KeyClearRate) },
    { PPP_FRAME(pppFloat4Key2Integrate), PPP_CREATE(pppFloat4Key2ClearRate), PPP_LOOP(pppFloat4Key2ClearRate) },
    { PPP_FRAME(pppShort4KeyIntegrate), PPP_CREATE(pppShort4KeyClearRate), PPP_LOOP(pppShort4KeyClearRate) },
    { PPP_FRAME(pppFloat4KeyAdd), PPP_CREATE(pppFloat4KeyClear), PPP_LOOP(pppFloat4KeyClear) },
    { PPP_FRAME(pppInt4KeyAdd), PPP_CREATE(pppInt4KeyClear), PPP_LOOP(pppInt4KeyClear) },
    { PPP_FRAME(pppFloat4Key2Add), PPP_CREATE(pppFloat4Key2Clear), PPP_LOOP(pppFloat4Key2Clear) },
    { PPP_FRAME(pppShort4KeyAdd), PPP_CREATE(pppShort4KeyClear), PPP_LOOP(pppShort4KeyClear) },
    { PPP_FRAME(pppRandFV) },
    { PPP_FRAME(pppRandIV) },
    { PPP_FRAME(pppSRandFV) },
    { { 0 } },
    { PPP_FRAME(pppMatrixXYZ) },
    { PPP_FRAME(pppMatrixLoc) },
    { PPP_FRAME(pppMatrixScl) },
    { PPP_FRAME(pppMatrixParentLoc) },
    { PPP_AFTER_FRAME(pppDrawMatrix) },
    { PPP_AFTER_FRAME(pppDrawMatrixFront) },
    { PPP_AFTER_FRAME(pppKeDMatDraw) },
    { PPP_AFTER_FRAME(pppKeZCrctDraw) },
    { PPP_AFTER_FRAME(pppKeZCrctShpDraw) },
    { PPP_AFTER_FRAME(pppDrawMdl3Draw) },
    { PPP_CLASS(pppDrawShapeX), PPP_CREATE(pppDrawShapeXCon), PPP_LOOP(pppDrawShapeXCon) },
    { PPP_AFTER_FRAME(pppRefract_Step), PPP_CREATE(pppRefract_Con), PPP_LOOP(pppRefract_Con2) },
    { PPP_FRAME(pppKeShpTail2X), PPP_AFTER_FRAME(pppKeShpTail2XDraw), PPP_CREATE(pppKeShpTail2XCon) },
    { PPP_FRAME(pppPointSpawnWorldStep), PPP_CREATE(pppPointSpawnWorldInit) },
    { PPP_FRAME(pppPointSpawnLocalStep), PPP_CREATE(pppPointSpawnLocalInit), PPP_LOOP(pppPointSpawnLocalInit) }
};
#endif

#ifndef FFX_PARTIAL_EE
/* AbmapSetKindSizes gets each node marker's dimensions from this texture
 * index in group 2 of the OEF2 file. */
u8 g_AbmapKindSizeIndexTable[8] PAL_DATA("node_size_indices") = {
    16, 17, 0, 18, 19, 20, 1, 21
};
#endif
