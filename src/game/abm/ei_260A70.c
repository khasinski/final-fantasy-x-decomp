/* tu_284 0x260a70-0x265f78: low; ~ei (config/tu_map.tsv) */
#define AbmapEnterItemMenu _hdr_AbmapEnterItemMenu
#define sceVu0InterVectorXYZ _hdr_sceVu0InterVectorXYZ
#define func_001BE7B8 _hdr_func_001BE7B8
#define func_00293740 _hdr_func_00293740
#include "common.h"
#include "ffx/menu_sound.h"
#include "ffx/particle_slot.h"
#include "vu0.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"
#include "ffx/particle_vector.h"
#undef func_001BE7B8
#undef sceVu0InterVectorXYZ
#undef AbmapEnterItemMenu
#undef func_00293740


AbmGridPoint *func_0025A0C8(int i);


void AbmapEnterItemMenu(void);
void sceVu0InterVectorXYZ(float *dst, float *src1, float *src2, float t);
int func_001BE7B8(int id);
void AbmapCalcMoveCosts(u16 id, u16 n, int bit);
void func_00258410(int n, u8 mode);



/* EE quadword copies of aligned Sphere Grid vectors. */
#define ABM_QUAD(ptr) (*(u_long128 *)(ptr))
extern u_long128 D_00327790[];
extern float eff_sin_t[];


void AbmapRunPart(Slot80 *arg0) __attribute__((register_precision(s3, 128)));
/* DEBT(CAST) */
void AbmapRunPart(Slot80 *arg0) {
    if (arg0->slotIndex != 0) {
        sceVu0CopyMatrix(D_006A3A70, lpamng->m11390);
        sceVu0CopyMatrix(D_006A3970, lpamng->transform.matrix);
        *(float *)(D_006A3A70 + 0x38) += 29184.0f;
        pppSetMatrix(arg0);
        sceVu0MulMatrix(D_006A39B0, D_006A3970, D_006A3930);
        sceVu0MulMatrix(D_006A3AB0, D_006A3A70, D_006A39B0);
        D_006A3924 = D_006A3690;
        if (_pppRunPart(arg0, 0x30) != 0) {
            arg0->slotIndex = 0U;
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
    GlobalWork *w;

    if (D_006A391C->activeSlot < 0) {
        if (lpamng->input.pressed & 0x100) {
            lpamng->zoomPreset++;
            if (lpamng->zoomPreset >= 3) {
                lpamng->zoomPreset = 0;
            }
            lpamng->zoomFrames = 30;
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
            int angle = ((30 - w->zoomFrames) * 0x4000) / 30;
            float v = eff_sin_t[((u32)angle >> 4) & 0xFFF];
            v = (w->zoom.target - w->zoom.start) * v + w->zoom.start;
            w->scale[2] = v;
            w->scale[1] = v;
            w->scale[0] = v;
        }
    }
}

float func_00260D50(void)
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

void AbmapCtrlTilt(void)
{
    GlobalWork *w;

    if (D_006A391C->activeSlot < 0) {
        if (lpamng->input.pressed & 2) {
            if (++lpamng->tiltPreset >= 3) {
                lpamng->tiltPreset = 0;
            }
            goto set_rot; /* DEBT(GOTO): preserve ee-gcc CFG */
        } else if (lpamng->input.pressed & 1) {
            if (--lpamng->tiltPreset >= 3) {
                lpamng->tiltPreset = 2;
            }
        set_rot:
            lpamng->tiltFrames = 30;
            lpamng->tilt.start = (float)lpamng->rotation[0];
            lpamng->tilt.target = func_00260D50();
        }
    }
    w = lpamng;
    if (w->tiltFrames > 0) {
        if (--w->tiltFrames == 0) {
            w->labelLayoutDirty = 1;
            w->rotation[0] = (int)w->tilt.target;
        } else {
            int angle = ((30 - w->tiltFrames) * 0x4000) / 30;
            float v = eff_sin_t[((u32)angle >> 4) & 0xFFF];
            v = (w->tilt.target - w->tilt.start) * v + w->tilt.start;
            w->rotation[0] = (int)v;
        }
    }
}

void func_00260F60(void)
{
    AbmGridPoint *cursor = &lpamng->points[7];
    ABM_QUAD(lpamng->position) = ABM_QUAD(cursor);
}

float sceVu0InnerProduct(float *, float *);

WorkEnt *AbmapFindNodeInDirection(AbmGridPoint *pt, float *dir, EntFilterFn cb)
{
    float v[4];
    WorkEnt *best = 0;
    WorkEnt *e = lpamng->ents;
    WorkEnt *end = &lpamng->ents[lpamng->count];
    float best_score;

    v[2] = 0.0f;
    v[3] = 1.0f;
    best_score = v[2];
    for (; e < end; e++) {
        float dot;
        float dist;
        float score;

        if (e->parameterId == 0xFFFF) {
            continue;
        }
        if (cb != 0 && cb(e) == 0) {
            continue;
        }
        {
            float px = pt->x;
            float py = pt->y;
            v[0] = (float)e->x - px;
            v[1] = (float)e->y - py;
        }
        dot = sceVu0InnerProduct(v, dir);
        if (dot > 0.5f) {
            __asm__ volatile("lqc2     $vf10, 0(%1)\n"
                             "vmul.xyz $vf10, $vf10, $vf10\n"
                             "vaddx.y  $vf10, $vf10, $vf10x\n"
                             "vaddy.z  $vf10, $vf10, $vf10y\n"
                             "vsqrt    Q, $vf10z\n"
                             "vwaitq\n"
                             "vaddq.x  $vf10, $vf0, Q\n"
                             "qmfc2.ni %0, $vf10"
                             : "=r"(dist) : "r"(v));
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

WorkEnt *AbmapFindNearestNode(float *out_dist, AbmGridPoint *pt, EntFilterFn cb)
{
    float v[4];
    WorkEnt *best = 0;
    WorkEnt *e = lpamng->ents;
    WorkEnt *end = &lpamng->ents[lpamng->count];
    float best_dist = 1000000000.0f;

    v[3] = 1.0f;
    v[2] = 0.0f;
    for (; e < end; e++) {
        float dist;

        if (e->parameterId == 0xFFFF) {
            continue;
        }
        if (cb != 0 && cb(e) == 0) {
            continue;
        }
        v[0] = (float)e->x - pt->x;
        v[1] = (float)e->y - pt->y;
        {
            __asm__ volatile("lqc2     $vf10, 0(%1)\n"
                             "vmul.xyz $vf10, $vf10, $vf10\n"
                             "vaddx.y  $vf10, $vf10, $vf10x\n"
                             "vaddy.z  $vf10, $vf10, $vf10y\n"
                             "vsqrt    Q, $vf10z\n"
                             "vwaitq\n"
                             "vaddq.x  $vf10, $vf0, Q\n"
                             "qmfc2.ni %0, $vf10"
                             : "=r"(dist) : "r"(v));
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
    AbmGridPoint *p = &lpamng->points[7];
    WorkEnt *e = &lpamng->ents[lpamng->moveTarget];

    v0[0] = e->x;
    v0[1] = e->y;
    v0[2] = 0.0f;
    v0[3] = 1.0f;
    lpamng->moveProgress += lpamng->moveStep;
    if (lpamng->moveProgress >= 1.0f) {
        p->x = v0[0];
        p->y = v0[1];
        func_00260F60();
        lpamng->active.update = lpamng->resume.update;
        p->radius = lpamng->targetRadius;
        lpamng->resume.update = 0;
    } else {
        sceVu0InterVectorXYZ(v1, v0, lpamng->moveStart, lpamng->moveProgress);
        p->x = v1[0];
        p->y = v1[1];
        p->radius = (lpamng->targetRadius - lpamng->startRadius) * lpamng->moveProgress + lpamng->startRadius;
        func_00260F60();
    }
}

void AbmapInitHoming(int id, float step)
{
    GlobalWork *w;
    float v;

    ABM_QUAD(lpamng->moveStart) = ABM_QUAD(&lpamng->points[7]);
    lpamng->moveStep = step;
    lpamng->startRadius = lpamng->points[7].radius;
    lpamng->moveProgress = 0.0f;
    v = AbmapNodeRadius(id);
    w = lpamng;
    w->moveTarget = id;
    w->points[7].nodeIndex = id;
    w->targetRadius = v;
}

void AbmapTransitionToHoming(int id, float f)
{
    GlobalWork *w;

    AbmapInitHoming(id, f);
    w = lpamng;
    if (w->resume.update == 0) {
        w->resume.update = w->active.update;
        w->active.update = AbmapState_HomeOnNode;
    }
}

void func_00261478(void)
{
    if (D_006A3610.slotIndex == 0) {
        lpamng->active.update = lpamng->resume.update;
        lpamng->active.draw = lpamng->resume.draw;
        lpamng->resume.update = 0;
        lpamng->resume.draw = 0;
    }
}

void func_002614B8(void)
{
    func_00257288(0);
    AbmapRunPart(&D_006A3610);
}

void AbmapShowNodeMessage(int ch, int idx) __attribute__((register_precision(s3, 128)));
void AbmapShowNodeMessage(int ch, int idx)
{
    u8 *out;
    u8 *pos;
    AbmNodeParam *ent = func_00256F08(lpamng->ents[idx].parameterId, &out);
    u16 f = ent->flags;

    lpamng->notice.framesLeft = 0x78;
    lpamng->notice.secondText = 0;
    lpamng->notice.firstText = 0;
    lpamng->notice.amount = ent->amount;
    lpamng->notice.text = func_00256FA0(0x21);
    lpamng->notice.firstText = TOGetSaveChrName(ch);
    lpamng->notice.kind = 0;
    if (f & 1) {
        lpamng->notice.secondText = func_00257010(7);
    } else if (f & 2) {
        lpamng->notice.secondText = func_00257010(8);
    } else if (f & 4) {
        lpamng->notice.secondText = func_00257010(9);
    } else if (f & 8) {
        lpamng->notice.secondText = func_00257010(10);
    } else if (f & 0x10) {
        lpamng->notice.secondText = func_00257010(11);
    } else if (f & 0x20) {
        lpamng->notice.secondText = func_00257010(12);
    } else if (f & 0x40) {
        lpamng->notice.secondText = func_00257010(13);
    } else if (f & 0x80) {
        lpamng->notice.secondText = func_00257010(14);
    } else if (f & 0x100) {
        lpamng->notice.secondText = func_00257010(0);
        lpamng->notice.amount *= 50;
    } else if (f & 0x200) {
        lpamng->notice.secondText = func_00257010(1);
        lpamng->notice.amount *= 5;
    } else if (ent->commandId != 0) {
        PlayerCommandData *cmd = MsGetRomPlyCommand(ent->commandId, &pos);
        lpamng->notice.text = func_00256FA0(0x20);
        lpamng->notice.secondText = func_00256F58(pos, cmd->action.name.parts);
        lpamng->notice.kind = 1;
    }
}

void AbmapShowNodeMessage(int ch, int idx);
void AbmapState_Warping(void);
void func_00259678(void);

void AbmapGetNodePanel(int ch, int idx)
{
    WorkEnt *e = &lpamng->ents[idx];
    SaveMenu *menu = MsGetSaveMenu();

    pppCreateHeap(&D_006A3690->main, (HBlk *)0x1E81000, 0x7D000);
    if (((menu->options.flags >> 14) & 3) != 2) {
        func_002560D0(&D_006A3610, 0, e->x, e->y, 0.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f);
    } else {
        func_002560D0(&D_006A3610, 4, e->x, e->y, 0.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f);
    }
    e->flags |= 1 << ch;
    func_00258780();
    func_00264578();
    AbmapShowNodeMessage(ch, idx);
    if (lpamng->resume.draw == 0) {
        lpamng->resume.draw = lpamng->active.draw;
        lpamng->active.draw = func_002614B8;
    }
    if (lpamng->resume.update == 0) {
        lpamng->resume.update = lpamng->active.update;
        lpamng->active.update = func_00261478;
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
        if (D_006A3610.slotIndex == 0) {
            s32 off = lpamng->movingPlayer * sizeof(AbmGridPoint) + offsetof(GlobalWork, points);
            ((AbmGridPoint *)((u8 *)lpamng + off))->radius = 0.0f;
            lpamng->transition.move.phase = ABM_MOVE_TRAVEL;
            lpamng->pulseScale = 0;
        }
        break;
    case ABM_MOVE_TRAVEL: {
        WorkEnt *e = &lpamng->ents[lpamng->moveTarget];

        v0[0] = e->x;
        v0[1] = e->y;
        v0[2] = 0.0f;
        v0[3] = 1.0f;
        lpamng->moveProgress += 1.0f / 12.0f;
        if (lpamng->moveProgress >= 1.0f) {
            lpamng->transition.move.phase = ABM_MOVE_FADE_IN;
            lpamng->transition.move.frame = 0;
            PLAY_SE(0x80000070);
            ABM_QUAD(lpamng->position) = ABM_QUAD(v0);
            pppCreateHeap(&D_006A3690->main, (HBlk *)0x1E81000, 0x7D000);
            func_002560D0(&D_006A3610, 1, v0[0], v0[1], 0.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f);
            {
                s32 off = lpamng->movingPlayer * sizeof(AbmGridPoint) + offsetof(GlobalWork, points);
                ((AbmGridPoint *)((u8 *)lpamng + off))->nodeIndex = lpamng->moveTarget;
            }
            func_0025A0C8(lpamng->movingPlayer);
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
        if (D_006A3610.slotIndex == 0) {
            lpamng->pulseScale = 0x80;
            lpamng->active.update = lpamng->resume.update;
            lpamng->active.draw = lpamng->resume.draw;
            lpamng->resume.update = 0;
            lpamng->resume.draw = 0;
        }
        break;
    }
}

void func_00261C08(void)
{
    u8 state = lpamng->transition.move.phase;

    if (state == ABM_MOVE_FADE_OUT || state == ABM_MOVE_FADE_IN) {
        func_002614B8();
    }
}

void AbmapStartWarp(int ch, int idx)
{
    WorkEnt *e = &lpamng->ents[lpamng->points[ch].nodeIndex];

    PLAY_SE(0x80000070);
    lpamng->transition.move.phase = ABM_MOVE_FADE_OUT;
    lpamng->transition.move.frame = 0;
    lpamng->moveStart[0] = lpamng->position[0] = e->x;
    lpamng->moveStart[1] = lpamng->position[1] = e->y;
    lpamng->moveTarget = idx;
    lpamng->moveProgress = 0.0f;
    lpamng->movingPlayer = ch;
    pppCreateHeap(&D_006A3690->main, (HBlk *)0x1E81000, 0x7D000);
    func_002560D0(&D_006A3610, 2, e->x, e->y, 0.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f);
    if (lpamng->resume.draw == 0) {
        lpamng->resume.draw = lpamng->active.draw;
        lpamng->active.draw = func_00261C08;
    }
    if (lpamng->resume.update == 0) {
        lpamng->resume.update = lpamng->active.update;
        lpamng->active.update = AbmapState_Warping;
    }
}

void AbmapShowChangeMessage(int a, int b) __attribute__((register_precision(s3, 128)));
void AbmapShowChangeMessage(int a, int b)
{
    u8 *out0, *out1;
    AbmNodeParam *p0, *p1;

    p0 = func_00256F08(lpamng->ents[b].parameterId, &out0);
    p1 = func_00256F08(a, &out1);
    lpamng->notice.framesLeft = 0x78;
    lpamng->notice.amount = 0;
    lpamng->notice.text = func_00256FA0(0x22);
    lpamng->notice.firstText = func_00256F58(out0, p0->name.parts);
    lpamng->notice.secondText = func_00256F58(out1, p1->name.parts);
    lpamng->notice.kind = 2;
}

void AbmapState_ChangingNode(void)
{
    int i;
    AbmGridPoint *p;
    float r;

    p = lpamng->points;
    r = lpamng->transition.panel.frame / 40.0f;
    r = (lpamng->targetRadius - lpamng->startRadius) * r + lpamng->startRadius;
    for (i = 0; i < 8; i++, p++) {
        if (p->radius > 0.0f && p->nodeIndex == lpamng->transition.panel.nodeIndex) {
            p->radius = r;
            AbmapPositionPlyTag(i);
        }
    }
    if (++lpamng->transition.panel.frame == 20) {
        func_00258780();
        lpamng->ents[lpamng->transition.panel.nodeIndex].parameterId = lpamng->transition.panel.parameterId;
        func_00259678();
    }
    if (D_006A3610.slotIndex == 0) {
        p = lpamng->points;
        for (i = 0; i < 8; i++, p++) {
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
    WorkEnt *e = &lpamng->ents[nodeIndex];
    SaveMenu *menu = MsGetSaveMenu();

    pppCreateHeap(&D_006A3690->main, (HBlk *)0x1E81000, 0x7D000);
    if (((menu->options.flags >> 14) & 3) != 2) {
        func_002560D0(&D_006A3610, 3, e->x, e->y, 0.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f);
    } else {
        func_002560D0(&D_006A3610, 5, e->x, e->y, 0.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f);
    }
    lpamng->startRadius = AbmapNodeRadius(nodeIndex);
    lpamng->targetRadius = func_00259698(parameterId);
    lpamng->transition.panel.frame = 0;
    lpamng->transition.panel.parameterId = parameterId;
    lpamng->transition.panel.nodeIndex = nodeIndex;
    AbmapShowChangeMessage(parameterId, nodeIndex);
    if (lpamng->resume.draw == 0) {
        lpamng->resume.draw = lpamng->active.draw;
        lpamng->active.draw = func_002614B8;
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
    ABM_QUAD(lpamng->lightColors) = D_00327790[lpamng->currentPlayer];
    lpamng->lightPositions[0].w = lpamng->lightRadius + lpamng->lightRadius;
    AbmapPulseCursor();
}

extern void func_00258C48(float *out, float *p0, float *p1, float *center, float t);

void AbmapState_MovingToTarget(void) __attribute__((register_precision(s3, 128)));
void AbmapState_MovingToTarget(void)
{
    float v0[4] __attribute__((aligned(16)));
    float v1[4] __attribute__((aligned(16)));
    float v2[4] __attribute__((aligned(16)));
    WorkEnt2 *ent2;
    AbmGridPoint *pt;

    lpamng->moveProgress += lpamng->moveStep;
    pt = &lpamng->points[lpamng->movingPlayer];
loop:
    {
        int cur = lpamng->moveNode;
        register int off __asm__("$2"); /* DEBT(REG): keep the node offset separate from the address */
        register WorkEnt *e0 __asm__("$4"); /* DEBT(REG): node address before path lookup */
        register int ex __asm__("$3"); /* DEBT(REG): x coordinate before float conversion */
        off = cur * sizeof(WorkEnt) + offsetof(GlobalWork, ents);
        e0 = (WorkEnt *)((u8 *)lpamng + off);
        __asm__("" : "+r"(e0)); /* DEBT(ORDER): compute the node address before the coordinate loads */
        ex = e0->x;
        v0[0] = ex;
        v0[1] = e0->y;
        v0[2] = 0.0f;
        v0[3] = 1.0f;
        if (lpamng->moveProgress >= 1.0f) {
            lpamng->animatingLink = 0;
            if (lpamng->moveNode == lpamng->moveTarget) {
finish:
                *(u_long128 *)pt = ABM_QUAD(v0);
                lpamng->labelLayoutDirty = 1;
                lpamng->active.update = lpamng->resume.update;
                lpamng->resume.update = 0;
                return;
            }
            lpamng->moveNode = AbmapFindNextConnectingNode(cur, lpamng->moveTarget, &ent2);
            if (lpamng->moveNode == 0xFFFF) {
                goto finish; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            lpamng->arcCenter = ent2->centerNode;
            if (!((ent2->traversedMask >> lpamng->movingPlayer) & 1)) {
                ent2->traversedMask |= (1 << lpamng->movingPlayer);
                ent2->linkFlags |= ABM_LINK_PENDING;
                lpamng->animatingLink = ent2;
            }
            {
                GlobalWork *v = lpamng;
                *(u_long128 *)v->moveStart = *(u_long128 *)pt;
                pt->nodeIndex = v->moveNode;
            }
            {
                WorkEnt *e1 = &lpamng->ents[lpamng->moveNode];
                v0[0] = e1->x;
                v0[1] = e1->y;
            }
            {
                float dist;
                __asm__ volatile("lqc2     $vf9, 0(%1)\n"
                                 "lqc2     $vf10, 0(%2)\n"
                                 "vsub.xyz $vf10, $vf10, $vf9\n"
                                 "vmul.xyz $vf10, $vf10, $vf10\n"
                                 "vaddy.x  $vf10, $vf10, $vf10y\n"
                                 "vaddz.x  $vf10, $vf10, $vf10z\n"
                                 "vsqrt    Q, $vf10x\n"
                                 "vwaitq\n"
                                 "vaddq.x  $vf10, $vf0, Q\n"
                                 "qmfc2.ni %0, $vf10"
                                 : "=r"(dist)
                                 : "r"(lpamng->moveStart), "r"(v0)
                                 : "memory");
                if (dist > 0.0f) {
                    lpamng->moveStep = 8.0f / dist;
                } else {
                    lpamng->moveStep = 8.0f / 15.0f;
                }
            }
            lpamng->moveProgress -= 1.0f;
            lpamng->startRadius = pt->radius;
            lpamng->targetRadius = AbmapNodeRadius(pt->nodeIndex);
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
    if (lpamng->arcCenter == 0xFFFF) {
        sceVu0InterVectorXYZ(v1, v0, lpamng->moveStart, lpamng->moveProgress);
        ((float *)pt)[0] = v1[0];
        ((float *)pt)[1] = v1[1];
    } else {
        WorkEnt *e2 = &lpamng->ents[lpamng->arcCenter];
        v2[0] = e2->x;
        v2[1] = e2->y;
        v2[2] = 0.0f;
        v2[3] = 1.0f;
        func_00258C48((float *)pt, lpamng->moveStart, v0, v2, lpamng->moveProgress);
    }
    pt->radius = (lpamng->targetRadius - lpamng->startRadius) * lpamng->moveProgress + lpamng->startRadius;
    lpamng->labelLayoutDirty = 1;
    AbmapResetCursorCamera();
}

void AbmapInitMovingToTarget(int a, int b)
{
    lpamng->moveProgress = 1.0f;
    lpamng->moveStep = 0.0f;
    lpamng->moveOrigin = lpamng->moveNode = lpamng->points[a].nodeIndex;
    lpamng->moveTarget = b;
    lpamng->movingPlayer = a;
    if (lpamng->resume.update == 0) {
        lpamng->resume.update = lpamng->active.update;
        lpamng->active.update = AbmapState_MovingToTarget;
    }
}

void func_00262740(void)
{
    GlobalWork *mng = lpamng;
    u16 target = mng->points[7].nodeIndex;
    AbmGridPoint *p;
    int i;
    float t;

    mng->moveProgress += 0.125f;
    if (mng->moveProgress >= 1.0f) {
        p = mng->points;
        for (i = 7; i >= 0; i--, p++) {
            if (p->radius > 0.0f && p->nodeIndex == target) {
                p->radius = mng->targetRadius;
            }
        }
        lpamng->labelLayoutDirty = 1;
        lpamng->active.update = lpamng->resume.update;
        lpamng->resume.update = 0;
    } else {
        __asm__ volatile("qmtc2.ni %0, $vf2\n"
                         "vsqrt    Q, $vf2x\n"
                         "vwaitq\n"
                         "vaddq.x  $vf2, $vf0, Q"
                         :
                         : "r"(mng->moveProgress)
                         : "memory");
        __asm__ volatile("qmfc2.ni %0, $vf2" : "=r"(t));
        mng = lpamng;
        t = (mng->targetRadius - mng->startRadius) * t + mng->startRadius;
        p = mng->points;
        for (i = 7; i >= 0; i--, p++) {
            if (p->radius > 0.0f && p->nodeIndex == target) {
                p->radius = t;
            }
        }
        lpamng->labelLayoutDirty = 1;
    }
}

void func_00262880(void)
{
    lpamng->startRadius = lpamng->points[7].radius;
    lpamng->moveProgress = 0.0f;
    lpamng->targetRadius = AbmapNodeRadius(lpamng->points[7].nodeIndex);
    if (lpamng->resume.update == 0) {
        lpamng->resume.update = lpamng->active.update;
        lpamng->active.update = func_00262740;
    }
}

void func_002628F0(void)
{
    lpamng->f11574 = 0;
    lpamng->active.update = func_00263DE8;
    lpamng->active.draw = AbmapSetHelpMessage;
    lpamng->f11573 = 0;
}

void func_002639B8(void);

void func_00262930(int a, int b, int c)
{
    float distance;
    WorkEnt *p;
    int idx;

    AbmapMaskNodeFlags(0xFC);
    AbmapItemApplyAt(a, b, c, 3);
    lpamng->active.update = func_002639B8;
    lpamng->active.draw = func_0025C308;
    lpamng->pulseFrame = lpamng->fadeFrame = 0;
    p = AbmapFindNearestNode(&distance, &lpamng->points[lpamng->currentPlayer], abmCalcChrMoveCurMoveCheck);
    /* DEBT(ORDER): the original computes the index before testing p for null. */
    idx = p - lpamng->ents;
    if (p != 0) {
        if (idx != lpamng->points[7].nodeIndex) {
            AbmapTransitionToHoming(idx, 0.5f);
        }
    }
    lpamng->f11573 = 1;
}

void func_002638C0(void);

void AbmapInitChoosingMoveTarget(void)
{
    u16 h0;

    h0 = lpamng->points[lpamng->currentPlayer].nodeIndex;
    lpamng->active.update = func_002638C0;
    lpamng->active.draw = func_0025C310;
    AbmapCalcMoveCosts(h0, func_001BE7B8(lpamng->currentPlayer), lpamng->currentPlayer);
    AbmapMaskNodeFlags(0xFC);
    func_00258410((u16)func_001BE7B8(lpamng->currentPlayer), 3);
    lpamng->moveCost = lpamng->pulseFrame = lpamng->fadeFrame = 0;
    AbmapTransitionToHoming(h0, 0.25f);
    lpamng->f11573 = 1;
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

void func_00262C40(int i, int a, int b, int c, int d) {
    AbmMenuWindow *w = D_006A391C->windows + i;

    a += 0x20;
    c = (c << 4) + 0x20;
    d *= 0x14;
    w->update = AbmapRectTweenIn;
    w->target.x = a;
    w->target.y = b;
    w->target.width = c;
    w->target.height = d;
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

void func_00262DC8(int slot)
{
    AbmMenuWindow *chr = &D_006A391C->windows[slot];

    chr->update = AbmapRectTweenOut;
    chr->target.x = chr->bounds.x;
    chr->target.y = chr->bounds.y;
    chr->target.width = chr->bounds.width;
    chr->target.height = chr->bounds.height;
    chr->resizeFrame = 0;
}

void func_00262E10(int slot)
{
    AbmMenuWindow *chr = &D_006A391C->windows[slot];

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
        func_0025AFA0(8);
        func_00262C40(8, 10, 0x174, 0xC, 1);
        func_00262930(lpamng->currentPlayer, lpamng->points[lpamng->currentPlayer].nodeIndex, sub->arg.itemId);
    } else {
        AbmapEnterCommandMenu();
    }
}

void AbmapPadCommandHandler(AbmMenuWindow *chr, AbmMenuEntry *sub, int sel, int ok)
{
    if (ok != 0) {
        if (sel == 0) {
            PLAY_SE(0x80000051);
            AbmapInitChoosingMoveTarget();
            func_0025AFA0(7);
            if (D_006A3600 != 0) {
                func_00262C40(7, 10, 0x174, 4, 1);
            } else {
                func_00262C40(7, 10, 0x174, 2, 1);
            }
        } else if (sel == 1) {
            PLAY_SE(0x80000001);
            AbmapEnterItemMenu();
        }
    } else {
        func_002628F0();
    }
}

int AbmapReadCursorStick(float *out) __attribute__((register_precision(s3, 128)));
int AbmapReadCursorStick(float *out)
{
    s8 x, y;
    int dx = 0;
    int dy = 0;

    out[0] = out[1] = 0.0f;
    x = (u32)TOMenuGetControlPadAnalogHist(0, 0, 2, -1) + 0x80;
    y = (u32)TOMenuGetControlPadAnalogHist(0, 0, 3, -1) + 0x80;

    if (x >= -63 && x <= 63 && y <= 63 && y >= -63) {
        if (lpamng->input.held & 0x8000) {
            out[0] = -1.0f;
            dx = 1;
        } else if (lpamng->input.held & 0x2000) {
            out[0] = 1.0f;
            dx = 1;
        }
        if (lpamng->input.held & 0x1000) {
            out[1] = -1.0f;
            dy = 1;
        } else if (lpamng->input.held & 0x4000) {
            out[1] = 1.0f;
            dy = 1;
        }
        if ((dx | dy) == 0) {
            lpamng->f1157A = 0;
        } else if (dx != dy) {
            if (++lpamng->f1157A < 2) {
                out[0] = out[1] = 0.0f;
            } else {
                lpamng->f1157A = 2;
            }
        }
        out[2] = 0.0f;
        out[3] = 1.0f;
        return 0;
    }

    if (x * x + y * y > 14400) {
        lpamng->f11594 = (double)lpamng->f11594 + 0.1;
        if ((double)lpamng->f11594 > 2.0) {
            lpamng->f11594 = 2.0f;
        }
    } else {
        lpamng->f11594 = (double)lpamng->f11594 - 0.1;
        if ((double)lpamng->f11594 < 1.0) {
            lpamng->f11594 = 1.0f;
        }
    }

    if (x > 64) {
        x -= 64;
    } else if (x < -64) {
        x += 64;
    } else {
        x = 0;
    }

    if (y > 64) {
        y -= 64;
    } else if (y < -64) {
        y += 64;
    } else {
        y = 0;
    }

    out[0] = (float)x * 0.125f * lpamng->f11594;
    out[1] = (float)y * 0.125f * lpamng->f11594;
    return 1;
}

void AbmapFreeCursorStep(EntFilterFn cb) __attribute__((register_precision(s3, 128)));
void AbmapFreeCursorStep(EntFilterFn cb)
{
    float vec[4];
    float dist;
    AbmGridPoint *pt = &lpamng->points[7];
    WorkEnt *p;

    if (lpamng->resume.update != 0) {
        return;
    }
    if (lpamng->f11594 < 0.0f) {
        lpamng->f11594 = 1.0f;
    }
    if (AbmapReadCursorStick(vec) == 0) {
        if (lpamng->f1157D != 0) {
            lpamng->f1157D = 0;
            p = AbmapFindNearestNode(&dist, pt, cb);
            if (p != 0) {
                PLAY_SE(0x80000001);
                AbmapTransitionToHoming(p - lpamng->ents, 0.5f);
            }
        } else if (vec[0] != 0.0f || vec[1] != 0.0f) {
            p = AbmapFindNodeInDirection(pt, vec, cb);
            if (p != 0) {
                PLAY_SE(0x80000001);
                AbmapTransitionToHoming(p - lpamng->ents, 0.25f);
            }
        }
    } else {
        lpamng->f1157D = 1;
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
        func_00260F60();
        p = AbmapFindNearestNode(&dist, pt, cb);
        if (dist <= pt->radius) {
            float target;

            pt->nodeIndex = p - lpamng->ents;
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

void func_00264578(void);
void AbmapMarkEmptyMenus(void);

void AbmapTryChangePlayer(void)
{
    if (lpamng->resume.update != 0) {
        return;
    }
    if (lpamng->input.repeat & 4) {
        func_002429F0();
        lpamng->portraitSlideMode = 1;
    changed:
        lpamng->portraitSlideStep = 0;
        lpamng->previousPlayer = lpamng->currentPlayer;
        lpamng->currentPlayer = TkMenuGetCurrentPlayer();
        if (lpamng->previousPlayer == lpamng->currentPlayer) {
            lpamng->portraitSlideMode = 0;
        } else {
            PLAY_SE(0x80000004);
        }
        AbmapTransitionToHoming(lpamng->points[lpamng->currentPlayer].nodeIndex, 0.25f);
        func_00264578();
        AbmapMarkEmptyMenus();
    } else if (lpamng->input.repeat & 8) {
        lpamng->portraitSlideMode = 2;
        func_00242980();
        goto changed; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    AbmapResetCursorCamera();
}

int func_001BE7D8(int ch, int b);

void AbmapPadActivateHandler(AbmMenuWindow *chr, AbmMenuEntry *sub, int sel, int ok)
{
    func_002628F0();
    if (sel == 0) {
        PLAY_SE(0x80000052);
        func_001BE7D8(lpamng->currentPlayer, lpamng->moveCost);
    } else if (sel == 1) {
        WorkEnt2 *e = lpamng->ents2;
        int n = lpamng->count2;
        AbmGridPoint *p;

        PLAY_SE(0x80000004);
        while (--n != -1) {
            if (e->linkFlags & ABM_LINK_PENDING) {
                e->traversedMask &= ~(1 << lpamng->currentPlayer);
            }
            e++;
        }
        p = &lpamng->points[lpamng->movingPlayer];
        p->nodeIndex = lpamng->moveOrigin;
        func_0025A0C8(lpamng->movingPlayer);
        AbmapPositionPlyTag(lpamng->movingPlayer);
        lpamng->labelLayoutDirty = 1;
        AbmapResetCursorCamera();
        AbmapTransitionToHoming(p->nodeIndex, 0.5f);
    }
    func_002581D8(0xF0);
    func_0025AFC0(9);
    func_00262E10(7);
    lpamng->moveCost = 0;
}

void func_00263840(void)
{
    AbmMenuWindow *chr;

    func_0025AFC0(7);
    func_0025AFA0(9);
    chr = func_0025B010(0xB, AbmapPadActivateHandler);
    chr->selection = 0;
    chr->inputFlags |= ABM_MENU_CANCEL_SELECT_SECOND | ABM_MENU_SILENT_CONFIRM;
}

void func_00263888(void)
{
    GlobalWork *w = lpamng;

    w->active.update = func_00263840;
    w->active.draw = 0;
    w->f11573 = 0;
}

int abmCalcChrMoveCurMoveCheck(WorkEnt *p)
{
    return p->selectionFlags & 1;
}

void AbmapInitMovingToTarget(int, int);
void AbmapEnterCommandMenu(void);
void func_00262DC8(int);

void func_002638C0(void)
{
    GlobalWork *w;
    u16 f;

    AbmapFreeCursorStep(abmCalcChrMoveCurMoveCheck);
    w = lpamng;
    if (w->f1157D != 0 || w->resume.update != 0) {
        return;
    }
    w->moveCost = (w->ents[w->points[7].nodeIndex].quarterCost + 3) >> 2;
    f = w->input.pressed;
    if (f & 0x20) {
        func_002581D8(0xF8);
        func_00263888();
        AbmapInitMovingToTarget(lpamng->currentPlayer, lpamng->points[7].nodeIndex);
    } else if (f & 0x40) {
        func_002581D8(0xF0);
        PLAY_SE(0x80000004);
        lpamng->f11573 = 0;
        lpamng->moveCost = 0;
        AbmapEnterCommandMenu();
        func_00262DC8(7);
    }
}

void AbmapTryUseItem(int ch, int idx, int item);

void func_002639B8(void)
{
    AbmapFreeCursorStep(abmCalcChrMoveCurMoveCheck);
    if (lpamng->f1157D != 0 || lpamng->resume.update != 0 || D_006A391C->windows[8].update != 0) {
        return;
    }
    if (lpamng->input.pressed & 0x20) {
        AbmMenuEntry *sub = func_0025AFE0(8);
        AbmMenuWindow *chr = &D_006A391C->windows[8];
        u32 arg = sub->arg.word;

        func_0025AFC0(8);
        func_00262E10(8);
        func_002628F0();
        AbmapTryUseItem(lpamng->currentPlayer, lpamng->points[7].nodeIndex, (u16)arg);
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
        AbmapMaskNodeFlags(0xFC);
    } else if (lpamng->input.pressed & 0x40) {
        AbmapEnterItemMenu();
        func_00262DC8(8);
        AbmapMaskNodeFlags(0xFC);
        PLAY_SE(0x80000004);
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
    AbmMenuWindow *chr = &D_006A391C->windows[slot];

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
    AbmMenuWindow *chr = &D_006A391C->windows[slot];

    if (chr->visible == 0 || chr->update != 0) {
        chr->collapseFrame = 0;
        chr->update = AbmapPadSlideInStep;
    }
}

void func_00263C98(void) {
    AbmapState_HomeOnNode();
    if (lpamng->moveProgress >= 1.0f) {
        AbmapEnterCommandMenu();
    }
}

void AbmapSelectNode(int id, float f)
{
    if (id == lpamng->points[7].nodeIndex) {
        AbmapEnterCommandMenu();
        return;
    }
    AbmapInitHoming(id, f);
    if (lpamng->resume.update == 0) {
        lpamng->resume.update = lpamng->active.update;
        lpamng->active.update = func_00263C98;
    }
}

void AbmapPadQuitHandler(AbmMenuWindow *chr, AbmMenuEntry *sub, int sel, int ok)
{
    func_0025AFC0(10);
    if (ok == 0 || sel != 0) {
        PLAY_SE(0x80000004);
        AbmapPadStartSlideIn(6);
        return;
    }
    func_00258780();
    TOMenuTermAbilityMap2();
    D_00327910 = 0;
}

void func_00263DE8(void)
{
    u16 pad;

    AbmapFreeCursorStep(0);
    if (lpamng->f1157D != 0 || lpamng->resume.update != 0) {
        return;
    }
    AbmapTryChangePlayer();
    if (lpamng->resume.update != 0) {
        return;
    }
    if (lpamng->f11574 == 0) {
        lpamng->f11574 = 1;
        AbmapPadStartSlideIn(6);
    }
    pad = lpamng->input.pressed;
    if (pad & 0x20) {
        PLAY_SE(0x80000001);
        lpamng->notice.framesLeft = 0;
        AbmapPadStartSlideOut(6);
        AbmapPadStartSlideOut(1);
        AbmapPadStartSlideOut(2);
        AbmapPadStartSlideOut(3);
        AbmapPadStartSlideOut(4);
        AbmapPadStartSlideOut(5);
        lpamng->f11578 = 0;
        AbmapSelectNode(lpamng->points[lpamng->currentPlayer].nodeIndex, 0.25f);
        return;
    }
    if (pad & 0x40) {
        AbmMenuWindow *w;
        PLAY_SE(0x80000001);
        AbmapPadStartSlideOut(6);
        AbmapPadStartSlideOut(1);
        AbmapPadStartSlideOut(2);
        AbmapPadStartSlideOut(3);
        AbmapPadStartSlideOut(4);
        AbmapPadStartSlideOut(5);
        lpamng->f11578 = 0;
        func_0025AFA0(10);
        w = func_0025B010(11, AbmapPadQuitHandler);
        w->selection = 0;
        w->inputFlags |= ABM_MENU_CANCEL_SELECT_SECOND | ABM_MENU_SILENT_CONFIRM;
        return;
    }
    if (D_006A391C->windows[6].update != 0 ||
        D_006A391C->windows[1].update != 0 ||
        D_006A391C->windows[3].update != 0 ||
        D_006A391C->windows[2].update != 0 ||
        D_006A391C->windows[4].update != 0 ||
        D_006A391C->windows[5].update != 0) {
        return;
    }
    if (!(pad & 0x10)) {
        return;
    }
    PLAY_SE(0x80000001);
    lpamng->f11578++;
    if (lpamng->f11578 >= 6) {
        lpamng->f11578 = 0;
    }
    switch (lpamng->f11578) {
    case 0:
        AbmapPadStartSlideOut(5);
        AbmapPadStartSlideIn(6);
        break;
    case 1:
        func_0025AFC0(6);
        AbmapPadStartSlideIn(1);
        break;
    case 2:
        AbmapMarkLockedEntries(3);
        func_0025AFC0(1);
        AbmapPadStartSlideIn(3);
        break;
    case 3:
        AbmapMarkLockedEntries(2);
        func_0025AFC0(3);
        AbmapPadStartSlideIn(2);
        break;
    case 4:
        AbmapMarkLockedEntries(4);
        func_0025AFC0(2);
        AbmapPadStartSlideIn(4);
        break;
    case 5:
        AbmapMarkLockedEntries(5);
        func_0025AFC0(4);
        AbmapPadStartSlideIn(5);
        break;
    }
}

void func_00264108(void)
{
    if (lpamng->active.update != 0) {
        lpamng->active.update();
    }
}

void AbmapMarkEmptyMenus(void) __attribute__((register_precision(s3, 128)));
void AbmapMarkEmptyMenus(void)
{
    int i;
    AbmMenuWindow *w = &D_006A391C->windows[7];
    AbmMenuEntry *sub = w->entries;

    for (i = 0; i < w->entryCount; i++, sub++) {
        sub->disabled = 0;
        switch (i) {
        case 0:
            if (func_001BE7B8(lpamng->currentPlayer) == 0) {
                sub->disabled = 1;
            }
            break;
        case 1:
            func_0024CB58(3);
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
    chr = func_0025B010(7, AbmapPadCommandHandler);
    chr->inputFlags |= ABM_MENU_SILENT_CONFIRM;
}

#ifndef ATTR_REG_PREC_S3
#define ATTR_REG_PREC_S3 __attribute__((register_precision(s3, 128)))
#endif
void ATTR_REG_PREC_S3 AbmapEnterItemMenu(void) {
    AbmMenuWindow *w = &D_006A391C->windows[8];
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
    func_0025B010(8, AbmapPadItemHandler);
}

#ifndef ATTR_REG_PREC_S3
#define ATTR_REG_PREC_S3 __attribute__((register_precision(s3, 128)))
#endif
void ATTR_REG_PREC_S3 AbmapFillUseItemMenu(int slot, int filter)
{
    u8 *pos;
    int count;
    int i;
    union { u32 w; u16 id; } packed;

    func_0024CB58(filter);
    count = TOAmapGetItemListMax_thunk();
    for (i = 0; i < count; i++) {
        int item = TOAmapGetItemType(i);

        if (func_001BFE30(item) > 0 && MsGetRomItem(item, &pos)->sphereIndex != 0xFF) {
            packed.id = item;
            func_0025B050(slot, 0, packed.w);
        }
    }
}

void AbmapRefreshItems(void)
{
    D_006A391C->windows[8].entryCount = 0;
    AbmapFillUseItemMenu(8, 3);
}

#ifndef ATTR_REG_PREC_S3
#define ATTR_REG_PREC_S3 __attribute__((register_precision(s3, 128)))
#endif
void ATTR_REG_PREC_S3 AbmapFillCommandMenu(int slot, int group)
{
    u8 *pos;
    int i;
    int count = MsMenuStatusNumSize();

    for (i = 0; i < count; i++) {
        MenuCommandEntry *entry = MsMenuStatusNum(i, 0);
        if (entry->group == group) {
            u16 id;
            MsGetRomPlyCommand(entry->id, &pos);
            id = entry->id;
            func_0025B050(slot, (int)id, id - 0x3000);
        }
    }
}

void AbmapMarkLockedEntries(int slot)
{
    AbmMenuWindow *w = &D_006A391C->windows[slot];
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

void func_00264578(void)
{
    AbmapMarkLockedEntries(3);
    AbmapMarkLockedEntries(2);
    AbmapMarkLockedEntries(4);
    AbmapMarkLockedEntries(5);
}

void AbmapPadEntryDrawHelp_e(AbmMenuWindow *menu, AbmMenuEntry *entry, int index, int x, int y)
{
    x += 0xE;
    if (entry->disabled != 0) {
        func_00257490(entry->label.text, x, y, 1);
    } else {
        func_00257108(entry->label.text, x, y);
    }
}

void func_002645D8(AbmMenuWindow *menu, AbmMenuEntry *entry, int index)
{
    func_00257288(func_00256FD8(entry->arg.word));
}

void AbmapPadEntryDrawItem(AbmMenuWindow *menu, AbmMenuEntry *entry, s32 index, s32 x, s32 y) {
    s32 count;
    u16 item;

    item = entry->arg.itemId;
    count = func_001BFE30(item);
    if (entry->disabled != 0) {
        func_002576B8(item, x, y, 1);
        func_00257810(count, (x + (s16)menu->bounds.width) - 0x11, y, 1);
        return;
    }
    func_002576B8(item, x, y, 0);
    func_00257810(count, (x + (s16)menu->bounds.width) - 0x11, y, 0);
}

void func_002646E0(AbmMenuWindow *menu, AbmMenuEntry *entry, int index, int x, int y)
{
    if (entry->disabled != 0) {
        func_00257490(entry->label.text, x, y, 1);
    } else {
        func_00257108(entry->label.text, x, y);
    }
}

void func_00264708(AbmMenuWindow *menu, AbmMenuEntry *entry, int index)
{
    u8 *arg;
    AbmSphereParam *tbl = func_00257E18(entry->arg.itemId, &arg);

    if (tbl != 0) {
        func_00257288(func_00256F58(arg, tbl->name.parts));
    }
}

void func_00264748(AbmMenuWindow *menu, AbmMenuEntry *entry, int index, int x, int y)
{
    func_002571B8(entry->label.text, x + 4, y - 4, 0, 0x80, 0x80, 0x80, lpamng->f11569);
}

#ifndef ATTR_REG_PREC_S3
#define ATTR_REG_PREC_S3 __attribute__((register_precision(s3, 128)))
#endif
void ATTR_REG_PREC_S3 AbmapPadEntryDrawStat(AbmMenuWindow *menu, AbmMenuEntry *entry, s32 index, s32 x, s32 rowY) {
    PartySlot *player;
    s32 y;
    s32 value;
    u32 stat;

    player = MsGetSavePlayerPtr(lpamng->currentPlayer);
    y = rowY - 4;
    func_00257108(entry->label.text, x, y);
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
    if ((FFXGetLang() == 0) && (func_001BD360() == 0)) {
        func_00257810(value, x + 0x80, y, 0);
        return;
    }
    func_00257810(value, x + 0xA0, y, 0);
}

void func_002648C0(AbmMenuWindow *menu, AbmMenuEntry *entry, int index, int x, int y)
{
    if (entry->disabled == 0) {
        func_00257720(entry->label.commandId, x - 0x1C, y - 4, 0);
    }
}

void func_002648E8(AbmMenuWindow *menu, AbmMenuEntry *entry, int index, int x, int y)
{
    if (entry->disabled == 0) {
        x -= 0x1C;
        if ((index & 3) == 3) {
            x -= 0x14;
            func_00257720(entry->label.commandId, x, y - 4, 0);
        } else {
            func_00257720(entry->label.commandId, x, y - 4, 0);
        }
    }
}

void func_00264938(AbmMenuWindow *menu, AbmMenuEntry *entry, int index, int x, int y)
{
    if (entry->disabled == 0) {
        x -= 0x1C;
        if ((index & 3) >= 2) {
            x += 0x10;
            func_00257720(entry->label.commandId, x, y - 4, 0);
        } else {
            func_00257720(entry->label.commandId, x, y - 4, 0);
        }
    }
}

void sceVu0ViewScreenMatrix(void *a, float f0, float f1, float f2, float f3, float f4, float f5, float f6, float f7, float f8);

void InitLpamng(void)
{
    func_0025AEB0((AbmMenuState *)0x1E6A998);
    lpamng = (GlobalWork *)0x1E6D0A0;
    func_00256408((void *)0x1E6D0A0, 0, 0x4BD8);
    sceVu0ViewScreenMatrix(lpamng->m11390, 512.0f, 1.0f, 1.0833334f, 2048.0f, 2048.0f, 1.0f, 16777215.0f, 1.0f, 65536.0f);
    sceVu0ViewScreenMatrix(lpamng->m11450, 512.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 16777215.0f, 1.0f, 65536.0f);
    sceVu0UnitMatrix(lpamng->transform.matrix);
    lpamng->position[3] = 1.0f;
    ABM_QUAD(lpamng->previousPosition) = ABM_QUAD(lpamng->position);
    lpamng->scale[0] = lpamng->scale[1] = lpamng->scale[2] = lpamng->scale[3] = 1.0f;
    func_002628F0();
    lpamng->pulseScale = 0x80;
    lpamng->currentPlayer = func_0024ACF8();
    lpamng->input.previous = 0xFFFF;
    lpamng->f1156A = lpamng->f1156B = 1;
}

extern void AbmapLoadOef(void);
extern void LoadAbmap(void);
extern void LoadSaveAbmap(void);
extern void func_00260F60(void);
extern void func_00259678(void);
extern void func_00256478(void);
extern void AbmapResetCursorCamera(void);

void eiAbmStart(void) __attribute__((register_precision(s3, 128)));
void eiAbmStart(void)
{
    int lang;
    int i;

    D_00327910 = 0;
    lang = FFXGetLang();
    if (lang >= 0) {
        if (lang < 2) {
            D_006A3600 = 0;
        } else if (lang < 7) {
            D_006A3600 = 1;
        }
    }
    InitLpamng();
    AbmapLoadOef();
    LoadAbmap();
    TOMenuTransFacePlyTex();
    lpamng->joinedMask = 0;
    for (i = 0; i < 7; i++) {
        int joined = MsGetSavePlyJoined(i);
        if (joined == 1) {
            lpamng->joinedMask |= joined << i;
            AbmapInitPlyTag(i, 0, 2.0f, 0x80404040, 0x80404040, 0x80808080);
        }
    }
    LoadSaveAbmap();
    for (i = 0; i < 7; i++) {
        u8 *p = (u8 *)lpamng;
        p += i * sizeof(AbmGridPoint);
        if (((AbmGridPoint *)(p + offsetof(GlobalWork, points)))->radius > 0.0f) {
            func_0025A0C8(i);
            AbmapPositionPlyTag(i);
        }
    }
    lpamng->labelLayoutDirty = 1;
    AbmapInitPlyTag(7, lpamng->points[lpamng->currentPlayer].nodeIndex, 2.0f, 0x80808080, 0x80808080, 0x80FFFFFF);
    func_00260F60();
    func_00259678();
    func_00256478();
    AbmapResetCursorCamera();
    pppInitEnv(D_006A3690, &D_00327970, (void *)0x1E81000, 0x7D000);
    func_0025AEF0(0, 0x12, 0, 0x1E, 1, 1, 0, 0, AbmapPadEntryDrawHelp_e, func_002645D8);
    func_0025AFA0(0);
    if (D_006A3600 != 0) {
        func_0025AEF0(7, 0xA, 0x118, 4, 2, 1, 1, 2, AbmapPadEntryDrawHelp_e, func_002645D8);
    } else {
        func_0025AEF0(7, 0xA, 0x118, 2, 2, 1, 1, 2, AbmapPadEntryDrawHelp_e, func_002645D8);
    }
    func_0025B050(7, func_00256FA0(0x1F), 0x1F);
    func_0025B050(7, func_00256FA0(0x1E), 0x1E);
    func_0025AEF0(8, 0xA, 0x118, 0xC, 4, 1, 1, 0, AbmapPadEntryDrawItem, func_00264708);
    AbmapRefreshItems();
    if (D_006A3600 != 0) {
        func_0025AEF0(6, 0x1A, 0x18C, 0xC, 1, 1, 0, 0, func_00264748, 0);
    } else {
        func_0025AEF0(6, 0x1A, 0x18C, 9, 1, 1, 0, 0, func_00264748, 0);
    }
    func_0025B050(6, func_00256FA0(0x23), 0x23);
    func_0025AEF0(1, 0x1A, 0x13C, 0x1D, 5, 2, 0, 0x20, AbmapPadEntryDrawStat, 0);
    func_0025B050(1, func_00257010(0), 0);
    func_0025B050(1, func_00257010(1), 1);
    func_0025B050(1, func_00257010(7), 2);
    func_0025B050(1, func_00257010(0xB), 3);
    func_0025B050(1, func_00257010(8), 4);
    func_0025B050(1, func_00257010(0xC), 5);
    func_0025B050(1, func_00257010(9), 6);
    func_0025B050(1, func_00257010(0xD), 7);
    func_0025B050(1, func_00257010(0xA), 8);
    func_0025B050(1, func_00257010(0xE), 9);
    if (FFXGetLang() == 0) {
        func_0025AEF0(3, 0x1A, 0x100, 0x1D, 8, 3, 0, 0x20, func_002648C0, 0);
    } else {
        func_0025AEF0(3, 0x1A, 0x100, 0x1D, 8, 3, 0, 0x20, func_002648C0, 0);
    }
    AbmapFillCommandMenu(3, 0x40);
    if (FFXGetLang() == 0) {
        if (FFXGetLang() == 0 && func_001BD360() == 0) {
            func_0025AEF0(2, 0x1A, 0x128, 0x1D, 6, 4, 0, 0x20, func_002648E8, 0);
        } else if (FFXGetLang() == 0) {
            func_0025AEF0(2, 0x1A, 0x100, 0x1D, 8, 3, 0, 0x20, func_002648C0, 0);
        } else {
            func_0025AEF0(2, 0x1A, 0x128, 0x1D, 6, 4, 0, 0x20, func_00264938, 0);
        }
    } else {
        func_0025AEF0(2, 0x1A, 0x100, 0x1D, 8, 3, 0, 0x20, func_002648C0, 0);
    }
    AbmapFillCommandMenu(2, 0x41);
    func_0025AEF0(4, 0x1A, 0x128, 0x1D, 6, 4, 0, 0x20, func_002648C0, 0);
    AbmapFillCommandMenu(4, 0x45);
    func_0025AEF0(5, 0x1A, 0x13C, 0x1D, 5, 4, 0, 0x20, func_002648C0, 0);
    AbmapFillCommandMenu(5, 0x44);
    if (D_006A3600 != 0) {
        func_0025AEF0(9, 0x1E, 0x118, 0xD, 1, 1, 0, 4, func_002646E0, 0);
    } else {
        func_0025AEF0(9, 0x1E, 0x118, 8, 1, 1, 0, 4, func_002646E0, 0);
    }
    func_0025B050(9, func_00256FA0(0x2B), 0x2B);
    if (FFXGetLang() == 0 && func_001BD360() == 0) {
        func_0025AEF0(0xA, 0x1E, 0x118, 0xA, 1, 1, 0, 2, func_002646E0, 0);
    } else if (D_006A3600 != 0) {
        func_0025AEF0(0xA, 0x1E, 0x118, 0xB, 1, 1, 0, 2, func_002646E0, 0);
    } else {
        func_0025AEF0(0xA, 0x1E, 0x118, 7, 1, 1, 0, 2, func_002646E0, 0);
    }
    func_0025B050(0xA, func_00256FA0(0x2E), 0x2E);
    if (D_006A3600 != 0) {
        func_0025AEF0(0xB, 0xA, 0x154, 2, 2, 1, 1, 0, AbmapPadEntryDrawHelp_e, 0);
    } else {
        func_0025AEF0(0xB, 0xA, 0x154, 2, 2, 1, 1, 0, AbmapPadEntryDrawHelp_e, 0);
    }
    func_0025B050(0xB, func_00256FA0(0x2C), 0x2C);
    func_0025B050(0xB, func_00256FA0(0x2D), 0x2D);
}

void func_002653D8(void) {
}

extern void AbmapCtrlTilt(void);
extern void AbmapPadCtrl(void);
extern void AbmapPulseCursor(void);
extern void AbmapSpreadPlyTags(void);

void eiAbmCalc(void) __attribute__((register_precision(s3, 128)));
void eiAbmCalc(void)
{
    Vec4 v0;
    Vec4 v1;

    D_00327910 = 1;
    ABM_QUAD(lpamng->previousPosition) = ABM_QUAD(lpamng->position);
    if (lpamng->f11568 == 0) {
        func_0025AFA0(6);
    }
    if (lpamng->f11568 < 0x15) {
        GlobalWork *p = lpamng;
        s32 t = p->f11568;
        if (t <= 0) {
            p->f11598 = 0.0f;
        } else if (t < 0xF) {
            p->f11598 = (float)t / 15.0f;
        } else {
            p->f11598 = 1.0f;
        }
        p = lpamng;
        {
            float f = p->f11598;
            p->f115A0 = f;
            p->f1159C = f;
        }
        t = p->f11568 - 10;
        if (t <= 0) {
            p->f115A4 = 0.0f;
            p->f11569 = 0;
        } else if (t < 10) {
            float f = (float)t / 10.0f;
            p->f115A4 = f;
            p->f11569 = (u8)(s32)(f * 128.0f);
        } else {
            p->f11569 = 0x80;
            p->f115A4 = 1.0f;
        }
        lpamng->f11568++;
    } else {
        AbmapReadPad(0, &lpamng->input);
        if (D_006A391C->activeSlot < 0 || lpamng->zoomFrames > 0) {
            AbmapCtrlZoom();
        }
        if (D_006A391C->activeSlot < 0 || lpamng->tiltFrames > 0) {
            AbmapCtrlTilt();
        }
        if (D_006A391C->activeSlot < 0) {
            func_00264108();
        } else {
            if (D_006A391C->activeSlot == 7) {
                AbmapTryChangePlayer();
                if (lpamng->active.update == AbmapState_HomeOnNode) {
                    lpamng->active.update();
                    goto after_25B160; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
            AbmapPadCtrl();
        }
after_25B160:
        func_0025B108();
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
        if (lpamng->windowSide != 1) {
            lpamng->windowSide = 1;
            if (lpamng->f1156A == 0) {
                lpamng->windowSliding = 1;
            }
        }
    } else if (lpamng->gridMaxX - 128.0f - v1.x < v0.x) {
        if (lpamng->windowSide != 0) {
            lpamng->windowSide = 0;
            if (lpamng->f1156A == 0) {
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
    sceVu0CopyMatrix(lpamng->m11410, lpamng->transform.matrix);
    sceVu0MulMatrix(lpamng->m11490, lpamng->m11450, lpamng->m11410);
    {
        u8 *m = lpamng->transform.matrix;
        float *s = &lpamng->scale[0];
        __asm__ volatile("lqc2     $vf9, 0x0(%0)\n"
                         "lqc2     $vf10, 0x0(%1)\n"
                         "lqc2     $vf11, 0x10(%1)\n"
                         "lqc2     $vf12, 0x20(%1)\n"
                         "vmulx.xyz $vf10, $vf10, $vf9x\n"
                         "vmuly.xyz $vf11, $vf11, $vf9y\n"
                         "vmulz.xyz $vf12, $vf12, $vf9z\n"
                         "sqc2     $vf10, 0x0(%1)\n"
                         "sqc2     $vf11, 0x10(%1)\n"
                         "sqc2     $vf12, 0x20(%1)"
                         :
                         : "r"(s), "r"(m)
                         : "memory");
    }
    v0.w = 1.0f;
    sceVu0ApplyMatrix(&lpamng->transform.parts.translation[0], lpamng->transform.matrix, &v0);
    lpamng->transform.parts.translation[0] = -lpamng->transform.parts.translation[0];
    lpamng->transform.parts.translation[1] = -lpamng->transform.parts.translation[1];
    lpamng->transform.parts.translation[2] = -lpamng->transform.parts.translation[2] + 512.0f;
    sceVu0MulMatrix(lpamng->m113D0, lpamng->m11390, lpamng->transform.matrix);
    if (lpamng->labelLayoutDirty != 0) {
        AbmapSpreadPlyTags();
        lpamng->labelLayoutDirty = 0;
    }
    lpamng->f1156A = 0;
}

void func_002659F8(void)
{
    SgDBuffDc *src;

    if (lpamng->f1156A == 0) {
        func_00293570();
        op_loop_ffx_after();
        src = TOMenuGetDBuffDC(&D_006A36BC);
        D_006A36C0.page[0].draw = src->page[0].draw[0];
        D_006A36C0.page[1].draw = src->page[1].draw[0];
        op_gs1_init_thunk(&D_006A36C0, D_006A36BC & 1);
        op_gs1_transfer();
        op_oef2_tex_clut_cue_loop();
        op_oef2_tex_clut_ovl_trans(0xFFFFFFFF);
        func_002B2730(0);
        op_flash_path3(0x01000000, 0x88, 0);
        eiAbmDrawImmediate();
        op_ot_draw();
        func_00293740();
        lpamng->f1156B = 0;
    }
}

void func_00265B50(void) {
}

extern u16 D_0036E728[];
extern u16 D_0036E738[];
extern u16 D_0036E748[];
extern u16 *D_0036E798[];
extern u16 *D_0036E7F8[];
extern u16 *D_0036E858[];

void func_00265B58(SaveSphereGrid *dst)
{
    u8 buf[0x500];
    u16 *hdr = (u16 *)buf;
    s32 *flags = &MsGetSaveMenu()->options.flags;
    int i;
    int mode = (*flags >> 14) & 3;

    D_00327910 = 0;
    switch (mode) {
    case 0:
        func_0025A158(9, buf);
        break;
    case 1:
        func_0025A158(10, buf);
        break;
    default:
        func_0025A158(11, buf);
        break;
    }
    func_002EF0D0(dst, 0, 0x1320);
    if (*hdr++ == 0x31) {
        int n = *hdr;
        u8 *src = (u8 *)hdr + 6;
        int j;
        for (j = 0; j < n; j++) {
            dst->nodes[j].content = *src++;
        }
    }
    for (i = 0; i < 7; i++) {
        u16 *p;
        switch ((*flags >> 14) & 3) {
        case 0:
            p = D_0036E798[i];
            break;
        case 1:
            p = D_0036E7F8[i];
            break;
        default:
            p = D_0036E858[i];
            break;
        }
        while (*p != 0xFFFF) {
            dst->nodes[*p].activatedBy |= 1 << i;
            p++;
        }
    }
    {
        u16 *out = dst->position;
        for (i = 0; i < 7; i++) {
            switch ((*flags >> 14) & 3) {
            case 0:
                out[i] = D_0036E728[i];
                break;
            case 1:
                out[i] = D_0036E738[i];
                break;
            default:
                out[i] = D_0036E748[i];
                break;
            }
        }
    }
    func_00258B48();
}

void eiAbmSetLang(void)
{
    if (func_001BD360() == 0) {
        T6_VT->f10(0xD);
    } else {
        T6_VT->f10(7);
    }
    T6_VT->readFile(0x12, D_006A38F4, 0, 0);
    T6_VT->readFile(0x11, D_006A38F0, 0, 0);
    T6_VT->f8(0);
    FlushCache(0);
}

void *func_0011D678(s32 size);

void eiAbmLoad(void) {
    int w0, h0, w1, h1, h;

    D_0078E498.f10(0xD);
    w0 = D_0078E498.f14(0x12);
    h0 = D_0078E498.f14(0x11);
    D_0078E498.f10(7);
    w1 = D_0078E498.f14(0x12);
    h1 = D_0078E498.f14(0x11);
    h = h0 < h1 ? h1 : h0;
    /* DEBT(CAST): a word temporary keeps both table addresses live across allocation. */
    D_006A38F4 = (void *)(int)func_0011D678(w0 >= w1 ? w0 : w1);
    D_006A38F0 = (void *)(int)func_0011D678(h);
    eiAbmSetLang();
}

int func_00265ED0(void)
{
    return D_00327910;
}

int func_00265EE0(void)
{
    return 2;
}

void func_00265EE8(void)
{
    func_00258780();
    TOMenuTermAbilityMap2();
    D_00327910 = 0;
}

void *func_00265F18(void) {
    return D_00573A90;
}

int NkzGetMonsterListNum(void)
{
    return CAPTURE_GROUP_ENTRY_COUNT;
}

float NkzGetAuronLimitTime(int i) {
    return D_0036E688[i];
}

u8 *NkzGetAuronLimitButtonData(int i)
{
    return D_0036E698[i];
}

float NkzGetTidusLimitTime(int i) {
    return D_0036E718[i];
}
