/* tu_284 0x260a70-0x265f78: low; ~ei (config/tu_map.tsv) */
/* Main file of the Sphere Grid screen: start, per-frame update and draw, called by the ability map task of the menu
 * (tk_main.c). The update runs the current state: free cursor, choosing a move or sphere target, moving, warping,
 * changing a node; plus zoom, tilt and the command, item and quit menus. It also builds the grid of a new save, and
 * ends with small functions that read the overdrive tables of Auron and Tidus. */
#include "common.h"
#include "ffx/abmap_ids.h"
#include "ffx/battle_ids.h"
#include "ffx/menu_work_addr.h"
#include "ffx/op_pad.h"
#include "ffx/particle_step.h"
#include "ffx/menu_sound.h"
#include "ffx/particle_slot.h"
#include "abm_vu0.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"
#include "ffx/particle_vector.h"

/* Text rows in the main menu bank (PAL file 7850). */
enum {
    ABM_TEXT_USE = 0x1e, ABM_TEXT_MOVE = 0x1f,
    ABM_TEXT_LEARNED = 0x20, ABM_TEXT_INCREASED = 0x21, ABM_TEXT_CHANGED = 0x22,
    ABM_TEXT_DISPLAY_STATUS = 0x23,
    ABM_TEXT_PROCEED = 0x2b, ABM_TEXT_YES = 0x2c, ABM_TEXT_NO = 0x2d, ABM_TEXT_EXIT = 0x2e
};

/* The labels for HP and MP precede the eight base stats in the status bank. */
enum {
    ABM_STATUS_HP, ABM_STATUS_MP,
    ABM_STATUS_STRENGTH = 7, ABM_STATUS_DEFENSE, ABM_STATUS_MAGIC, ABM_STATUS_MAGIC_DEFENSE,
    ABM_STATUS_AGILITY, ABM_STATUS_LUCK, ABM_STATUS_EVASION, ABM_STATUS_ACCURACY
};

/* MenuCommandEntry.group in PAL file 7750. */
enum {
    ABM_GROUP_SKILLS = 0x40, ABM_GROUP_SPECIAL = 0x41,
    ABM_GROUP_BLACK_MAGIC = 0x44, ABM_GROUP_WHITE_MAGIC = 0x45
};

enum {
    ABM_PAGE_CURSOR, ABM_PAGE_STATS, ABM_PAGE_SKILLS, ABM_PAGE_SPECIAL,
    ABM_PAGE_WHITE_MAGIC, ABM_PAGE_BLACK_MAGIC, ABM_PAGE_COUNT
};

enum {
    ABM_PART_ACTIVATE, ABM_PART_ARRIVE, ABM_PART_DEPART, ABM_PART_CHANGE,
    ABM_PART_ACTIVATE_TYPE_2, ABM_PART_CHANGE_TYPE_2
};

enum {
    ABM_COMMAND_MOVE, ABM_COMMAND_USE,
    ABM_FILTER_SPHERES = 3,
    ABM_NOTICE_FRAMES = 120,
    ABM_STICK_THRESHOLD = 64,
    ABM_STICK_FAST = 120,
    ABM_PPP_HEAP_BYTES = 0x7d000,
    ABM_TABLE_DEFAULT = 13, ABM_TABLE_ENGLISH = 7,
    ABM_TABLE_NODES = 17, ABM_TABLE_SPHERES = 18
};

#define ABM_PPP_HEAP ((HBlk *)(TO_BUF_TK_MENU_ADDR + 0x81000))

AbmGridPoint *AbmapSetChrMarker(int i);


void AbmapEnterItemMenu(void);
void sceVu0InterVectorXYZ(float *dst, float *src1, float *src2, float t);
int MsGetSaveSP(int id);
void AbmapCalcMoveCosts(u16 start, u16 levels, int player);
void abmap_select_nodes_by_cost(int levels, u8 mask);



#ifdef FFX_PARTIAL_EE
/* The early four-link build schedules the vector load differently if it
 * accesses a union member. Regional links still supply the original data. */
extern u_long128 g_AbmapPlayerLightColors[];
#else
typedef union AbmapLightColor {
    float rgba[4];
    u_long128 quad;
} AbmapLightColor;
extern AbmapLightColor g_AbmapPlayerLightColors[];
#endif
extern float eff_sin_t[];


/* The EE build preserves all 128 bits of s3 from this point on.
 * The default generates sd/ld instead of sq/lq in the affected functions. */
void AbmapRunPart(Slot80 *slot) __attribute__((register_precision(s3, 128)));
void AbmapRunPart(Slot80 *slot) {
    if (slot->slotIndex != 0) {
        /* DEBT(CAST): g_pppScreenMatrix is declared as a byte array. */
        float (*screen)[4] = (float (*)[4])g_pppScreenMatrix;

        sceVu0CopyMatrix(screen, lpamng->screenMatrix);
        sceVu0CopyMatrix(g_pppCameraMatrix, lpamng->transform.matrix);
        screen[3][2] += 29184.0f;
        pppSetMatrix(slot);
        sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, screen, g_pppWorldViewMatrix);
        g_PppCurrentHeapMgr = g_AbmapHeapMgr;
        if (_pppRunPart(slot, PARTICLE_STEP_CALLBACKS) != 0) {
            slot->slotIndex = 0U;
        }
    }
}

float AbmapZoomScale(void)
{
    switch (lpamng->zoomPreset) {
    case 0:
        return 1.0f;
    case 1:
        return 0.5f;
    case 2:
        return 0.25f;
    case 3:
        return 0.125f;
    default:
        return 1.0f;
    }
}

void AbmapCtrlZoom(void)
{
    AbmWork *w;

    if (g_AbmapMenuState->activeSlot < 0) {
        if (lpamng->input.pressed & OP_PAD_SELECT) {
            lpamng->zoomPreset++;
            if (lpamng->zoomPreset >= 3) {
                lpamng->zoomPreset = 0;
            }
            lpamng->zoomFrames = ABM_VIEW_FRAMES;
            lpamng->zoom.start = lpamng->scale[0];
            lpamng->zoom.target = AbmapZoomScale();
        }
    }
    w = lpamng;
    if (w->zoomFrames > 0) {
        if (--w->zoomFrames == 0) {
            float v = w->zoom.target;
            w->labelLayoutDirty = 1;
            w->scale[2] = v;
            w->scale[1] = v;
            w->scale[0] = v;
        } else {
            int angle = ((ABM_VIEW_FRAMES - w->zoomFrames) * 0x4000) / ABM_VIEW_FRAMES;
            float v = eff_sin_t[((u32)angle >> 4) & 0xFFF];
            v = (w->zoom.target - w->zoom.start) * v + w->zoom.start;
            w->scale[2] = v;
            w->scale[1] = v;
            w->scale[0] = v;
        }
    }
}

float abmap_get_tilt_angle(void)
{
    switch (lpamng->tiltPreset) {
    case 0:
        return 0.0f;
    case 1:
        return -3640.0f;
    case 2:
        return -7281.0f;
    default:
        return 0.0f;
    }
}

/* The two tilt buttons step through the three presets and start the turn to the new angle */
static inline void abmap_ReadTiltButtons(void)
{
    if (g_AbmapMenuState->activeSlot >= 0) {
        return;
    }
    if (lpamng->input.pressed & OP_PAD_R2) {
        if (++lpamng->tiltPreset >= 3) {
            lpamng->tiltPreset = 0;
        }
    } else if (lpamng->input.pressed & OP_PAD_L2) {
        if (--lpamng->tiltPreset >= 3) {
            lpamng->tiltPreset = 2;
        }
    } else {
        return;
    }
    lpamng->tiltFrames = ABM_VIEW_FRAMES;
    lpamng->tilt.start = lpamng->rotation[0];
    lpamng->tilt.target = abmap_get_tilt_angle();
}

void AbmapCtrlTilt(void)
{
    AbmWork *w;

    abmap_ReadTiltButtons();
    w = lpamng;
    if (w->tiltFrames > 0) {
        if (--w->tiltFrames == 0) {
            w->labelLayoutDirty = 1;
            w->rotation[0] = w->tilt.target;
        } else {
            int angle = ((ABM_VIEW_FRAMES - w->tiltFrames) * 0x4000) / ABM_VIEW_FRAMES;
            float v = eff_sin_t[((u32)angle >> 4) & 0xFFF];
            v = (w->tilt.target - w->tilt.start) * v + w->tilt.start;
            w->rotation[0] = v;
        }
    }
}

void abmap_sync_cursor_position(void)
{
    AbmGridPoint *cursor = &lpamng->points[ABM_CURSOR];
    ABM_QUAD(lpamng->position) = ABM_QUAD(cursor);
}

float sceVu0InnerProduct(float *, float *);

/* Rank forward nodes by their alignment with the stick and inverse distance. */
AbmNode *AbmapFindNodeInDirection(AbmGridPoint *pt, float *dir, EntFilterFn cb)
{
    float v[4];
    AbmNode *best = 0;
    AbmNode *e = lpamng->nodes;
    AbmNode *end = &lpamng->nodes[lpamng->nodeCount];
    float best_score;

    v[2] = 0.0f;
    v[3] = 1.0f;
    best_score = v[2];
    for (; e < end; e++) {
        float dot;
        float dist;
        float score;

        if (e->parameterId == ABM_NO_PARAM) {
            continue;
        }
        if (cb != 0 && cb(e) == 0) {
            continue;
        }
        {
            float px = pt->x;
            float py = pt->y;
            v[0] = e->x - px;
            v[1] = e->y - py;
        }
        dot = sceVu0InnerProduct(v, dir);
        if (dot > 0.5f) {
            VU0_ABM_LENGTH_XYZ(dist, v);
            if (dist > 0.0f) {
                score = dot / (dist * dist);
                if (score > best_score) {
                    best_score = score;
                    best = e;
                }
            }
        }
    }
    return best;
}

AbmNode *AbmapFindNearestNode(float *out_dist, AbmGridPoint *pt, EntFilterFn cb)
{
    float v[4];
    AbmNode *best = 0;
    AbmNode *e = lpamng->nodes;
    AbmNode *end = &lpamng->nodes[lpamng->nodeCount];
    float best_dist = 1000000000.0f;

    v[3] = 1.0f;
    v[2] = 0.0f;
    for (; e < end; e++) {
        float dist;

        if (e->parameterId == ABM_NO_PARAM) {
            continue;
        }
        if (cb != 0 && cb(e) == 0) {
            continue;
        }
        v[0] = e->x - pt->x;
        v[1] = e->y - pt->y;
        {
            VU0_ABM_LENGTH_XYZ(dist, v);
        }
        if (dist < best_dist) {
            best_dist = dist;
            best = e;
        }
    }
    *out_dist = best_dist;
    return best;
}

void AbmapState_HomeOnNode(void)
{
    float v0[4];
    float v1[4];
    AbmGridPoint *p = &lpamng->points[ABM_CURSOR];
    AbmNode *e = &lpamng->nodes[lpamng->moveTarget];

    v0[0] = e->x;
    v0[1] = e->y;
    v0[2] = 0.0f;
    v0[3] = 1.0f;
    lpamng->moveProgress += lpamng->moveStep;
    if (lpamng->moveProgress >= 1.0f) {
        p->x = v0[0];
        p->y = v0[1];
        abmap_sync_cursor_position();
        lpamng->active.update = lpamng->resume.update;
        p->radius = lpamng->targetRadius;
        lpamng->resume.update = 0;
    } else {
        sceVu0InterVectorXYZ(v1, v0, lpamng->moveStart, lpamng->moveProgress);
        p->x = v1[0];
        p->y = v1[1];
        p->radius = (lpamng->targetRadius - lpamng->startRadius) * lpamng->moveProgress + lpamng->startRadius;
        abmap_sync_cursor_position();
    }
}

void AbmapInitHoming(int id, float step)
{
    AbmWork *w;
    float v;

    ABM_QUAD(lpamng->moveStart) = ABM_QUAD(&lpamng->points[ABM_CURSOR]);
    lpamng->moveStep = step;
    lpamng->startRadius = lpamng->points[ABM_CURSOR].radius;
    lpamng->moveProgress = 0.0f;
    v = AbmapNodeRadius(id);
    w = lpamng;
    w->moveTarget = id;
    w->points[ABM_CURSOR].nodeIndex = id;
    w->targetRadius = v;
}

void AbmapTransitionToHoming(int id, float step)
{
    AbmWork *w;

    AbmapInitHoming(id, step);
    w = lpamng;
    if (w->resume.update == 0) {
        w->resume.update = w->active.update;
        w->active.update = AbmapState_HomeOnNode;
    }
}

void abmap_resume_after_part(void)
{
    if (g_AbmapPppMng.slotIndex == 0) {
        lpamng->active.update = lpamng->resume.update;
        lpamng->active.draw = lpamng->resume.draw;
        lpamng->resume.update = 0;
        lpamng->resume.draw = 0;
    }
}

void abmap_draw_active_part(void)
{
    abmap_draw_notice(0);
    AbmapRunPart(&g_AbmapPppMng);
}

void AbmapShowNodeMessage(int ch, int idx)
{
    u8 *out;
    u8 *pos;
    AbmNodeParam *ent = abmap_get_node_param(lpamng->nodes[idx].parameterId, &out);
    u16 f = ent->flags;

    lpamng->notice.framesLeft = ABM_NOTICE_FRAMES;
    lpamng->notice.secondText = 0;
    lpamng->notice.firstText = 0;
    lpamng->notice.amount = ent->amount;
    lpamng->notice.text = abmap_get_main_mes(ABM_TEXT_INCREASED);
    lpamng->notice.firstText = TOGetSaveChrName(ch);
    lpamng->notice.kind = ABM_NOTICE_STAT;
    if (f & ABM_NODE_STRENGTH) {
        lpamng->notice.secondText = abmap_get_status_mes(ABM_STATUS_STRENGTH);
    } else if (f & ABM_NODE_DEFENSE) {
        lpamng->notice.secondText = abmap_get_status_mes(ABM_STATUS_DEFENSE);
    } else if (f & ABM_NODE_MAGIC) {
        lpamng->notice.secondText = abmap_get_status_mes(ABM_STATUS_MAGIC);
    } else if (f & ABM_NODE_MAGIC_DEFENSE) {
        lpamng->notice.secondText = abmap_get_status_mes(ABM_STATUS_MAGIC_DEFENSE);
    } else if (f & ABM_NODE_AGILITY) {
        lpamng->notice.secondText = abmap_get_status_mes(ABM_STATUS_AGILITY);
    } else if (f & ABM_NODE_LUCK) {
        lpamng->notice.secondText = abmap_get_status_mes(ABM_STATUS_LUCK);
    } else if (f & ABM_NODE_EVASION) {
        lpamng->notice.secondText = abmap_get_status_mes(ABM_STATUS_EVASION);
    } else if (f & ABM_NODE_ACCURACY) {
        lpamng->notice.secondText = abmap_get_status_mes(ABM_STATUS_ACCURACY);
    } else if (f & ABM_NODE_HP) {
        lpamng->notice.secondText = abmap_get_status_mes(ABM_STATUS_HP);
        lpamng->notice.amount *= 50;
    } else if (f & ABM_NODE_MP) {
        lpamng->notice.secondText = abmap_get_status_mes(ABM_STATUS_MP);
        lpamng->notice.amount *= 5;
    } else if (ent->commandId != 0) {
        PlayerCommandData *cmd = MsGetRomPlyCommand(ent->commandId, &pos);
        lpamng->notice.text = abmap_get_main_mes(ABM_TEXT_LEARNED);
        lpamng->notice.secondText = abmap_get_text_by_hiragana(pos, cmd->action.name.parts);
        lpamng->notice.kind = ABM_NOTICE_ABILITY;
    }
}

void AbmapShowNodeMessage(int ch, int idx);
void AbmapState_Warping(void);
void abmap_reset_link_points(void);

void AbmapGetNodePanel(int ch, int idx)
{
    AbmNode *e = &lpamng->nodes[idx];
#ifndef FFX_TARGET_JP
    SaveMenu *menu = MsGetSaveMenu();
#endif

    pppCreateHeap(&g_AbmapHeapMgr->main, ABM_PPP_HEAP, ABM_PPP_HEAP_BYTES);
#ifndef FFX_TARGET_JP
    if (((menu->options.flags >> SAVE_OPTION_SPHERE_GRID) & SAVE_OPTION_SPHERE_GRID_MASK) != ABM_GRID_TYPE_2) {
#endif
        abmap_start_effect_part(&g_AbmapPppMng, ABM_PART_ACTIVATE, e->x, e->y, 0.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f);
#ifndef FFX_TARGET_JP
    } else {
        abmap_start_effect_part(&g_AbmapPppMng, ABM_PART_ACTIVATE_TYPE_2, e->x, e->y, 0.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f);
    }
#endif
    e->activatedBy |= 1 << ch;
    abmap_store_save_and_para();
    AbmapMarkCommandMenusLocked();
    AbmapShowNodeMessage(ch, idx);
    if (lpamng->resume.draw == 0) {
        lpamng->resume.draw = lpamng->active.draw;
        lpamng->active.draw = abmap_draw_active_part;
    }
    if (lpamng->resume.update == 0) {
        lpamng->resume.update = lpamng->active.update;
        lpamng->active.update = abmap_resume_after_part;
    }
}

void AbmapResetCursorCamera(void);

enum { ABM_MOVE_FADE_OUT, ABM_MOVE_TRAVEL, ABM_MOVE_FADE_IN };

void AbmapState_Warping(void)
{
    float v0[4];
    float v1[4];

    switch (lpamng->transition.move.phase) {
    case ABM_MOVE_FADE_OUT:
        lpamng->transition.move.frame++;
        lpamng->pulseScale = -0x80 - (lpamng->transition.move.frame * 128) / 40;
        if ((s8)lpamng->pulseScale < 0) {
            lpamng->pulseScale = 0x80;
        }
        if (g_AbmapPppMng.slotIndex == 0) {
            /* Direct indexing folds the member offset into the store, changing
             * the address calculation in both phases of the warp. */
            s32 offset = lpamng->movingPlayer * sizeof(AbmGridPoint) + offsetof(AbmWork, points);
            AbmGridPoint *point = (AbmGridPoint *)((u8 *)lpamng + offset);
            point->radius = 0.0f;
            lpamng->transition.move.phase = ABM_MOVE_TRAVEL;
            lpamng->pulseScale = 0;
        }
        break;
    case ABM_MOVE_TRAVEL: {
        AbmNode *e = &lpamng->nodes[lpamng->moveTarget];

        v0[0] = e->x;
        v0[1] = e->y;
        v0[2] = 0.0f;
        v0[3] = 1.0f;
        lpamng->moveProgress += 1.0f / 12.0f;
        if (lpamng->moveProgress >= 1.0f) {
            lpamng->transition.move.phase = ABM_MOVE_FADE_IN;
            lpamng->transition.move.frame = 0;
            PLAY_SE(MENU_SE_GRID_WARP);
            ABM_QUAD(lpamng->position) = ABM_QUAD(v0);
            pppCreateHeap(&g_AbmapHeapMgr->main, ABM_PPP_HEAP, ABM_PPP_HEAP_BYTES);
            abmap_start_effect_part(&g_AbmapPppMng, ABM_PART_ARRIVE, v0[0], v0[1], 0.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f);
            {
                s32 offset = lpamng->movingPlayer * sizeof(AbmGridPoint) + offsetof(AbmWork, points);
                AbmGridPoint *point = (AbmGridPoint *)((u8 *)lpamng + offset);
                point->nodeIndex = lpamng->moveTarget;
            }
            AbmapSetChrMarker(lpamng->movingPlayer);
            AbmapPositionPlyTag(lpamng->movingPlayer);
            lpamng->labelLayoutDirty = 1;
            AbmapResetCursorCamera();
        } else {
            sceVu0InterVectorXYZ(v1, v0, lpamng->moveStart, lpamng->moveProgress);
            lpamng->position[0] = v1[0];
            lpamng->position[1] = v1[1];
        }
        break;
    }
    case ABM_MOVE_FADE_IN:
        lpamng->transition.move.frame++;
        lpamng->pulseScale = (lpamng->transition.move.frame * 128) / 40;
        if ((s8)lpamng->pulseScale < 0) {
            lpamng->pulseScale = 0x80;
        }
        if (g_AbmapPppMng.slotIndex == 0) {
            lpamng->pulseScale = 0x80;
            lpamng->active.update = lpamng->resume.update;
            lpamng->active.draw = lpamng->resume.draw;
            lpamng->resume.update = 0;
            lpamng->resume.draw = 0;
        }
        break;
    }
}

void abmap_draw_warp_hook(void)
{
    u8 state = lpamng->transition.move.phase;

    if (state == ABM_MOVE_FADE_OUT || state == ABM_MOVE_FADE_IN) {
        abmap_draw_active_part();
    }
}

void AbmapStartWarp(int ch, int idx)
{
    AbmNode *e = &lpamng->nodes[lpamng->points[ch].nodeIndex];

    PLAY_SE(MENU_SE_GRID_WARP);
    lpamng->transition.move.phase = ABM_MOVE_FADE_OUT;
    lpamng->transition.move.frame = 0;
    lpamng->moveStart[0] = lpamng->position[0] = e->x;
    lpamng->moveStart[1] = lpamng->position[1] = e->y;
    lpamng->moveTarget = idx;
    lpamng->moveProgress = 0.0f;
    lpamng->movingPlayer = ch;
    pppCreateHeap(&g_AbmapHeapMgr->main, ABM_PPP_HEAP, ABM_PPP_HEAP_BYTES);
    abmap_start_effect_part(&g_AbmapPppMng, ABM_PART_DEPART, e->x, e->y, 0.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f);
    if (lpamng->resume.draw == 0) {
        lpamng->resume.draw = lpamng->active.draw;
        lpamng->active.draw = abmap_draw_warp_hook;
    }
    if (lpamng->resume.update == 0) {
        lpamng->resume.update = lpamng->active.update;
        lpamng->active.update = AbmapState_Warping;
    }
}

void AbmapShowChangeMessage(int parameterId, int nodeIndex)
{
    u8 *oldText, *newText;
    AbmNodeParam *before, *after;

    before = abmap_get_node_param(lpamng->nodes[nodeIndex].parameterId, &oldText);
    after = abmap_get_node_param(parameterId, &newText);
    lpamng->notice.framesLeft = ABM_NOTICE_FRAMES;
    lpamng->notice.amount = 0;
    lpamng->notice.text = abmap_get_main_mes(ABM_TEXT_CHANGED);
    lpamng->notice.firstText = abmap_get_text_by_hiragana(oldText, before->name.parts);
    lpamng->notice.secondText = abmap_get_text_by_hiragana(newText, after->name.parts);
    lpamng->notice.kind = ABM_NOTICE_CHANGE;
}

void AbmapState_ChangingNode(void)
{
    int i;
    AbmGridPoint *p;
    float r;

    p = lpamng->points;
    r = lpamng->transition.panel.frame / 40.0f;
    r = (lpamng->targetRadius - lpamng->startRadius) * r + lpamng->startRadius;
    for (i = 0; i < ABM_POINT_COUNT; i++, p++) {
        if (p->radius > 0.0f && p->nodeIndex == lpamng->transition.panel.nodeIndex) {
            p->radius = r;
            AbmapPositionPlyTag(i);
        }
    }
    if (++lpamng->transition.panel.frame == 20) {
        abmap_store_save_and_para();
        lpamng->nodes[lpamng->transition.panel.nodeIndex].parameterId = lpamng->transition.panel.parameterId;
        abmap_reset_link_points();
    }
    if (g_AbmapPppMng.slotIndex == 0) {
        p = lpamng->points;
        for (i = 0; i < ABM_POINT_COUNT; i++, p++) {
            if (p->radius > 0.0f && p->nodeIndex == lpamng->transition.panel.nodeIndex) {
                p->radius = lpamng->targetRadius;
                AbmapPositionPlyTag(i);
            }
        }
        lpamng->active.update = lpamng->resume.update;
        lpamng->active.draw = lpamng->resume.draw;
        lpamng->resume.update = 0;
        lpamng->resume.draw = 0;
    }
}

void abmap_cheng_panel(int parameterId, int nodeIndex)
{
    AbmNode *e = &lpamng->nodes[nodeIndex];
#ifndef FFX_ABM_FIXED_TAGS
    SaveMenu *menu = MsGetSaveMenu();
#endif

    pppCreateHeap(&g_AbmapHeapMgr->main, ABM_PPP_HEAP, ABM_PPP_HEAP_BYTES);
#ifndef FFX_ABM_FIXED_TAGS
    if (((menu->options.flags >> SAVE_OPTION_SPHERE_GRID) & SAVE_OPTION_SPHERE_GRID_MASK) != ABM_GRID_TYPE_2) {
#endif
        abmap_start_effect_part(&g_AbmapPppMng, ABM_PART_CHANGE, e->x, e->y, 0.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f);
#ifndef FFX_ABM_FIXED_TAGS
    } else {
        abmap_start_effect_part(&g_AbmapPppMng, ABM_PART_CHANGE_TYPE_2, e->x, e->y, 0.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f);
    }
#endif
    lpamng->startRadius = AbmapNodeRadius(nodeIndex);
    lpamng->targetRadius = abmap_get_icon_radius(parameterId);
    lpamng->transition.panel.frame = 0;
    lpamng->transition.panel.parameterId = parameterId;
    lpamng->transition.panel.nodeIndex = nodeIndex;
    AbmapShowChangeMessage(parameterId, nodeIndex);
    if (lpamng->resume.draw == 0) {
        lpamng->resume.draw = lpamng->active.draw;
        lpamng->active.draw = abmap_draw_active_part;
    }
    if (lpamng->resume.update == 0) {
        lpamng->resume.update = lpamng->active.update;
        lpamng->active.update = AbmapState_ChangingNode;
    }
}

void AbmapPulseCursor(void)
{
    float f;

    lpamng->pulseSine = f = eff_sin_t[(lpamng->frameCounter << 7) & 0xF80];
    f += 1.0f;
    f *= 8.0f;
    lpamng->pulseLevel = (int)f + 0x70;
    lpamng->pulseLevel = (lpamng->pulseLevel * lpamng->pulseScale) >> 7;
}

void AbmapResetCursorCamera(void)
{
    u_long128 *src;

    lpamng->lightRadius = 256.0f;
    src = (u_long128 *)&lpamng->points[lpamng->currentPlayer];
    ABM_QUAD(lpamng->lightPositions) = *src;
    lpamng->lightPositions[0].z = ((float *)src)[2] - 32.0f;
#ifdef FFX_PARTIAL_EE
    ABM_QUAD(lpamng->lightColors) = g_AbmapPlayerLightColors[lpamng->currentPlayer];
#else
    ABM_QUAD(lpamng->lightColors) = g_AbmapPlayerLightColors[lpamng->currentPlayer].quad;
#endif
    lpamng->lightPositions[0].w = lpamng->lightRadius + lpamng->lightRadius;
    AbmapPulseCursor();
}

extern void AbmapUpdateMovingChrPos(float *out, float *p0, float *p1, float *center, float t);

/* A short link may finish within the same frame. Keep the fractional
 * progress when advancing to the next link. */
void AbmapState_MovingToTarget(void)
{
    float v0[4] __attribute__((aligned(16)));
    float v1[4] __attribute__((aligned(16)));
    float v2[4] __attribute__((aligned(16)));
    AbmLink *nextLink;
    AbmGridPoint *pt;
    AbmNode *node;

    lpamng->moveProgress += lpamng->moveStep;
    pt = &lpamng->points[lpamng->movingPlayer];
loop:
    {
        int cur = lpamng->moveNode;

        node = &lpamng->nodes[cur];
        v0[0] = node->x;
        v0[1] = node->y;
        v0[2] = 0.0f;
        v0[3] = 1.0f;
        if (lpamng->moveProgress >= 1.0f) {
            lpamng->animatingLink = 0;
            if (lpamng->moveNode == lpamng->moveTarget) {
finish:
                ABM_QUAD(pt) = ABM_QUAD(v0);
                lpamng->labelLayoutDirty = 1;
                lpamng->active.update = lpamng->resume.update;
                lpamng->resume.update = 0;
                return;
            }
            lpamng->moveNode = AbmapFindNextConnectingNode(cur, lpamng->moveTarget, &nextLink);
            if (lpamng->moveNode == ABM_NO_NODE) {
                goto finish; /* DEBT(GOTO): combining the tests changes the branch to the final position copy. */
            }
            lpamng->arcCenter = nextLink->centerNode;
            if (!((nextLink->traversedMask >> lpamng->movingPlayer) & 1)) {
                nextLink->traversedMask |= (1 << lpamng->movingPlayer);
                nextLink->linkFlags |= ABM_LINK_PENDING;
                lpamng->animatingLink = nextLink;
            }
            {
                AbmWork *v = lpamng;
                ABM_QUAD(v->moveStart) = ABM_QUAD(pt);
                pt->nodeIndex = v->moveNode;
            }
            {
                node = &lpamng->nodes[lpamng->moveNode];
                v0[0] = node->x;
                v0[1] = node->y;
            }
            {
                float dist;
                VU0_DISTANCE_XYZ_VF9(dist, lpamng->moveStart, v0);
                if (dist > 0.0f) {
                    lpamng->moveStep = 8.0f / dist;
                } else {
                    lpamng->moveStep = 8.0f / 15.0f;
                }
            }
            lpamng->moveProgress -= 1.0f;
            lpamng->startRadius = pt->radius;
            lpamng->targetRadius = AbmapNodeRadius(pt->nodeIndex);
            goto loop; /* DEBT(GOTO): a structured loop changes the progress branch and vector loads. */
        }
    }
    if (lpamng->arcCenter == ABM_NO_NODE) {
        sceVu0InterVectorXYZ(v1, v0, lpamng->moveStart, lpamng->moveProgress);
        pt->x = v1[0];
        pt->y = v1[1];
    } else {
        AbmNode *e2 = &lpamng->nodes[lpamng->arcCenter];
        v2[0] = e2->x;
        v2[1] = e2->y;
        v2[2] = 0.0f;
        v2[3] = 1.0f;
        AbmapUpdateMovingChrPos((float *)pt, lpamng->moveStart, v0, v2, lpamng->moveProgress);
    }
    pt->radius = (lpamng->targetRadius - lpamng->startRadius) * lpamng->moveProgress + lpamng->startRadius;
    lpamng->labelLayoutDirty = 1;
    AbmapResetCursorCamera();
}

void AbmapInitMovingToTarget(int player, int nodeIndex)
{
    lpamng->moveProgress = 1.0f;
    lpamng->moveStep = 0.0f;
    lpamng->moveOrigin = lpamng->moveNode = lpamng->points[player].nodeIndex;
    lpamng->moveTarget = nodeIndex;
    lpamng->movingPlayer = player;
    if (lpamng->resume.update == 0) {
        lpamng->resume.update = lpamng->active.update;
        lpamng->active.update = AbmapState_MovingToTarget;
    }
}

void abmap_state_lerp_radius(void)
{
    u16 target = lpamng->points[ABM_CURSOR].nodeIndex;
    AbmGridPoint *p;
    int i;
    float t;

    lpamng->moveProgress += 0.125f;
    if (lpamng->moveProgress >= 1.0f) {
        p = lpamng->points;
        for (i = ABM_POINT_COUNT - 1; i >= 0; i--, p++) {
            if (p->radius > 0.0f && p->nodeIndex == target) {
                p->radius = lpamng->targetRadius;
            }
        }
        lpamng->labelLayoutDirty = 1;
        lpamng->active.update = lpamng->resume.update;
        lpamng->resume.update = 0;
    } else {
        VU0_ABM_SQRT_SPLIT(t, lpamng->moveProgress);
        t = (lpamng->targetRadius - lpamng->startRadius) * t + lpamng->startRadius;
        p = lpamng->points;
        for (i = ABM_POINT_COUNT - 1; i >= 0; i--, p++) {
            if (p->radius > 0.0f && p->nodeIndex == target) {
                p->radius = t;
            }
        }
        lpamng->labelLayoutDirty = 1;
    }
}

void abmap_start_radius_lerp(void)
{
    lpamng->startRadius = lpamng->points[ABM_CURSOR].radius;
    lpamng->moveProgress = 0.0f;
    lpamng->targetRadius = AbmapNodeRadius(lpamng->points[ABM_CURSOR].nodeIndex);
    if (lpamng->resume.update == 0) {
        lpamng->resume.update = lpamng->active.update;
        lpamng->active.update = abmap_state_lerp_radius;
    }
}

void abmap_enter_cursor_mode(void)
{
    lpamng->cursorWindowShown = 0;
    lpamng->active.update = abmap_state_cursor_mode;
    lpamng->active.draw = AbmapSetHelpMessage;
    lpamng->nodeHighlightShown = 0;
}

void abmap_state_choosing_item_target(void);

void AbmapShowItemTargets(int player, int nodeIndex, int itemId)
{
    float distance;
    AbmNode *p;
    int idx;

    AbmapMaskNodeFlags(~ABM_TARGET);
    AbmapItemApplyAt(player, nodeIndex, itemId, ABM_TARGET);
    lpamng->active.update = abmap_state_choosing_item_target;
    lpamng->active.draw = abmap_help_hook_item_target;
    lpamng->pulseFrame = lpamng->fadeFrame = 0;
    p = AbmapFindNearestNode(&distance, &lpamng->points[lpamng->currentPlayer], abmCalcChrMoveCurMoveCheck);
    /* The EE subtracts the table base before it tests for a candidate. */
    idx = p - lpamng->nodes;
    if (p != 0) {
        if (idx != lpamng->points[ABM_CURSOR].nodeIndex) {
            AbmapTransitionToHoming(idx, 0.5f);
        }
    }
    lpamng->nodeHighlightShown = 1;
}

void abmap_state_choosing_move_target(void);

void AbmapInitChoosingMoveTarget(void)
{
    u16 start;

    start = lpamng->points[lpamng->currentPlayer].nodeIndex;
    lpamng->active.update = abmap_state_choosing_move_target;
    lpamng->active.draw = abmap_help_hook_move_target;
    AbmapCalcMoveCosts(start, MsGetSaveSP(lpamng->currentPlayer), lpamng->currentPlayer);
    AbmapMaskNodeFlags(~ABM_TARGET);
    abmap_select_nodes_by_cost((u16)MsGetSaveSP(lpamng->currentPlayer), ABM_TARGET);
    lpamng->moveCost = lpamng->pulseFrame = lpamng->fadeFrame = 0;
    AbmapTransitionToHoming(start, 0.25f);
    lpamng->nodeHighlightShown = 1;
}

void AbmapRectTweenIn(AbmMenuWindow *w)
{
    int t;
    int d;

    if (++w->resizeFrame >= 4) {
        w->bounds.x = w->target.x;
        w->bounds.y = w->target.y;
        w->bounds.width = w->target.width;
        w->bounds.height = w->target.height;
        w->update = 0;
    } else {
        t = (w->resizeFrame << 16) / 4;
        d = w->target.x - w->start.x;
        w->bounds.x = w->start.x + ((d * t) >> 16);
        d = w->target.y - w->start.y;
        w->bounds.y = w->start.y + ((d * t) >> 16);
        d = w->target.width - w->start.width;
        w->bounds.width = w->start.width + ((d * t) >> 16);
        d = w->target.height - w->start.height;
        w->bounds.height = w->start.height + ((d * t) >> 16);
    }
    w->columns = (w->bounds.width + 15) / 16;
    w->rows = (w->bounds.height + 15) / 20;
}

void abmap_start_window_tween(int slot, int x, int y, int columns, int rows) {
    AbmMenuWindow *w = g_AbmapMenuState->windows + slot;

    x += 0x20;
    columns = (columns << 4) + 0x20;
    rows *= 0x14;
    w->update = AbmapRectTweenIn;
    w->target.x = x;
    w->target.y = y;
    w->target.width = columns;
    w->target.height = rows;
    w->resizeFrame = 0;
}

void AbmapRectTweenOut(AbmMenuWindow *w)
{
    int t;
    int d;

    if (++w->resizeFrame >= 4) {
        w->bounds.x = w->start.x;
        w->bounds.y = w->start.y;
        w->bounds.width = w->start.width;
        w->bounds.height = w->start.height;
        w->columns = w->startColumns;
        w->rows = w->startRows;
        w->update = 0;
    } else {
        t = ((3 - w->resizeFrame) << 16) / 4;
        d = w->target.x - w->start.x;
        w->bounds.x = w->start.x + ((d * t) >> 16);
        d = w->target.y - w->start.y;
        w->bounds.y = w->start.y + ((d * t) >> 16);
        d = w->target.width - w->start.width;
        w->bounds.width = w->start.width + ((d * t) >> 16);
        d = w->target.height - w->start.height;
        w->bounds.height = w->start.height + ((d * t) >> 16);
        w->columns = (w->bounds.width + 15) / 16;
        w->rows = (w->bounds.height + 15) / 20;
    }
}

void abmap_start_window_shrink(int slot)
{
    AbmMenuWindow *chr = &g_AbmapMenuState->windows[slot];

    chr->update = AbmapRectTweenOut;
    chr->target.x = chr->bounds.x;
    chr->target.y = chr->bounds.y;
    chr->target.width = chr->bounds.width;
    chr->target.height = chr->bounds.height;
    chr->resizeFrame = 0;
}

void abmap_restore_window_rect(int slot)
{
    AbmMenuWindow *chr = &g_AbmapMenuState->windows[slot];

    chr->bounds.x = chr->start.x;
    chr->bounds.y = chr->start.y;
    chr->bounds.width = chr->start.width;
    chr->bounds.height = chr->start.height;
    chr->columns = chr->startColumns;
    chr->rows = chr->startRows;
}

void AbmapPadItemHandler(AbmMenuWindow *chr, AbmMenuEntry *sub, int sel, int ok)
{
    if (ok != 0) {
        abmap_menu_show_window(ABM_WIN_ITEMS);
        abmap_start_window_tween(ABM_WIN_ITEMS, 10, 0x174, 0xC, 1);
        AbmapShowItemTargets(lpamng->currentPlayer, lpamng->points[lpamng->currentPlayer].nodeIndex, sub->arg.itemId);
    } else {
        AbmapEnterCommandMenu();
    }
}

void AbmapPadCommandHandler(AbmMenuWindow *chr, AbmMenuEntry *sub, int sel, int ok)
{
    if (ok != 0) {
        if (sel == ABM_COMMAND_MOVE) {
            PLAY_SE(MENU_SE_GRID_CHOOSE_MOVE);
            AbmapInitChoosingMoveTarget();
            abmap_menu_show_window(ABM_WIN_COMMAND);
#ifdef FFX_ABM_LANGUAGE_WINDOWS
            if (g_AbmapCjkText != 0) {
                abmap_start_window_tween(ABM_WIN_COMMAND, 10, 0x174, 4, 1);
            } else
#endif
            {
                abmap_start_window_tween(ABM_WIN_COMMAND, 10, 0x174, 2, 1);
            }
        } else if (sel == ABM_COMMAND_USE) {
            PLAY_SE(MENU_SE_CURSOR);
            AbmapEnterItemMenu();
        }
    } else {
        abmap_enter_cursor_mode();
    }
}

/* Digital directions choose a node. Analog input outside the dead zone
 * moves the cursor freely and accelerates near full deflection. */
int AbmapReadCursorStick(float *out)
{
    s8 x, y;
    int dx = 0;
    int dy = 0;

    out[0] = out[1] = 0.0f;
    /* With a signed bias the compiler subtracts 128 before narrowing. */
    x = TOMenuGetControlPadAnalogHist(0, 0, OP_PAD_LEFT_X, -1) + 0x80u;
    y = TOMenuGetControlPadAnalogHist(0, 0, OP_PAD_LEFT_Y, -1) + 0x80u;

    if (x > -ABM_STICK_THRESHOLD && x < ABM_STICK_THRESHOLD && y < ABM_STICK_THRESHOLD && y > -ABM_STICK_THRESHOLD) {
        if (lpamng->input.held & OP_PAD_LEFT) {
            out[0] = -1.0f;
            dx = 1;
        } else if (lpamng->input.held & OP_PAD_RIGHT) {
            out[0] = 1.0f;
            dx = 1;
        }
        if (lpamng->input.held & OP_PAD_UP) {
            out[1] = -1.0f;
            dy = 1;
        } else if (lpamng->input.held & OP_PAD_DOWN) {
            out[1] = 1.0f;
            dy = 1;
        }
        if ((dx | dy) == 0) {
            lpamng->padFrames = 0;
        } else if (dx != dy) {
            if (++lpamng->padFrames < 2) {
                out[0] = out[1] = 0.0f;
            } else {
                lpamng->padFrames = 2;
            }
        }
        out[2] = 0.0f;
        out[3] = 1.0f;
        return 0;
    }

    if (x * x + y * y > ABM_STICK_FAST * ABM_STICK_FAST) {
        lpamng->cursorSpeed += 0.1;
        if (lpamng->cursorSpeed > 2.0) {
            lpamng->cursorSpeed = 2.0f;
        }
    } else {
        lpamng->cursorSpeed -= 0.1;
        if (lpamng->cursorSpeed < 1.0) {
            lpamng->cursorSpeed = 1.0f;
        }
    }

    if (x > ABM_STICK_THRESHOLD) {
        x -= ABM_STICK_THRESHOLD;
    } else if (x < -ABM_STICK_THRESHOLD) {
        x += ABM_STICK_THRESHOLD;
    } else {
        x = 0;
    }

    if (y > ABM_STICK_THRESHOLD) {
        y -= ABM_STICK_THRESHOLD;
    } else if (y < -ABM_STICK_THRESHOLD) {
        y += ABM_STICK_THRESHOLD;
    } else {
        y = 0;
    }

    out[0] = x * 0.125f * lpamng->cursorSpeed;
    out[1] = y * 0.125f * lpamng->cursorSpeed;
    return 1;
}

void AbmapFreeCursorStep(EntFilterFn cb)
{
    float vec[4];
    float dist;
    AbmGridPoint *pt = &lpamng->points[ABM_CURSOR];
    AbmNode *p;

    if (lpamng->resume.update != 0) {
        return;
    }
    if (lpamng->cursorSpeed < 0.0f) {
        lpamng->cursorSpeed = 1.0f;
    }
    if (AbmapReadCursorStick(vec) == 0) {
        if (lpamng->cursorMoving != 0) {
            lpamng->cursorMoving = 0;
            p = AbmapFindNearestNode(&dist, pt, cb);
            if (p != 0) {
                PLAY_SE(MENU_SE_CURSOR);
                AbmapTransitionToHoming(p - lpamng->nodes, 0.5f);
            }
        } else if (vec[0] != 0.0f || vec[1] != 0.0f) {
            p = AbmapFindNodeInDirection(pt, vec, cb);
            if (p != 0) {
                PLAY_SE(MENU_SE_CURSOR);
                AbmapTransitionToHoming(p - lpamng->nodes, 0.25f);
            }
        }
    } else {
        lpamng->cursorMoving = 1;
        pt->x += vec[0];
        pt->y += vec[1];
        if (pt->x < lpamng->limitMinX) {
            pt->x = lpamng->limitMinX;
        } else if (pt->x > lpamng->limitMaxX) {
            pt->x = lpamng->limitMaxX;
        }
        if (pt->y < lpamng->limitMinY) {
            pt->y = lpamng->limitMinY;
        } else if (pt->y > lpamng->limitMaxY) {
            pt->y = lpamng->limitMaxY;
        }
        abmap_sync_cursor_position();
        p = AbmapFindNearestNode(&dist, pt, cb);
        if (dist <= pt->radius) {
            float target;

            pt->nodeIndex = p - lpamng->nodes;
            target = AbmapNodeRadius(pt->nodeIndex);
            if (target < pt->radius) {
                pt->radius -= 2.0f;
                if (pt->radius < target) {
                    pt->radius = target;
                }
            } else if (target > pt->radius) {
                pt->radius += 2.0f;
                if (pt->radius > target) {
                    pt->radius = target;
                }
            }
        }
    }
}

void AbmapMarkCommandMenusLocked(void);
void AbmapMarkEmptyMenus(void);

void AbmapTryChangePlayer(void)
{
    if (lpamng->resume.update != 0) {
        return;
    }
    if (lpamng->input.repeat & OP_PAD_L1) {
        TkMenuSetPrevPlayer();
        lpamng->portraitSlideMode = ABM_PORTRAIT_PREVIOUS;
    changed:
        lpamng->portraitSlideStep = 0;
        lpamng->previousPlayer = lpamng->currentPlayer;
        lpamng->currentPlayer = TkMenuGetCurrentPlayer();
        if (lpamng->previousPlayer == lpamng->currentPlayer) {
            lpamng->portraitSlideMode = ABM_PORTRAIT_IDLE;
        } else {
#ifdef FFX_ABM_FIXED_TAGS
            AbmapRefreshTagShapes();
#endif
            PLAY_SE(MENU_SE_CANCEL);
        }
        AbmapTransitionToHoming(lpamng->points[lpamng->currentPlayer].nodeIndex, 0.25f);
        AbmapMarkCommandMenusLocked();
        AbmapMarkEmptyMenus();
    } else if (lpamng->input.repeat & OP_PAD_R1) {
        lpamng->portraitSlideMode = ABM_PORTRAIT_NEXT;
        TkMenuSetNextPlayer();
        goto changed; /* DEBT(GOTO): joining the shoulder tests moves the R1 path ahead of the common update. */
    }
    AbmapResetCursorCamera();
}

int MsPaySaveSP(int player, int levels);

void AbmapPadActivateHandler(AbmMenuWindow *chr, AbmMenuEntry *sub, int sel, int ok)
{
    abmap_enter_cursor_mode();
    if (sel == 0) {
        PLAY_SE(MENU_SE_GRID_CONFIRM_MOVE);
        MsPaySaveSP(lpamng->currentPlayer, lpamng->moveCost);
    } else if (sel == 1) {
        AbmLink *e = lpamng->links;
        int n = lpamng->linkCount;
        AbmGridPoint *p;

        PLAY_SE(MENU_SE_CANCEL);
        while (--n != -1) {
            if (e->linkFlags & ABM_LINK_PENDING) {
                e->traversedMask &= ~(1 << lpamng->currentPlayer);
            }
            e++;
        }
        p = &lpamng->points[lpamng->movingPlayer];
        p->nodeIndex = lpamng->moveOrigin;
        AbmapSetChrMarker(lpamng->movingPlayer);
        AbmapPositionPlyTag(lpamng->movingPlayer);
        lpamng->labelLayoutDirty = 1;
        AbmapResetCursorCamera();
        AbmapTransitionToHoming(p->nodeIndex, 0.5f);
    }
    abmap_mask_link_flags(~(ABM_LINK_VISITING | ABM_LINK_BLOCKED | ABM_LINK_REACHABLE | ABM_LINK_PENDING));
    abmap_menu_hide_window(ABM_WIN_CONFIRM_MOVE);
    abmap_restore_window_rect(ABM_WIN_COMMAND);
    lpamng->moveCost = 0;
}

void abmap_open_activate_menu(void)
{
    AbmMenuWindow *chr;

    abmap_menu_hide_window(ABM_WIN_COMMAND);
    abmap_menu_show_window(ABM_WIN_CONFIRM_MOVE);
    chr = abmap_menu_activate_window(ABM_WIN_YES_NO, AbmapPadActivateHandler);
    chr->selection = 0;
    chr->inputFlags |= ABM_MENU_CANCEL_SELECT_SECOND | ABM_MENU_SILENT_CONFIRM;
}

void abmap_enter_activate_state(void)
{
    AbmWork *w = lpamng;

    w->active.update = abmap_open_activate_menu;
    w->active.draw = 0;
    w->nodeHighlightShown = 0;
}

int abmCalcChrMoveCurMoveCheck(AbmNode *p)
{
    return p->selectionFlags & ABM_SELECTABLE;
}

void AbmapInitMovingToTarget(int, int);
void AbmapEnterCommandMenu(void);
void abmap_start_window_shrink(int);

void abmap_state_choosing_move_target(void)
{
    AbmWork *w;
    u16 f;

    AbmapFreeCursorStep(abmCalcChrMoveCurMoveCheck);
    w = lpamng;
    if (w->cursorMoving != 0 || w->resume.update != 0) {
        return;
    }
    /* Round up from quarter levels. */
    w->moveCost = (w->nodes[w->points[ABM_CURSOR].nodeIndex].quarterCost + ABM_COST_PER_LEVEL - 1) >> 2;
    f = w->input.pressed;
    if (f & OP_PAD_CIRCLE) {
        abmap_mask_link_flags(~(ABM_LINK_VISITING | ABM_LINK_BLOCKED | ABM_LINK_REACHABLE));
        abmap_enter_activate_state();
        AbmapInitMovingToTarget(lpamng->currentPlayer, lpamng->points[ABM_CURSOR].nodeIndex);
    } else if (f & OP_PAD_CROSS) {
        abmap_mask_link_flags(~(ABM_LINK_VISITING | ABM_LINK_BLOCKED | ABM_LINK_REACHABLE | ABM_LINK_PENDING));
        PLAY_SE(MENU_SE_CANCEL);
        lpamng->nodeHighlightShown = 0;
        lpamng->moveCost = 0;
        AbmapEnterCommandMenu();
        abmap_start_window_shrink(ABM_WIN_COMMAND);
    }
}

void AbmapTryUseItem(int ch, int idx, int item);

void abmap_state_choosing_item_target(void)
{
    AbmapFreeCursorStep(abmCalcChrMoveCurMoveCheck);
    if (lpamng->cursorMoving != 0 || lpamng->resume.update != 0 || g_AbmapMenuState->windows[ABM_WIN_ITEMS].update != 0) {
        return;
    }
    if (lpamng->input.pressed & OP_PAD_CIRCLE) {
        AbmMenuEntry *sub = abmap_menu_get_selected_entry(ABM_WIN_ITEMS);
        AbmMenuWindow *chr = &g_AbmapMenuState->windows[ABM_WIN_ITEMS];
        /* Taking the low halfword here emits lhu instead of the original
         * word load followed by truncation after restoring the window. */
        u32 itemId = sub->arg.word;

        abmap_menu_hide_window(ABM_WIN_ITEMS);
        abmap_restore_window_rect(ABM_WIN_ITEMS);
        abmap_enter_cursor_mode();
        AbmapTryUseItem(lpamng->currentPlayer, lpamng->points[ABM_CURSOR].nodeIndex, (u16)itemId);
        AbmapRefreshItems();
        if (chr->selection >= chr->entryCount) {
            chr->selection = chr->entryCount - 1;
        }
        if (chr->selection < 0) {
            chr->selection = 0;
        }
        if (chr->topRow > chr->entryCount - (s16)chr->rows) {
            chr->topRow = chr->entryCount - chr->rows;
        }
        if (chr->topRow < 0) {
            chr->topRow = 0;
        }
        AbmapMaskNodeFlags(~ABM_TARGET);
    } else if (lpamng->input.pressed & OP_PAD_CROSS) {
        AbmapEnterItemMenu();
        abmap_start_window_shrink(ABM_WIN_ITEMS);
        AbmapMaskNodeFlags(~ABM_TARGET);
        PLAY_SE(MENU_SE_CANCEL);
    }
}

void AbmapPadSlideOutStep(AbmMenuWindow *w)
{
    w->collapseFrame++;
    if (w->collapseFrame >= 3) {
        w->visible = 0;
        w->update = 0;
        return;
    }
    w->bounds.y = w->start.y + (w->collapseFrame * w->start.height) / 3 + w->start.height / 6;
}

void AbmapPadStartSlideOut(int slot)
{
    AbmMenuWindow *chr = &g_AbmapMenuState->windows[slot];

    if (chr->visible != 0 || chr->update != 0) {
        chr->collapseFrame = 0;
        chr->update = AbmapPadSlideOutStep;
    }
}

void AbmapPadSlideInStep(AbmMenuWindow *w)
{
    w->visible = 1;
    w->collapseFrame++;
    if (w->collapseFrame >= 3) {
        w->update = 0;
        w->bounds.y = w->start.y;
        return;
    }
    w->bounds.y = w->start.y + ((3 - w->collapseFrame) * w->start.height) / 3 + w->start.height / 6;
}

void AbmapPadStartSlideIn(int slot)
{
    AbmMenuWindow *chr = &g_AbmapMenuState->windows[slot];

    if (chr->visible == 0 || chr->update != 0) {
        chr->collapseFrame = 0;
        chr->update = AbmapPadSlideInStep;
    }
}

void AbmapWaitMoveEnterCommandMenu(void) {
    AbmapState_HomeOnNode();
    if (lpamng->moveProgress >= 1.0f) {
        AbmapEnterCommandMenu();
    }
}

void AbmapSelectNode(int id, float step)
{
    if (id == lpamng->points[ABM_CURSOR].nodeIndex) {
        AbmapEnterCommandMenu();
        return;
    }
    AbmapInitHoming(id, step);
    if (lpamng->resume.update == 0) {
        lpamng->resume.update = lpamng->active.update;
        lpamng->active.update = AbmapWaitMoveEnterCommandMenu;
    }
}

void AbmapPadQuitHandler(AbmMenuWindow *chr, AbmMenuEntry *sub, int sel, int ok)
{
    abmap_menu_hide_window(ABM_WIN_CONFIRM_QUIT);
    if (ok == 0 || sel != 0) {
        PLAY_SE(MENU_SE_CANCEL);
        AbmapPadStartSlideIn(ABM_WIN_CURSOR);
        return;
    }
    abmap_store_save_and_para();
    TOMenuTermAbilityMap2();
    g_AbmapRunning = 0;
}

void abmap_state_cursor_mode(void)
{
    u16 pad;

    AbmapFreeCursorStep(0);
    if (lpamng->cursorMoving != 0 || lpamng->resume.update != 0) {
        return;
    }
    AbmapTryChangePlayer();
    if (lpamng->resume.update != 0) {
        return;
    }
    if (lpamng->cursorWindowShown == 0) {
        lpamng->cursorWindowShown = 1;
        AbmapPadStartSlideIn(ABM_WIN_CURSOR);
    }
    pad = lpamng->input.pressed;
    if (pad & OP_PAD_CIRCLE) {
        PLAY_SE(MENU_SE_CURSOR);
        lpamng->notice.framesLeft = 0;
        AbmapPadStartSlideOut(ABM_WIN_CURSOR);
        AbmapPadStartSlideOut(ABM_WIN_STATS);
        AbmapPadStartSlideOut(ABM_WIN_SPECIAL);
        AbmapPadStartSlideOut(ABM_WIN_SKILLS);
        AbmapPadStartSlideOut(ABM_WIN_WHITE_MAGIC);
        AbmapPadStartSlideOut(ABM_WIN_BLACK_MAGIC);
        lpamng->statusPage = ABM_PAGE_CURSOR;
        AbmapSelectNode(lpamng->points[lpamng->currentPlayer].nodeIndex, 0.25f);
        return;
    }
    if (pad & OP_PAD_CROSS) {
        AbmMenuWindow *w;
        PLAY_SE(MENU_SE_CURSOR);
        AbmapPadStartSlideOut(ABM_WIN_CURSOR);
        AbmapPadStartSlideOut(ABM_WIN_STATS);
        AbmapPadStartSlideOut(ABM_WIN_SPECIAL);
        AbmapPadStartSlideOut(ABM_WIN_SKILLS);
        AbmapPadStartSlideOut(ABM_WIN_WHITE_MAGIC);
        AbmapPadStartSlideOut(ABM_WIN_BLACK_MAGIC);
        lpamng->statusPage = ABM_PAGE_CURSOR;
        abmap_menu_show_window(ABM_WIN_CONFIRM_QUIT);
        w = abmap_menu_activate_window(ABM_WIN_YES_NO, AbmapPadQuitHandler);
        w->selection = 0;
        w->inputFlags |= ABM_MENU_CANCEL_SELECT_SECOND | ABM_MENU_SILENT_CONFIRM;
        return;
    }
    if (g_AbmapMenuState->windows[ABM_WIN_CURSOR].update != 0 ||
        g_AbmapMenuState->windows[ABM_WIN_STATS].update != 0 ||
        g_AbmapMenuState->windows[ABM_WIN_SKILLS].update != 0 ||
        g_AbmapMenuState->windows[ABM_WIN_SPECIAL].update != 0 ||
        g_AbmapMenuState->windows[ABM_WIN_WHITE_MAGIC].update != 0 ||
        g_AbmapMenuState->windows[ABM_WIN_BLACK_MAGIC].update != 0) {
        return;
    }
    if (!(pad & OP_PAD_TRIANGLE)) {
        return;
    }
    PLAY_SE(MENU_SE_CURSOR);
    lpamng->statusPage++;
    if (lpamng->statusPage >= ABM_PAGE_COUNT) {
        lpamng->statusPage = ABM_PAGE_CURSOR;
    }
    switch (lpamng->statusPage) {
    case ABM_PAGE_CURSOR:
        AbmapPadStartSlideOut(ABM_WIN_BLACK_MAGIC);
        AbmapPadStartSlideIn(ABM_WIN_CURSOR);
        break;
    case ABM_PAGE_STATS:
        abmap_menu_hide_window(ABM_WIN_CURSOR);
        AbmapPadStartSlideIn(ABM_WIN_STATS);
        break;
    case ABM_PAGE_SKILLS:
        AbmapMarkLockedEntries(ABM_WIN_SKILLS);
        abmap_menu_hide_window(ABM_WIN_STATS);
        AbmapPadStartSlideIn(ABM_WIN_SKILLS);
        break;
    case ABM_PAGE_SPECIAL:
        AbmapMarkLockedEntries(ABM_WIN_SPECIAL);
        abmap_menu_hide_window(ABM_WIN_SKILLS);
        AbmapPadStartSlideIn(ABM_WIN_SPECIAL);
        break;
    case ABM_PAGE_WHITE_MAGIC:
        AbmapMarkLockedEntries(ABM_WIN_WHITE_MAGIC);
        abmap_menu_hide_window(ABM_WIN_SPECIAL);
        AbmapPadStartSlideIn(ABM_WIN_WHITE_MAGIC);
        break;
    case ABM_PAGE_BLACK_MAGIC:
        AbmapMarkLockedEntries(ABM_WIN_BLACK_MAGIC);
        abmap_menu_hide_window(ABM_WIN_WHITE_MAGIC);
        AbmapPadStartSlideIn(ABM_WIN_BLACK_MAGIC);
        break;
    }
}

void AbmapCallActiveUpdate(void)
{
    if (lpamng->active.update != 0) {
        lpamng->active.update();
    }
}

void AbmapMarkEmptyMenus(void)
{
    int i;
    AbmMenuWindow *w = &g_AbmapMenuState->windows[ABM_WIN_COMMAND];
    AbmMenuEntry *sub = w->entries;

    for (i = 0; i < w->entryCount; i++, sub++) {
        sub->disabled = 0;
        switch (i) {
        case ABM_COMMAND_MOVE:
            if (MsGetSaveSP(lpamng->currentPlayer) == 0) {
                sub->disabled = 1;
            }
            break;
        case ABM_COMMAND_USE:
            TOAmapMakeItemList(ABM_FILTER_SPHERES);
            if (TOAmapGetItemListMax_thunk() == 0) {
                sub->disabled = 1;
            }
            break;
        }
    }
}

void AbmapEnterCommandMenu(void)
{
    AbmMenuWindow *chr;

    AbmapMarkEmptyMenus();
    chr = abmap_menu_activate_window(ABM_WIN_COMMAND, AbmapPadCommandHandler);
    chr->inputFlags |= ABM_MENU_SILENT_CONFIRM;
}

void AbmapEnterItemMenu(void) {
    AbmMenuWindow *w = &g_AbmapMenuState->windows[ABM_WIN_ITEMS];
    AbmMenuEntry *sub = w->entries;
    u16 cur = lpamng->points[lpamng->currentPlayer].nodeIndex;
    int i;

    for (i = 0; i < w->entryCount; i++, sub++) {
        if (AbmapItemUsableAt(lpamng->currentPlayer, cur, sub->arg.itemId) != 0) {
            sub->disabled = 0;
        } else {
            sub->disabled = 1;
        }
    }
    abmap_menu_activate_window(ABM_WIN_ITEMS, AbmapPadItemHandler);
}

void AbmapFillUseItemMenu(int slot, int filter)
{
    u8 *pos;
    int count;
    int i;
    union { u32 w; u16 id; } packed;

    TOAmapMakeItemList(filter);
    count = TOAmapGetItemListMax_thunk();
    for (i = 0; i < count; i++) {
        int item = TOAmapGetItemType(i);

        if (MsGetSaveItemNum(item) > 0 && MsGetRomItem(item, &pos)->sphereIndex != SLOT_EMPTY) {
            packed.id = item;
            addMenuPrim(slot, 0, packed.w);
        }
    }
}

void AbmapRefreshItems(void)
{
    g_AbmapMenuState->windows[ABM_WIN_ITEMS].entryCount = 0;
    AbmapFillUseItemMenu(ABM_WIN_ITEMS, ABM_FILTER_SPHERES);
}

void AbmapFillCommandMenu(int slot, int group)
{
    u8 *pos;
    int i;
#ifdef FFX_ABM_FIXED_TAGS
    int count = 0x11E;
#else
    int count = MsMenuStatusNumSize();
#endif

    for (i = 0; i < count; i++) {
        MenuCommandEntry *entry = MsMenuStatusNum(i, 0);
        if (entry->group == group) {
            u16 id;
            MsGetRomPlyCommand(entry->id, &pos);
            id = entry->id;
            addMenuPrim(slot, id, id - (TABLE_COMMAND << 12));
        }
    }
}

void AbmapMarkLockedEntries(int slot)
{
    AbmMenuWindow *w = &g_AbmapMenuState->windows[slot];
    AbmMenuEntry *e = w->entries;
    PartySlot *p = MsGetSavePlayerPtr(lpamng->currentPlayer);
    int i;

    for (i = 0; i < w->entryCount; i++, e++) {
        if ((p->commandBits[e->arg.word >> 4] >> (e->arg.word & 0xF)) & 1) {
            e->disabled = 0;
        } else {
            e->disabled = 1;
        }
    }
}

void AbmapMarkCommandMenusLocked(void)
{
    AbmapMarkLockedEntries(ABM_WIN_SKILLS);
    AbmapMarkLockedEntries(ABM_WIN_SPECIAL);
    AbmapMarkLockedEntries(ABM_WIN_WHITE_MAGIC);
    AbmapMarkLockedEntries(ABM_WIN_BLACK_MAGIC);
}

void AbmapPadEntryDrawHelp_e(AbmMenuWindow *menu, AbmMenuEntry *entry, int index, int x, int y)
{
    x += 0xE;
    if (entry->disabled != 0) {
        abmap_draw_mes_font_clut((u8 *)entry->label, x, y, 1);
    } else {
        abmap_draw_mes_font_default((u8 *)entry->label, x, y);
    }
}

void AbmapPadCommandShowHelp(AbmMenuWindow *menu, AbmMenuEntry *entry, int index)
{
    abmap_draw_notice(abmap_get_main_help(entry->arg.word));
}

void AbmapPadEntryDrawItem(AbmMenuWindow *menu, AbmMenuEntry *entry, s32 index, s32 x, s32 y) {
    s32 count;
    u16 item;

    item = entry->arg.itemId;
    count = MsGetSaveItemNum(item);
    if (entry->disabled != 0) {
        abmap_draw_item_icon_name(item, x, y, 1);
        abmap_draw_value_right(count, (x + (s16)menu->bounds.width) - 0x11, y, 1);
        return;
    }
    abmap_draw_item_icon_name(item, x, y, 0);
    abmap_draw_value_right(count, (x + (s16)menu->bounds.width) - 0x11, y, 0);
}

void AbmapPadEntryDrawLabel(AbmMenuWindow *menu, AbmMenuEntry *entry, int index, int x, int y)
{
    if (entry->disabled != 0) {
        abmap_draw_mes_font_clut((u8 *)entry->label, x, y, 1);
    } else {
        abmap_draw_mes_font_default((u8 *)entry->label, x, y);
    }
}

void AbmapPadSphereShowHelp(AbmMenuWindow *menu, AbmMenuEntry *entry, int index)
{
    u8 *arg;
    AbmSphereParam *tbl = abmap_get_item_sphere_param(entry->arg.itemId, &arg);

    if (tbl != 0) {
        abmap_draw_notice(abmap_get_text_by_hiragana(arg, tbl->name.parts));
    }
}

void AbmapPadEntryDrawText(AbmMenuWindow *menu, AbmMenuEntry *entry, int index, int x, int y)
{
    abmap_draw_mes_font_rgba((u8 *)entry->label, x + 4, y - 4, 0, 0x80, 0x80, 0x80, lpamng->textAlpha);
}

void AbmapPadEntryDrawStat(AbmMenuWindow *menu, AbmMenuEntry *entry, s32 index, s32 x, s32 rowY) {
    PartySlot *player;
    s32 y;
    s32 value;
    u32 stat;

    player = MsGetSavePlayerPtr(lpamng->currentPlayer);
    y = rowY - 4;
    abmap_draw_mes_font_default((u8 *)entry->label, x, y);
    /* Slot 1 registers exactly ten stat rows with indices 0 through 9. */
    stat = entry->arg.word;
    switch (stat) {
    case 0:
        value = player->maxHp;
        break;
    case 1:
        value = player->maxMp;
        break;
    case 2:
        value = player->stats[0];
        break;
    case 3:
        value = player->stats[4];
        break;
    case 4:
        value = player->stats[1];
        break;
    case 5:
        value = player->stats[5];
        break;
    case 6:
        value = player->stats[2];
        break;
    case 7:
        value = player->stats[6];
        break;
    case 8:
        value = player->stats[3];
        break;
    case 9:
        value = player->stats[7];
        break;
    }
#ifdef FFX_TARGET_JP
    abmap_draw_value_right(value, x + 0x80, y, 0);
#else
#ifdef FFX_ABM_FIXED_TAGS
    if (FFXGetLang() == 0) {
#else
    if ((FFXGetLang() == 0) && (MsGetSaveConfigEnglish() == 0)) {
#endif
        abmap_draw_value_right(value, x + 0x80, y, 0);
        return;
    }
    abmap_draw_value_right(value, x + 0xA0, y, 0);
#endif
}

void AbmapPadEntryDrawCommandIcon(AbmMenuWindow *menu, AbmMenuEntry *entry, int index, int x, int y)
{
    if (entry->disabled == 0) {
        abmap_draw_command_icon_name(entry->label, x - 0x1C, y - 4, 0);
    }
}

#ifndef FFX_TARGET_JP
void AbmapPadEntryDrawCommandIconCol4(AbmMenuWindow *menu, AbmMenuEntry *entry, int index, int x, int y)
{
    if (entry->disabled == 0) {
        x -= 0x1C;
#ifdef FFX_ABM_FIXED_TAGS
        if ((index & 3) == 1) {
            x -= 0x10;
#else
        if ((index & 3) == 3) {
            x -= 0x14;
#endif
            abmap_draw_command_icon_name(entry->label, x, y - 4, 0);
        } else {
            abmap_draw_command_icon_name(entry->label, x, y - 4, 0);
        }
    }
}

#endif
#ifndef FFX_ABM_FIXED_TAGS
void AbmapPadEntryDrawCommandIconCol3(AbmMenuWindow *menu, AbmMenuEntry *entry, int index, int x, int y)
{
    if (entry->disabled == 0) {
        x -= 0x1C;
        if ((index & 3) >= 2) {
            x += 0x10;
            abmap_draw_command_icon_name(entry->label, x, y - 4, 0);
        } else {
            abmap_draw_command_icon_name(entry->label, x, y - 4, 0);
        }
    }
}

#endif

void sceVu0ViewScreenMatrix(void *matrix, float distance, float scaleX, float scaleY, float centerX, float centerY,
                            float minDepth, float maxDepth, float nearPlane, float farPlane);

void InitLpamng(void)
{
    abmap_menu_init((AbmMenuState *)ABM_MENU_ADDR);
    lpamng = (AbmWork *)ABM_WORK_ADDR;
    abmap_fill_words((void *)ABM_WORK_ADDR, 0, ABM_WORK_BYTES / sizeof(int));
    sceVu0ViewScreenMatrix(lpamng->screenMatrix, 512.0f, 1.0f, 1.0833334f, 2048.0f, 2048.0f, 1.0f, 16777215.0f, 1.0f, 65536.0f);
    sceVu0ViewScreenMatrix(lpamng->clipMatrix, 512.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 16777215.0f, 1.0f, 65536.0f);
    sceVu0UnitMatrix(lpamng->transform.matrix);
    lpamng->position[3] = 1.0f;
    ABM_QUAD(lpamng->previousPosition) = ABM_QUAD(lpamng->position);
    lpamng->scale[0] = lpamng->scale[1] = lpamng->scale[2] = lpamng->scale[3] = 1.0f;
    abmap_enter_cursor_mode();
    lpamng->pulseScale = 0x80;
    lpamng->currentPlayer = TOMenuMainGetSelectChrNum();
    lpamng->input.previous = 0xFFFF;
    lpamng->drawBlocked = lpamng->firstDrawPending = 1;
}

extern void AbmapLoadOef(void);
extern void LoadAbmap(void);
extern void LoadSaveAbmap(void);
extern void abmap_sync_cursor_position(void);
extern void abmap_reset_link_points(void);
extern void abmap_clear_lights(void);
extern void AbmapResetCursorCamera(void);

void eiAbmStart(void)
{
#ifdef FFX_ABM_LANGUAGE_WINDOWS
    int lang;
#endif
    int i;

    g_AbmapRunning = 0;
#ifdef FFX_ABM_LANGUAGE_WINDOWS
    lang = FFXGetLang();
    if (lang >= 0) {
        if (lang < 2) {
            g_AbmapCjkText = 0;
        } else if (lang < 7) {
            g_AbmapCjkText = 1;
        }
    }
#endif
    InitLpamng();
    AbmapLoadOef();
    LoadAbmap();
    TOMenuTransFacePlyTex();
    lpamng->joinedMask = 0;
    for (i = 0; i < BTL_MAIN_PARTY; i++) {
        int joined = MsGetSavePlyJoined(i);
        if (joined == 1) {
            lpamng->joinedMask |= joined << i;
            AbmapInitPlyTag(i, 0, 2.0f, 0x80404040, 0x80404040, 0x80808080);
        }
    }
    LoadSaveAbmap();
    for (i = 0; i < BTL_MAIN_PARTY; i++) {
        /* Index first. Direct points[i] adds the field offset before the stride. */
        u8 *p = (u8 *)lpamng;
        p += i * sizeof(AbmGridPoint);
        if (((AbmGridPoint *)(p + offsetof(AbmWork, points)))->radius > 0.0f) {
            AbmapSetChrMarker(i);
            AbmapPositionPlyTag(i);
        }
    }
    lpamng->labelLayoutDirty = 1;
    AbmapInitPlyTag(ABM_CURSOR, lpamng->points[lpamng->currentPlayer].nodeIndex, 2.0f, 0x80808080, 0x80808080, 0x80FFFFFF);
    abmap_sync_cursor_position();
    abmap_reset_link_points();
    abmap_clear_lights();
    AbmapResetCursorCamera();
    pppInitEnv(g_AbmapHeapMgr, &g_AbmapPppHeapCfg, ABM_PPP_HEAP, ABM_PPP_HEAP_BYTES);
    abmap_menu_setup_window(ABM_WIN_HELP, 0x12, 0, 0x1E, 1, 1, 0, 0, AbmapPadEntryDrawHelp_e, AbmapPadCommandShowHelp);
    abmap_menu_show_window(ABM_WIN_HELP);
#ifdef FFX_ABM_LANGUAGE_WINDOWS
    if (g_AbmapCjkText != 0) {
        abmap_menu_setup_window(ABM_WIN_COMMAND, 0xA, 0x118, 4, 2, 1, 1, 2, AbmapPadEntryDrawHelp_e, AbmapPadCommandShowHelp);
    } else
#endif
    {
        abmap_menu_setup_window(ABM_WIN_COMMAND, 0xA, 0x118, 2, 2, 1, 1, 2, AbmapPadEntryDrawHelp_e, AbmapPadCommandShowHelp);
    }
    addMenuPrim(ABM_WIN_COMMAND, (sptr)abmap_get_main_mes(ABM_TEXT_MOVE), ABM_TEXT_MOVE);
    addMenuPrim(ABM_WIN_COMMAND, (sptr)abmap_get_main_mes(ABM_TEXT_USE), ABM_TEXT_USE);
    abmap_menu_setup_window(ABM_WIN_ITEMS, 0xA, 0x118, 0xC, 4, 1, 1, 0, AbmapPadEntryDrawItem, AbmapPadSphereShowHelp);
    AbmapRefreshItems();
#ifdef FFX_ABM_LANGUAGE_WINDOWS
    if (g_AbmapCjkText != 0) {
        abmap_menu_setup_window(ABM_WIN_CURSOR, 0x1A, 0x18C, 0xC, 1, 1, 0, 0, AbmapPadEntryDrawText, 0);
    } else
#endif
    {
        abmap_menu_setup_window(ABM_WIN_CURSOR, 0x1A, 0x18C, 9, 1, 1, 0, 0, AbmapPadEntryDrawText, 0);
    }
    addMenuPrim(ABM_WIN_CURSOR, (sptr)abmap_get_main_mes(ABM_TEXT_DISPLAY_STATUS), ABM_TEXT_DISPLAY_STATUS);
    abmap_menu_setup_window(ABM_WIN_STATS, 0x1A, 0x13C, 0x1D, 5, 2, 0, 0x20, AbmapPadEntryDrawStat, 0);
    addMenuPrim(ABM_WIN_STATS, (sptr)abmap_get_status_mes(ABM_STATUS_HP), 0);
    addMenuPrim(ABM_WIN_STATS, (sptr)abmap_get_status_mes(ABM_STATUS_MP), 1);
    addMenuPrim(ABM_WIN_STATS, (sptr)abmap_get_status_mes(ABM_STATUS_STRENGTH), 2);
    addMenuPrim(ABM_WIN_STATS, (sptr)abmap_get_status_mes(ABM_STATUS_AGILITY), 3);
    addMenuPrim(ABM_WIN_STATS, (sptr)abmap_get_status_mes(ABM_STATUS_DEFENSE), 4);
    addMenuPrim(ABM_WIN_STATS, (sptr)abmap_get_status_mes(ABM_STATUS_LUCK), 5);
    addMenuPrim(ABM_WIN_STATS, (sptr)abmap_get_status_mes(ABM_STATUS_MAGIC), 6);
    addMenuPrim(ABM_WIN_STATS, (sptr)abmap_get_status_mes(ABM_STATUS_EVASION), 7);
    addMenuPrim(ABM_WIN_STATS, (sptr)abmap_get_status_mes(ABM_STATUS_MAGIC_DEFENSE), 8);
    addMenuPrim(ABM_WIN_STATS, (sptr)abmap_get_status_mes(ABM_STATUS_ACCURACY), 9);
#ifndef FFX_ABM_FIXED_TAGS
    if (FFXGetLang() == 0) {
        abmap_menu_setup_window(ABM_WIN_SKILLS, 0x1A, 0x100, 0x1D, 8, 3, 0, 0x20, AbmapPadEntryDrawCommandIcon, 0);
    } else
#endif
    {
#ifdef FFX_ABM_FOUR_LINKS
        abmap_menu_setup_window(ABM_WIN_SKILLS, 0x1A, 0x100, 0x1D, 8, 2, 0, 0x20, AbmapPadEntryDrawCommandIcon, 0);
#else
        abmap_menu_setup_window(ABM_WIN_SKILLS, 0x1A, 0x100, 0x1D, 8, 3, 0, 0x20, AbmapPadEntryDrawCommandIcon, 0);
#endif
    }
    AbmapFillCommandMenu(ABM_WIN_SKILLS, ABM_GROUP_SKILLS);
#ifdef FFX_TARGET_JP
    abmap_menu_setup_window(ABM_WIN_SPECIAL, 0x1A, 0x13C, 0x1D, 5, 4, 0, 0x20, AbmapPadEntryDrawCommandIcon, 0);
#elif defined(FFX_ABM_FIXED_TAGS)
    if (FFXGetLang() == 0) {
        abmap_menu_setup_window(ABM_WIN_SPECIAL, 0x1A, 0x13C, 0x1D, 5, 4, 0, 0x20, AbmapPadEntryDrawCommandIcon, 0);
    } else {
        abmap_menu_setup_window(ABM_WIN_SPECIAL, 0x1A, 0x13C, 0x1D, 5, 4, 0, 0x20, AbmapPadEntryDrawCommandIconCol4, 0);
    }
#else
    if (FFXGetLang() == 0) {
        if (FFXGetLang() == 0 && MsGetSaveConfigEnglish() == 0) {
            abmap_menu_setup_window(ABM_WIN_SPECIAL, 0x1A, 0x128, 0x1D, 6, 4, 0, 0x20, AbmapPadEntryDrawCommandIconCol4, 0);
#ifndef FFX_ABM_FOUR_LINKS
        } else if (FFXGetLang() == 0) {
            abmap_menu_setup_window(ABM_WIN_SPECIAL, 0x1A, 0x100, 0x1D, 8, 3, 0, 0x20, AbmapPadEntryDrawCommandIcon, 0);
#endif
        } else {
            abmap_menu_setup_window(ABM_WIN_SPECIAL, 0x1A, 0x128, 0x1D, 6, 4, 0, 0x20, AbmapPadEntryDrawCommandIconCol3, 0);
        }
    } else {
#ifdef FFX_ABM_FOUR_LINKS
        abmap_menu_setup_window(ABM_WIN_SPECIAL, 0x1A, 0x13C, 0x1D, 5, 4, 0, 0x20, AbmapPadEntryDrawCommandIconCol3, 0);
#else
        abmap_menu_setup_window(ABM_WIN_SPECIAL, 0x1A, 0x100, 0x1D, 8, 3, 0, 0x20, AbmapPadEntryDrawCommandIcon, 0);
#endif
    }
#endif
    AbmapFillCommandMenu(ABM_WIN_SPECIAL, ABM_GROUP_SPECIAL);
    abmap_menu_setup_window(ABM_WIN_WHITE_MAGIC, 0x1A, 0x128, 0x1D, 6, 4, 0, 0x20, AbmapPadEntryDrawCommandIcon, 0);
    AbmapFillCommandMenu(ABM_WIN_WHITE_MAGIC, ABM_GROUP_WHITE_MAGIC);
    abmap_menu_setup_window(ABM_WIN_BLACK_MAGIC, 0x1A, 0x13C, 0x1D, 5, 4, 0, 0x20, AbmapPadEntryDrawCommandIcon, 0);
    AbmapFillCommandMenu(ABM_WIN_BLACK_MAGIC, ABM_GROUP_BLACK_MAGIC);
#ifdef FFX_ABM_LANGUAGE_WINDOWS
    if (g_AbmapCjkText != 0) {
        abmap_menu_setup_window(ABM_WIN_CONFIRM_MOVE, 0x1E, 0x118, 0xD, 1, 1, 0, 4, AbmapPadEntryDrawLabel, 0);
    } else
#endif
    {
        abmap_menu_setup_window(ABM_WIN_CONFIRM_MOVE, 0x1E, 0x118, 8, 1, 1, 0, 4, AbmapPadEntryDrawLabel, 0);
    }
    addMenuPrim(ABM_WIN_CONFIRM_MOVE, (sptr)abmap_get_main_mes(ABM_TEXT_PROCEED), ABM_TEXT_PROCEED);
#ifndef FFX_ABM_FIXED_TAGS
    if (FFXGetLang() == 0 && MsGetSaveConfigEnglish() == 0)
#endif
    {
        abmap_menu_setup_window(ABM_WIN_CONFIRM_QUIT, 0x1E, 0x118, 0xA, 1, 1, 0, 2, AbmapPadEntryDrawLabel, 0);
    }
#ifndef FFX_ABM_FIXED_TAGS
#ifdef FFX_ABM_LANGUAGE_WINDOWS
    else if (g_AbmapCjkText != 0) {
        abmap_menu_setup_window(ABM_WIN_CONFIRM_QUIT, 0x1E, 0x118, 0xB, 1, 1, 0, 2, AbmapPadEntryDrawLabel, 0);
    }
#endif
    else {
        abmap_menu_setup_window(ABM_WIN_CONFIRM_QUIT, 0x1E, 0x118, 7, 1, 1, 0, 2, AbmapPadEntryDrawLabel, 0);
    }
#endif
    addMenuPrim(ABM_WIN_CONFIRM_QUIT, (sptr)abmap_get_main_mes(ABM_TEXT_EXIT), ABM_TEXT_EXIT);
#ifdef FFX_ABM_LANGUAGE_WINDOWS
    if (g_AbmapCjkText != 0) {
        abmap_menu_setup_window(ABM_WIN_YES_NO, 0xA, 0x154, 2, 2, 1, 1, 0, AbmapPadEntryDrawHelp_e, 0);
    } else
#endif
    {
        abmap_menu_setup_window(ABM_WIN_YES_NO, 0xA, 0x154, 2, 2, 1, 1, 0, AbmapPadEntryDrawHelp_e, 0);
    }
    addMenuPrim(ABM_WIN_YES_NO, (sptr)abmap_get_main_mes(ABM_TEXT_YES), ABM_TEXT_YES);
    addMenuPrim(ABM_WIN_YES_NO, (sptr)abmap_get_main_mes(ABM_TEXT_NO), ABM_TEXT_NO);
}

void eiAbmExitNop(void) {
}

extern void AbmapCtrlTilt(void);
extern void AbmapPadCtrl(void);
extern void AbmapPulseCursor(void);
extern void AbmapSpreadPlyTags(void);

static inline int AbmapTryChangePlayerAndCheckHoming(void)
{
    AbmapTryChangePlayer();
    return lpamng->active.update == AbmapState_HomeOnNode;
}

void eiAbmCalc(void)
{
    Vec4 v0;
    Vec4 v1;

    g_AbmapRunning = 1;
    ABM_QUAD(lpamng->previousPosition) = ABM_QUAD(lpamng->position);
    if (lpamng->openingFrame == 0) {
        abmap_menu_show_window(ABM_WIN_CURSOR);
    }
    if (lpamng->openingFrame < 0x15) {
        AbmWork *p = lpamng;
        s32 t = p->openingFrame;
        if (t <= 0) {
            p->fadeInLevel = 0.0f;
        } else if (t < 0xF) {
            p->fadeInLevel = (float)t / 15.0f;
        } else {
            p->fadeInLevel = 1.0f;
        }
        p = lpamng;
        p->fadeInCopies[0] = p->fadeInCopies[1] = p->fadeInLevel;
        t = p->openingFrame - 10;
        if (t <= 0) {
            p->labelLevel = 0.0f;
            p->textAlpha = 0;
        } else if (t < 10) {
            float f = (float)t / 10.0f;
            p->labelLevel = f;
            p->textAlpha = (u8)(s32)(f * 128.0f);
        } else {
            p->textAlpha = 0x80;
            p->labelLevel = 1.0f;
        }
        lpamng->openingFrame++;
    } else {
        AbmapReadPad(0, &lpamng->input);
        if (g_AbmapMenuState->activeSlot < 0 || lpamng->zoomFrames > 0) {
            AbmapCtrlZoom();
        }
        if (g_AbmapMenuState->activeSlot < 0 || lpamng->tiltFrames > 0) {
            AbmapCtrlTilt();
        }
        if (g_AbmapMenuState->activeSlot < 0) {
            AbmapCallActiveUpdate();
        } else {
            if (g_AbmapMenuState->activeSlot == ABM_WIN_COMMAND && AbmapTryChangePlayerAndCheckHoming()) {
                lpamng->active.update();
            } else {
                AbmapPadCtrl();
            }
        }
        abmap_menu_update_windows();
    }
    AbmapPulseCursor();
    lpamng->frameCounter++;
    lpamng->pulseFrame++;
    lpamng->fadeFrame++;
    if (lpamng->fadeFrame >= 0x65) {
        lpamng->fadeFrame = 0x64;
    }
    sceVu0CopyVector(&v0, lpamng->position);
    v1.x = 256.0f;
    v1.y = 208.0f;
    v1.z = 0.0f;
    v1.w = 1.0f;
    sceVu0ScaleVector(&v1, &v1, 1.0f / lpamng->scale[0]);
    if (v0.x < lpamng->gridMinX + 128.0f + v1.x) {
        if (lpamng->windowSide != ABM_WINDOWS_RIGHT) {
            lpamng->windowSide = ABM_WINDOWS_RIGHT;
            if (lpamng->drawBlocked == 0) {
                lpamng->windowSliding = 1;
            }
        }
    } else if (lpamng->gridMaxX - 128.0f - v1.x < v0.x) {
        if (lpamng->windowSide != ABM_WINDOWS_LEFT) {
            lpamng->windowSide = ABM_WINDOWS_LEFT;
            if (lpamng->drawBlocked == 0) {
                lpamng->windowSliding = 1;
            }
        }
    }
    v1.x = 256.0f;
    v1.y = 208.0f;
    v1.z = 96.0f;
    v1.w = 1.0f;
    sceVu0ScaleVector(&v1, &v1, 1.0f / lpamng->scale[0]);
    v1.x -= v1.z;
    v1.y -= v1.z;
    {
        float minX = lpamng->gridMinX + v1.x;
        float maxX = lpamng->gridMaxX - v1.x;
        if (maxX < minX) {
            v0.x = 0.0f;
        } else if (v0.x < minX) {
            v0.x = minX;
        } else if (maxX < v0.x) {
            v0.x = maxX;
        }
    }
    {
        float minY = lpamng->gridMinY + v1.y;
        float maxY = lpamng->gridMaxY - v1.y;
        if (maxY < minY) {
            v0.y = 0.0f;
        } else if (v0.y < minY) {
            v0.y = minY;
        } else if (maxY < v0.y) {
            v0.y = maxY;
        }
    }
    pppGetRotMatrixXYZ(lpamng->transform.matrix, lpamng->rotation);
    sceVu0CopyMatrix(lpamng->viewMatrix, lpamng->transform.matrix);
    sceVu0MulMatrix(lpamng->gridToClip, lpamng->clipMatrix, lpamng->viewMatrix);
    {
        u8 *m = lpamng->transform.matrix;
        float *s = &lpamng->scale[0];
        VU0_SCALE_BASIS_VF9_INPLACE(m, s);
    }
    v0.w = 1.0f;
    sceVu0ApplyMatrix(&lpamng->transform.parts.translation[0], lpamng->transform.matrix, &v0);
    lpamng->transform.parts.translation[0] = -lpamng->transform.parts.translation[0];
    lpamng->transform.parts.translation[1] = -lpamng->transform.parts.translation[1];
    lpamng->transform.parts.translation[2] = -lpamng->transform.parts.translation[2] + 512.0f;
    sceVu0MulMatrix(lpamng->gridToScreen, lpamng->screenMatrix, lpamng->transform.matrix);
    if (lpamng->labelLayoutDirty != 0) {
        AbmapSpreadPlyTags();
        lpamng->labelLayoutDirty = 0;
    }
    lpamng->drawBlocked = 0;
}

void eiAbmDraw(void)
{
    SgDBuffDc *src;

    if (lpamng->drawBlocked == 0) {
        op_loop_ffx_before();
        op_loop_ffx_after();
        src = TOMenuGetDBuffDC(&g_OpGs1DBuffIndex);
        g_OpGs1DBuff.page[0].draw = src->page[0].draw[0];
        g_OpGs1DBuff.page[1].draw = src->page[1].draw[0];
        op_gs1_init_thunk(&g_OpGs1DBuff, g_OpGs1DBuffIndex & 1);
        op_gs1_transfer();
        op_oef2_tex_clut_cue_loop();
        op_oef2_tex_clut_ovl_trans(0xFFFFFFFF);
        op_zbuf_fill(0);
        op_flash_path3(0x01000000, 0x88, 0);
        eiAbmDrawImmediate();
        op_ot_draw();
        EE_PROTO(int (*)(void), op_loop_end_ffx)();
        lpamng->firstDrawPending = 0;
    }
}

void eiAbmFrameNop(void) {
}

extern u16 g_AbmapStartPositionType0[];
extern u16 g_AbmapStartPositionType1[];
extern u16 g_AbmapStartPositionType2[];
extern u16 *g_AbmapStartNodeListsType0[];
extern u16 *g_AbmapStartNodeListsType1[];
extern u16 *g_AbmapStartNodeListsType2[];

/* The initial contents file stores one byte per node after an eight-byte
 * header. The player's active nodes and position come from separate lists. */
void AbmapBuildInitialSave(SaveSphereGrid *dst)
{
    /* Walk the header by halfwords. A struct drops the post-increment
     * and changes the register saved across the disc read. */
    u16 buf[0x500 / sizeof(u16)];
    u16 *hdr = buf;
    int i;
#ifndef FFX_TARGET_JP
    s32 *flags = &MsGetSaveMenu()->options.flags;
    int mode = (*flags >> SAVE_OPTION_SPHERE_GRID) & SAVE_OPTION_SPHERE_GRID_MASK;

    g_AbmapRunning = 0;
    switch (mode) {
    case ABM_GRID_TYPE_0:
        abmap_load_cd_file(ABM_FILE_INITIAL_0, buf);
        break;
    case ABM_GRID_TYPE_1:
        abmap_load_cd_file(ABM_FILE_INITIAL_1, buf);
        break;
    default:
        abmap_load_cd_file(ABM_FILE_INITIAL_2, buf);
        break;
    }
#ifndef FFX_ABM_FOUR_LINKS
    memset(dst, 0, sizeof(*dst));
#endif
#else
    g_AbmapRunning = 0;
    abmap_load_cd_file(ABM_FILE_INITIAL_0, buf);
#endif
    if (*hdr++ == ABM_MAP_MAGIC) {
        int n = *hdr;
        u8 *src = (u8 *)(hdr + 3);
        int j;
        for (j = 0; j < n; j++) {
            dst->nodes[j].content = *src++;
        }
    }
    for (i = 0; i < BTL_MAIN_PARTY; i++) {
        u16 *p;
#ifdef FFX_TARGET_JP
        p = g_AbmapStartNodeListsType0[i];
#else
        switch ((*flags >> SAVE_OPTION_SPHERE_GRID) & SAVE_OPTION_SPHERE_GRID_MASK) {
        case ABM_GRID_TYPE_0:
            p = g_AbmapStartNodeListsType0[i];
            break;
        case ABM_GRID_TYPE_1:
            p = g_AbmapStartNodeListsType1[i];
            break;
        default:
            p = g_AbmapStartNodeListsType2[i];
            break;
        }
#endif
        while (*p != ABM_NO_NODE) {
            dst->nodes[*p].activatedBy |= 1 << i;
            p++;
        }
    }
    {
        u16 *out = dst->position;
#ifdef FFX_TARGET_JP
        int j;
        for (j = 0; j < BTL_MAIN_PARTY; j++) {
            *out++ = g_AbmapStartPositionType0[j];
        }
#else
        for (i = 0; i < BTL_MAIN_PARTY; i++) {
            switch ((*flags >> SAVE_OPTION_SPHERE_GRID) & SAVE_OPTION_SPHERE_GRID_MASK) {
            case ABM_GRID_TYPE_0:
                out[i] = g_AbmapStartPositionType0[i];
                break;
            case ABM_GRID_TYPE_1:
                out[i] = g_AbmapStartPositionType1[i];
                break;
            default:
                out[i] = g_AbmapStartPositionType2[i];
                break;
            }
        }
#endif
    }
    abmap_update_all_para();
}

#ifndef FFX_ABM_FIXED_TAGS
void eiAbmSetLang(void)
{
    if (MsGetSaveConfigEnglish() == 0) {
        T6_VT->selectGroup(ABM_TABLE_DEFAULT);
    } else {
        T6_VT->selectGroup(ABM_TABLE_ENGLISH);
    }
    T6_VT->readFile(ABM_TABLE_SPHERES, g_AbmapSphereParams, 0, 0);
    T6_VT->readFile(ABM_TABLE_NODES, g_AbmapExcelTable, 0, 0);
    T6_VT->sync(0);
    FlushCache(0);
}
#endif

void *Sg_MemGetTmp(s32 size);

void eiAbmLoad(void) {
#ifdef FFX_ABM_FIXED_TAGS
    g_CdSys.selectGroup(ABM_TABLE_DEFAULT);
    g_AbmapSphereParams = Sg_MemGetTmp(g_CdSys.fileSize(ABM_TABLE_SPHERES));
    g_CdSys.readFile(ABM_TABLE_SPHERES, g_AbmapSphereParams, 0, 0);
    g_AbmapExcelTable = Sg_MemGetTmp(g_CdSys.fileSize(ABM_TABLE_NODES));
    g_CdSys.readFile(ABM_TABLE_NODES, g_AbmapExcelTable, 0, 0);
    g_CdSys.sync(0);
    FlushCache(0);
#else
    int sphereBytes, nodeBytes, englishSphereBytes, englishNodeBytes, maxNodeBytes;

    g_CdSys.selectGroup(ABM_TABLE_DEFAULT);
    sphereBytes = g_CdSys.fileSize(ABM_TABLE_SPHERES);
    nodeBytes = g_CdSys.fileSize(ABM_TABLE_NODES);
    g_CdSys.selectGroup(ABM_TABLE_ENGLISH);
    englishSphereBytes = g_CdSys.fileSize(ABM_TABLE_SPHERES);
    englishNodeBytes = g_CdSys.fileSize(ABM_TABLE_NODES);
    maxNodeBytes = nodeBytes < englishNodeBytes ? englishNodeBytes : nodeBytes;
    g_AbmapSphereParams = Sg_MemGetTmp(sphereBytes >= englishSphereBytes ? sphereBytes : englishSphereBytes);
    g_AbmapExcelTable = Sg_MemGetTmp(maxNodeBytes);
    eiAbmSetLang();
#endif
}

int AbmapIsRunning(void)
{
    return g_AbmapRunning;
}

int AbmapGetDummyCtrlPulsePolls(void)
{
    return 2;
}

void AbmapQuitMenu(void)
{
    abmap_store_save_and_para();
    TOMenuTermAbilityMap2();
    g_AbmapRunning = 0;
}

void *AbmapGetBuildDateStr(void) {
    return g_AbmapBuildDateStr;
}

int NkzGetMonsterListNum(void)
{
    return CAPTURE_GROUP_ENTRY_COUNT;
}

float NkzGetAuronLimitTime(int level) {
    return g_NkzAuronLimitTimeTable[level];
}

u8 *NkzGetAuronLimitButtonData(int level)
{
    return g_NkzAuronLimitButtonDataTable[level];
}

float NkzGetTidusLimitTime(int level) {
    return g_NkzTidusLimitTimeTable[level];
}

#ifndef FFX_PARTIAL_EE
/* The cursor light takes the current player's four components in one load. */
AbmapLightColor g_AbmapPlayerLightColors[BTL_MAIN_PARTY] PAL_DATA("player_lights") = {
    { { 0.625f,    0.875f,    1.0f,   1.0f } },
    { { 0.8203125f, 0.8203125f, 1.0f,   1.0f } },
    { { 1.0f,      0.625f,    0.5f,   1.0f } },
    { { 0.625f,    0.625f,    1.0f,   1.0f } },
    { { 1.0f,      0.875f,    0.625f, 1.0f } },
    { { 0.875f,    0.625f,    1.0f,   1.0f } },
    { { 0.625f,    1.0f,      0.625f, 1.0f } }
};

/* The battle menu looks up the time limit by Overdrive level. It reads
 * Auron's 32-byte rows as little-endian pad masks up to the first 0xffff. */
float g_NkzAuronLimitTimeTable[4] PAL_DATA("auron_times") = { 4.0f, 4.0f, 4.0f, 3.0f };
float g_NkzTidusLimitTimeTable[4] PAL_DATA("tidus_times") = { 3.0f, 3.0f, 3.0f, 2.0f };
#define PAD_MASK(mask) ((mask) & 0xff), ((mask) >> 8)
u8 g_NkzAuronLimitButtonDataTable[4][0x20] PAL_DATA("auron_buttons") = {
    { PAD_MASK(OP_PAD_TRIANGLE), PAD_MASK(OP_PAD_CROSS), PAD_MASK(OP_PAD_SQUARE), PAD_MASK(OP_PAD_CIRCLE),
      PAD_MASK(OP_PAD_LEFT), PAD_MASK(OP_PAD_RIGHT), PAD_MASK(OP_PAD_CIRCLE), PAD_MASK(0xffff) },
    { PAD_MASK(OP_PAD_DOWN), PAD_MASK(OP_PAD_LEFT), PAD_MASK(OP_PAD_UP), PAD_MASK(OP_PAD_RIGHT),
      PAD_MASK(OP_PAD_L1), PAD_MASK(OP_PAD_R1), PAD_MASK(OP_PAD_CROSS), PAD_MASK(OP_PAD_CIRCLE), PAD_MASK(0xffff) },
    { PAD_MASK(OP_PAD_UP), PAD_MASK(OP_PAD_L1), PAD_MASK(OP_PAD_DOWN), PAD_MASK(OP_PAD_R1),
      PAD_MASK(OP_PAD_RIGHT), PAD_MASK(OP_PAD_LEFT), PAD_MASK(OP_PAD_TRIANGLE), PAD_MASK(0xffff) },
    { PAD_MASK(OP_PAD_CIRCLE), PAD_MASK(OP_PAD_RIGHT), PAD_MASK(OP_PAD_R1), PAD_MASK(OP_PAD_LEFT),
      PAD_MASK(OP_PAD_L1), PAD_MASK(OP_PAD_TRIANGLE), PAD_MASK(0xffff) }
};
#undef PAD_MASK

/* AbmapBuildInitialSave assigns a starting position and activates each
 * player's separate list of nodes. Grids 0 and 1 have the same starting
 * state but store their own copies. A node ID of zero is valid on grid 2. */
#define STANDARD_POSITIONS { 0, 341, 540, 637, 56, 224, 448 }
u16 g_AbmapStartPositionType0[7] PAL_DATA("start_pos0") = STANDARD_POSITIONS;
u16 g_AbmapStartPositionType1[7] PAL_DATA("start_pos1") = STANDARD_POSITIONS;
u16 g_AbmapStartPositionType2[7] PAL_DATA("start_pos2") = { 43, 9, 38, 13, 24, 19, 80 };
#undef STANDARD_POSITIONS

enum { START_NODE_END = 0xffff };
u16 g_AbmapStartNodesType0Tidus[] PAL_DATA("nodes0_0") = { START_NODE_END };
u16 g_AbmapStartNodesType0Yuna[] PAL_DATA("nodes0_1") = { 335, 336, START_NODE_END };
u16 g_AbmapStartNodesType0Auron[] PAL_DATA("nodes0_2") = { 541, START_NODE_END };
u16 g_AbmapStartNodesType0Kimahri[] PAL_DATA("nodes0_3") = { 636, START_NODE_END };
u16 g_AbmapStartNodesType0Wakka[] PAL_DATA("nodes0_4") = { 57, START_NODE_END };
u16 g_AbmapStartNodesType0Lulu[] PAL_DATA("nodes0_5") = { 220, 221, 222, 223, START_NODE_END };
u16 g_AbmapStartNodesType0Rikku[] PAL_DATA("nodes0_6") = { 449, 450, START_NODE_END };

u16 g_AbmapStartNodesType1Tidus[] PAL_DATA("nodes1_0") = { START_NODE_END };
u16 g_AbmapStartNodesType1Yuna[] PAL_DATA("nodes1_1") = { 335, 336, START_NODE_END };
u16 g_AbmapStartNodesType1Auron[] PAL_DATA("nodes1_2") = { 541, START_NODE_END };
u16 g_AbmapStartNodesType1Kimahri[] PAL_DATA("nodes1_3") = { 636, START_NODE_END };
u16 g_AbmapStartNodesType1Wakka[] PAL_DATA("nodes1_4") = { 57, START_NODE_END };
u16 g_AbmapStartNodesType1Lulu[] PAL_DATA("nodes1_5") = { 220, 221, 222, 223, START_NODE_END };
u16 g_AbmapStartNodesType1Rikku[] PAL_DATA("nodes1_6") = { 449, 450, START_NODE_END };

u16 g_AbmapStartNodesType2Tidus[] PAL_DATA("nodes2_0") = { START_NODE_END };
u16 g_AbmapStartNodesType2Yuna[] PAL_DATA("nodes2_1") = { 0, 8, START_NODE_END };
u16 g_AbmapStartNodesType2Auron[] PAL_DATA("nodes2_2") = { 39, START_NODE_END };
u16 g_AbmapStartNodesType2Kimahri[] PAL_DATA("nodes2_3") = { 13, START_NODE_END };
u16 g_AbmapStartNodesType2Wakka[] PAL_DATA("nodes2_4") = { 31, START_NODE_END };
u16 g_AbmapStartNodesType2Lulu[] PAL_DATA("nodes2_5") = { 14, 15, 16, 17, START_NODE_END };
u16 g_AbmapStartNodesType2Rikku[] PAL_DATA("nodes2_6") = { 40, 41, START_NODE_END };

u16 *g_AbmapStartNodeListsType0[7] PAL_DATA("start_nodes0") = {
    g_AbmapStartNodesType0Tidus, g_AbmapStartNodesType0Yuna, g_AbmapStartNodesType0Auron,
    g_AbmapStartNodesType0Kimahri, g_AbmapStartNodesType0Wakka, g_AbmapStartNodesType0Lulu,
    g_AbmapStartNodesType0Rikku
};
u16 *g_AbmapStartNodeListsType1[7] PAL_DATA("start_nodes1") = {
    g_AbmapStartNodesType1Tidus, g_AbmapStartNodesType1Yuna, g_AbmapStartNodesType1Auron,
    g_AbmapStartNodesType1Kimahri, g_AbmapStartNodesType1Wakka, g_AbmapStartNodesType1Lulu,
    g_AbmapStartNodesType1Rikku
};
u16 *g_AbmapStartNodeListsType2[7] PAL_DATA("start_nodes2") = {
    g_AbmapStartNodesType2Tidus, g_AbmapStartNodesType2Yuna, g_AbmapStartNodesType2Auron,
    g_AbmapStartNodesType2Kimahri, g_AbmapStartNodesType2Wakka, g_AbmapStartNodesType2Lulu,
    g_AbmapStartNodesType2Rikku
};
#endif
