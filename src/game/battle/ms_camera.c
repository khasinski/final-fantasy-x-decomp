/* tu_177 0x1a56f8-0x1ac0b8: low; ~Ms (config/tu_map.tsv) */
/* The camera module of field and battle: three cameras with four priority slots each, and three screen windows. Every
 * frame the main loop in sg_main.c calls it to move the position and look-at point of each camera (fixed points,
 * actors, battle targets, splines, limits, shakes), then to build the camera and screen matrices of each window.
 * Scripts reach it through ms_cam_cmd.c, ms_cam_cmd_target.c, ms_cam_cmd_screen.c and ms_cam_cmd_spline.c. */
#include "common.h"
#include "vu0.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_excel.h"
#include "ffx/yi_image.h"
#include "ffx/battle_fx_ext.h"
#include "ms_move.h"

/* Each endpoint resolves its active slot independently before interpolation. */
enum CameraMode {
    CAMERA_RECT = 1,
    CAMERA_POLAR = 2,
    CAMERA_ACTOR_FOCUS = 3,
    CAMERA_AIM_XZ = 4,
    CAMERA_AIM_XYZ = 5,
    CAMERA_AIM_FROM_TARGET = 6,
    CAMERA_ADD_POLAR = 7,
    CAMERA_FOCUS_LIST = 8,
    CAMERA_TARGET_POLAR = 9,
    CAMERA_ACTOR_YAW = 10,
    CAMERA_BATTLE_CENTER = 11,
    CAMERA_BATTLE_SCALE = 12,
    CAMERA_BATTLE_OFFSET = 13,
    CAMERA_SPLINE_MOVE = 14,
    CAMERA_BATTLE_POLAR_SCALE = 15,
    CAMERA_BATTLE_POLAR_OFFSET = 16,
    CAMERA_SPLINE_NEAREST = 17
};

enum CameraLimit {
    LIMIT_LINE_SOFT = 0, LIMIT_Y_SOFT = 1,
    LIMIT_LINE_LINEAR = 2, LIMIT_Y_LINEAR = 3,
    LIMIT_SPLINE = 4, LIMIT_SPLINE3 = 5
};

enum { FADE_LINEAR = 1, FADE_ACCEL = 2, FADE_COSINE = 3 };

void MsScreenInit(int width, int height) {
    g_MsScreenWidth = width;
    g_MsScreenHeight = height;
}

extern float g_MsCameraOverrideDepth;
extern s32 g_MsCameraMatrixOverride;
void func_2037E98(void);
void MsEffectCameraInit(void);
void MsSplineInit(void);
void MsSetScreen(int, float, float, float, float, float, float, float, float, float);
void MsAtelCameraInit(void);

void MsCameraInit(void)
{
    int i, j, k;

#ifndef FFX_TARGET_USA
    if (FFXIsDebug() != 0) {
        func_2037E98();
    }
#endif
    ms_camera_now = &g_MsCameras[0];
    ms_screen_now = &ms_screen[0];
    g_MsCameraMatrixOverride = 0;
    g_MsCameraOverrideDepth = 1024.0f;
    g_MsCameraPriorityMask = 0;
    MsEffectCameraInit();
    MsSplineInit();
    for (i = 0; i < 3; i++) {
        MsCameraState *cam = &g_MsCameras[i];
        MsStructClear(cam, sizeof(MsCameraState));
        cam->up.vec.y = -1.0f;
        cam->lastSlot = -1;
        for (j = 0; j < 2; j++) {
            g_MsCameras[i].rec[j].endpoint = j;
            g_MsCameras[i].rec[j].origin = g_MsCameras[i].rec[1 - j].goal;
        }
        for (k = 0; k < 4; k++) {
            g_MsCameras[i].slotParams[k].screenDepth = 1024.0f;
            for (j = 0; j < 2; j++) {
                g_MsCameras[i].rec[j].area[k].distanceFactor = 1.0f;
                g_MsCameras[i].rec[j].area[k].aim.heightScale = 1.0f;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        MsScreen *scr = &ms_screen[i];
        MsStructClear(scr, sizeof(*scr));
        scr->camera = i;
        scr->focusOn = -1;
        scr->width = (float)g_MsScreenWidth;
        scr->height = (float)g_MsScreenHeight;
        for (k = 0; k < 2; k++) {
            /* The EE loop advances one shared row address by four floats.
             * Indexing both arrays separately changes the induction variable. */
            u8 *row = (u8 *)&ms_screen[i] + k * sizeof(scr->current[0]);
            ((float *)(row + offsetof(MsScreen, current)))[2] = g_MsScreenWidth;
            ((float *)(row + offsetof(MsScreen, current)))[3] = g_MsScreenHeight;
            ((float *)(row + offsetof(MsScreen, base)))[2] = g_MsScreenWidth;
            ((float *)(row + offsetof(MsScreen, base)))[3] = g_MsScreenHeight;
        }
        MsSetScreen(i, 512.0f, 0.8f, 14.0f / 15.0f, 2048.0f, 2048.0f, 1.0f, 16770000.0f, 1.0f, 65536.0f);
    }
    ms_screen[0].active = 1;
    MsAtelCameraInit();
}

int MsCamSetBtl(u32 cameraId, int mode, MsCameraTrack *rec, MsCameraArea *area, MsCameraTrack *other_rec, MsCameraArea *other_area);
void MsScaleAboutPoint(float *a, float *b, float *c);
s8 MsBattleSpecialCameraKind(void);
void MsSpCameraProcess(float *at, float *eye, V2Vec4 *up);
extern u_long128 g_MsCameraOverridePoints[2];
void MsCameraAtelYaw(MsCameraTrack *rec, MsCameraArea *area, MsCameraArea *other);
void MsCameraSplineMove(int id, int which, MsCameraState *state, MsCameraTrack *rec, MsCameraArea *area);
void MsCameraSplinePos(int id, int which, MsCameraTrack *rec, MsCameraArea *area, MsCameraArea *area2);
void MsCameraAtelFocus(MsCameraTrack *rec, MsCameraArea *area);
void MsCameraAimPolar(MsCameraTrack *rec, MsCameraArea *area);
void MsCameraAimPolar2(MsCameraTrack *rec, MsCameraArea *area);
void MsCameraAimPolar3(MsCameraTrack *rec, MsCameraArea *area);
void MsCameraTargetPolar(MsCameraTrack *rec, MsCameraArea *area);
struct MsCameraTrack;
struct MsCameraArea;
int MsCameraNearPoints(MsCameraState *cam, MsCameraTrack *rec, MsCameraArea *area);
int MsCameraMoveStep(MsCameraTrack *rec, MsCameraTrack *other, MsCameraArea *area, int flag);
void MsCameraProcessDirVector(MsCameraTrack *o);
int MsCameraMoveCalc(int is_ang, float *cur, R2Fade *fade, float start);

void MsCameraProcess(void)
{
    int i, j, k, m, n;
    MsCameraState *cam;
    float old;
    MsScreen *scr;

    for (i = 0; i < 3; i++) {
        g_MsCameras[i].pending = 1;
    }
    for (i = 0; i < 3; i++) {
        if (ms_screen[i].active != 0) {
            int id = ms_screen[i].camera;
            MsCameraTrack *rec;
            MsCameraTrack *other;
            MsCameraArea *area;
            MsCameraArea *other_area;
            struct MsCameraSlotParams *p;

            cam = &g_MsCameras[id];
            if (cam->pending != 0) {
                cam->pending = 0;
                k = MsCameraFindTopSlot(id);
                for (j = 0; j < 2; j++) {
                    rec = &cam->rec[j];
                    other = &cam->rec[1 - j];
                    area = &rec->area[k];
                    other_area = &other->area[k];
                    if (area->mode != 0) {
                        int h;

                        rec->smoothing = 0;
                        rec->yawIsAngle = 1;
                        rec->pitchIsAngle = 1;
                        h = cam->slot[k].id;
                        switch (area->mode) {
                        case CAMERA_RECT:
                            rec->otherHeightOffset = 0.0f;
                            MMI_COPY_VEC_T0(rec->goal, area->point);
                            break;
                        case CAMERA_ADD_POLAR:
                            rec->yawIsAngle = 0;
                            rec->pitchIsAngle = 0;
                            rec->otherHeightOffset = 0.0f;
                            rec->goalPolar[0] = area->polarPoint[0];
                            rec->goalPolar[1] = area->polarPoint[1];
                            rec->goalPolar[2] = area->polarPoint[2];
                            break;
                        case CAMERA_POLAR:
                            rec->otherHeightOffset = 0.0f;
                            rec->goalPolar[0] = area->polarPoint[0];
                            rec->goalPolar[1] = area->polarPoint[1];
                            rec->goalPolar[2] = area->polarPoint[2];
                            break;
                        case CAMERA_ACTOR_FOCUS:
                            MsCameraAtelFocus(rec, area);
                            break;
                        case CAMERA_AIM_XZ:
                            MsCameraAimPolar(rec, area);
                            break;
                        case CAMERA_AIM_XYZ:
                            MsCameraAimPolar2(rec, area);
                            break;
                        case CAMERA_AIM_FROM_TARGET:
                            MsCameraAimPolar3(rec, area);
                            break;
                        case CAMERA_TARGET_POLAR:
                            MsCameraTargetPolar(rec, area);
                            /* Fall through with the target bearing as yaw offset. */
                        case CAMERA_FOCUS_LIST:
                            MsCameraFocusWeights(rec, area);
                            break;
                        case CAMERA_ACTOR_YAW:
                            MsCameraAtelYaw(rec, area, other_area);
                            break;
                        case CAMERA_BATTLE_CENTER:
                            MsCamSetBtl(h, 0, rec, area, other, other_area);
                            break;
                        case CAMERA_BATTLE_SCALE:
                            MsCamSetBtl(h, 1, rec, area, other, other_area);
                            break;
                        case CAMERA_BATTLE_OFFSET:
                            MsCamSetBtl(h, 2, rec, area, other, other_area);
                            break;
                        case CAMERA_SPLINE_MOVE:
                            MsCameraSplineMove(h, j, cam, rec, area);
                            break;
                        case CAMERA_BATTLE_POLAR_SCALE:
                            MsCamSetBtl(h, 3, rec, area, other, other_area);
                            break;
                        case CAMERA_BATTLE_POLAR_OFFSET:
                            MsCamSetBtl(h, 4, rec, area, other, other_area);
                            break;
                        case CAMERA_SPLINE_NEAREST:
                            MsCameraSplinePos(h, j, rec, area, other_area);
                            break;
                        }
                    }
                    if (cam->lastSlot != k) {
                        MsCameraNearPoints(cam, rec, area);
                    }
                    area->polarAfterLimits = MsCameraMoveStep(rec, other, area, area->polar);
                }
                for (j = 0; j < 2; j++) {
                    rec = &cam->rec[j];
                    other = &cam->rec[1 - j]; /* DEBT(FAKE): not read in this loop; 29 without it, other spill slots */
                    area = &rec->area[k];
                    if (g_MsCameraMatrixOverride != 0) {
                        MMI_COPY_VEC_T0(rec->goal, &g_MsCameraOverridePoints[j]);
                        MMI_COPY_VEC_T0(rec->point, rec->goal);
                        MMI_COPY_VEC_T0(rec->viewPoint, rec->point);
                    } else if (area->mode != 0) {
                        int polar = area->polarAfterLimits;

                        if (rec->polarFade == 1) {
                            if (polar == 0) {
                                MsVectorRect2Polar(rec->goal, rec->origin, &rec->goalPolar[0], &rec->goalPolar[1], &rec->goalPolar[2]);
                            }
                            n = MsCameraMoveCalc(rec->yawIsAngle, &rec->goalPolar[0], &rec->fade[0], rec->fadeStartPolar[0]);
                            n += MsCameraMoveCalc(rec->pitchIsAngle, &rec->goalPolar[1], &rec->fade[1], rec->fadeStartPolar[1]);
                            n += MsCameraMoveCalc(0, &rec->goalPolar[2], &rec->fade[2], rec->fadeStartPolar[2]);
                        } else {
                            if (polar == 1) {
                                MsVectorPolar2Rect(rec->goal, rec->origin, rec->goalPolar[0], rec->goalPolar[1], rec->goalPolar[2]);
                            }
                            n = MsCameraMoveCalc(0, &rec->goal[0], &rec->fade[0], rec->fadeStart[0]);
                            n += MsCameraMoveCalc(0, &rec->goal[1], &rec->fade[1], rec->fadeStart[1]);
                            n += MsCameraMoveCalc(0, &rec->goal[2], &rec->fade[2], rec->fadeStart[2]);
                        }
                        if (n != 0) {
                            polar = rec->polarFade;
                        }
                        if (polar == 1) {
                            MsVectorPolar2Rect(rec->goal, rec->origin, rec->goalPolar[0], rec->goalPolar[1], rec->goalPolar[2]);
                        }
                        if (rec->useDirection != 0) {
                            MsCameraProcessDirVector(rec);
                        }
                        if (cam->lastSlot == k) {
                            for (m = 0; m < 3; m++) {
                                if (area->smoothing.f[m] != 0.0) {
                                    old = rec->point[m];

                                    rec->goal[m] = old + (rec->goal[m] - old) / area->smoothing.f[m];
                                    if (rec->goal[m] != old) {
                                        rec->smoothing = 1;
                                    }
                                }
                            }
                        }
                        MMI_COPY_VEC_T0(rec->point, rec->goal);
                        MMI_COPY_VEC_T0(area->savedPoint, rec->goal);
                        for (m = 0; m < 3; m++) {
                            if (rec->shake[m].mode != 0) {
                                MsShakeParam *sp = &rec->shake[m];
                                /* A shared axis index keeps the EE spill order across the call. */
                                u8 *axis = (u8 *)rec + m * sizeof(float);
                                float *offset = (float *)(axis + offsetof(MsCameraTrack, shakeOffset));
                                float *phase = (float *)(axis + offsetof(MsCameraTrack, shakePhase));
                                float *step = (float *)(axis + offsetof(MsCameraTrack, shakeStep));
                                MsCameraShakeProcess(sp, offset, *phase);
                                *phase += *step;
                            }
                        }
                        MsAddPoint(rec->viewPoint, rec->point, rec->shakeOffset);
                        if (cam->scaleEnabled != 0) {
                            MsScaleAboutPoint(rec->viewPoint, cam->scaleCenter, cam->scale);
                        }
                    }
                }
                if (MsBattleSpecialCameraKind() != 0) {
                    MsSpCameraProcess(cam->rec[0].viewPoint, cam->rec[1].viewPoint, &cam->up);
                }
                p = &cam->slotParams[k];
                cam->rollIsAngle = 1; /* passed as is_ang below, like yawIsAngle of the tracks */
                cam->goalRoll = p->roll;
                cam->goalScreenDepth = p->screenDepth;
                cam->focusOn = p->focusOn;
                cam->focusRange[0] = p->focusRange[0];
                cam->focusRange[1] = p->focusRange[1];
                MsCameraMoveCalc(cam->rollIsAngle, &cam->goalRoll, &cam->viewFade[0], cam->fadeStartRoll);
                MsCameraMoveCalc(0, &cam->goalScreenDepth, &cam->viewFade[1], cam->fadeStartScreenDepth);
                if (cam->lastSlot == k && area->smoothing.f[3] != 0.0) {
                    old = cam->roll;

                    cam->goalRoll = old + (MsNearRag(old, cam->goalRoll) - old) / area->smoothing.f[3];
                    if (cam->goalRoll != old) {
                        rec->smoothing = 1;
                    }
                }
                p->savedRoll = cam->roll = cam->goalRoll;
                if (ms_effect_camera_flag != 0) {
                    cam->goalScreenDepth = g_MsEffectCameraDepth;
                } else if (g_MsCameraMatrixOverride != 0) {
                    cam->goalScreenDepth = g_MsCameraOverrideDepth;
                }
                p->savedScreenDepth = cam->screenDepth = cam->goalScreenDepth;
                scr = &ms_screen[i];
                scr->screenDepth = cam->screenDepth;
                cam->lastSlot = k;
            }
        }
    }
}

/* Wrap an angle into 0..2pi */
static inline float ms_wrap_angle(float angle)
{
    angle -= (int)(angle / 6.2831855f) * 6.2831855f;
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    return angle;
}

/* The angle delta (0..2pi) away from base, taken the shorter way round */
static inline float ms_add_angle_delta(float base, float delta)
{
    if (delta < 3.1415927f) {
        return base + delta;
    }
    return (base - 6.2831855f) + delta;
}

/* The angle equal to b that lies nearest to a */
float MsNearRag(float reference, float angle)
{
    return ms_add_angle_delta(reference, ms_wrap_angle(angle - reference));
}

int MsCameraMoveCalc(int is_ang, float *cur, R2Fade *fade, float start)
{
    if (fade->total != 0) {
        float target = *cur;

        if (is_ang != 0) {
            target = MsNearRag(start, target);
        }
        switch (fade->mode) {
        case FADE_LINEAR:
            *cur = start + ((target - start) * fade->time) / fade->total;
            break;
        case FADE_ACCEL:
            {
                float d = target - start;
                float v0 = (fade->startDivisor != 0) ? (d / fade->startDivisor) : 0.0f;
                int t0 = fade->t0;
                int t1 = fade->t1;
                int t2 = fade->t2;
                float acc = (d - fade->total * v0) / (t0 * (t0 / 2 + t1) + t2 * (t0 - t2 / 2));
                float vmax = v0 + acc * t0;
                float p1 = start + (v0 + (acc * t0) * 0.5f) * t0;
                int t = fade->time;

                if (t < t0) {
                    *cur = start + (v0 + (acc * t) * 0.5f) * t;
                } else if (t < t0 + t1) {
                    *cur = p1 + vmax * (t - t0);
                } else if (t < t0 + t1 + t2) {
                    int dt = t - t0 - t1;

                    *cur = p1 + vmax * t1 + (vmax - (acc * dt) * 0.5f) * dt;
                } else {
                    *cur = target;
                }
            }
            break;
        case FADE_COSINE:
            {
                double s = start;
                double d = target - start;

                *cur = s + d * (-cosf(fade->time * 3.1415927f / fade->total) + 1.0) * 0.5;
            }
            break;
        }
        fade->time++;
        if (fade->total < fade->time) {
            fade->total = 0;
        }
        return 1;
    }
    return 0;
}

s32 MsCameraFindTopSlot(s32 id) {
    s32 best = 0;
    s32 max = 0;
    s32 i = id & 0xFF;
    s32 k;

    for (k = 0; k < 4; k++) {
        s32 prio = (g_MsCameras[i].slot[k].id & 0xFF0000) >> 16;

        prio += g_MsCameras[i].slot[k].priorityOffset;

        if (max < prio && g_MsCameras[i].slot[k].disabled == 0 && g_MsCameras[i].slot[k].suspended == 0) {
            max = prio;
            best = k;
        }
    }
    return best;
}

u32 MsCameraIDClearPriorityHi(u32 id) {
    u32 hi = (id >> 16) & 0xF;
    id &= 0xFF00FFFF;
    return id | (hi << 16);
}

int MsCameraIDcheck(u32 id)
{
    int camera = id & 0xFF;
    int k;

    if (((id >> 16) & 0xFF) == 0) {
        for (k = 0; k < 4; k++) {
            if ((g_MsCameras[camera].slot[k].id & 0xFF0000) != 0 && g_MsCameras[camera].slot[k].suspended == 0) {
                return 0;
            }
        }
        return -1;
    }
    for (k = 0; k < 4; k++) {
        if (g_MsCameras[camera].slot[k].id == id && g_MsCameras[camera].slot[k].suspended == 0) {
            return -1;
        }
    }
    return 0;
}

int MsCameraGetID(int camera) {
    u8 id = camera;
    int k = MsCameraFindTopSlot(id);

    return g_MsCameras[id].slot[k].disabled != 0 || g_MsCameras[id].slot[k].suspended != 0 ? 0 : g_MsCameras[id].slot[k].id;
}

int MsCameraGetNum(int camera) {
    u8 k = (u32)MsCameraGetID(camera) >> 16;
    int r = -1;

    switch (k) {
    case 3:
        r = 0;
        break;
    case 1:
        r = 1;
        break;
    case 5:
        r = 2;
        break;
    case 7:
        r = 3;
        break;
    }
    return r;
}

int MsCameraIsCurrentID(int id) {
    return MsCameraGetID(id) == id ? -1 : 0;
}

/* Camera handle: (owner << 24) + (kind << 16) + (slot << 8) + camera */
int MsCameraGet(int owner, int camera, int kind)
{
    int i, j, k, id;
    int base;

    kind &= 0xF;
    if (kind == 0 || camera < 0 || camera >= 3) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        int slotKind, slotOwner;

        id = g_MsCameras[camera].slot[i].id;
        slotKind = ((id & 0xFF0000) >> 16) & 0xF;
        slotOwner = (u32)(id & 0xFF000000) >> 24;
        if (owner == slotOwner && kind == slotKind && camera == (id & 0xFF)) {
            return id;
        }
    }
    base = (owner << 24) + camera;
    for (i = 0; i < 4; i++) {
        if ((((g_MsCameras[camera].slot[i].id & 0xFF0000) >> 16) & 0xF) == 0) {
            k = MsCameraFindTopSlot(camera);
            id = base + ((i << 8) + (kind << 16));
            g_MsCameras[camera].slot[i].id = id;
            g_MsCameras[camera].slot[i].disabled = 0;
            g_MsCameras[camera].slot[i].priorityOffset = 0;
            if (k != i) {
                g_MsCameras[camera].slotParams[i] = g_MsCameras[camera].slotParams[k];
                for (j = 0; j < 2; j++) {
                    MsCameraTrack *rec = &g_MsCameras[camera].rec[j];
                    MsCameraArea *dst = &rec->area[i];
                    MsCameraArea *src = &rec->area[k];

                    *dst = *src;
                    dst->nlim = 0;
                    MMI_SQ_ZERO(0, &dst->smoothing.q);
                }
            }
            return id;
        }
    }
    return 0;
}

int MsCameraFree(int id)
{
    int n = 0;
    int i;

    for (i = 0; i < 4; i++) {
        if (MsCameraIDClearPriorityHi(g_MsCameras[id & 0xFF].slot[i].id) == MsCameraIDClearPriorityHi(id)) {
            g_MsCameras[id & 0xFF].slot[i].id = 0;
            n++;
            g_MsCameras[id & 0xFF].slot[i].disabled = 0;
            g_MsCameras[id & 0xFF].slot[i].suspended = 0;
            g_MsCameras[id & 0xFF].slot[i].priorityOffset = 0;
        }
    }
    return n;
}

void MsCameraFreeAll(int id) {
    int i;

    for (i = 3; i >= 0; i--) {
        g_MsCameras[id & 0xFF].slot[i].id = 0;
    }
}

void MsCameraSleep(int id, int on) {
    int i;

    on &= 1;
    for (i = 0; i < 4; i++) {
        if (g_MsCameras[id & 0xFF].slot[i].id == id) {
            g_MsCameras[id & 0xFF].slot[i].disabled = on;
        }
    }
}

void MsCameraPriority(int id, int offset) {
    int i;

    if (g_MsCameraPriorityMask == 0) {
        for (i = 0; i < 4; i++) {
            if (g_MsCameras[id & 0xFF].slot[i].id == id) {
                g_MsCameras[id & 0xFF].slot[i].priorityOffset = offset;
            }
        }
    }
}

void MsCameraPriorityMask(int on) {
    g_MsCameraPriorityMask = on;
}

int MsSetCheckChange(int id, int which, int flag, int kind)
{
    MsCameraState *cam = &g_MsCameras[id & 0xFF];
    MsCameraTrack *rec = &cam->rec[which];
    struct MsCameraSlotParams *ent = &cam->slotParams[(id & 0xFF00) >> 8];
    MsCameraArea *area;
    int ok;
    int i;

    if (kind == 1) {
        if (cam->viewFade[0].total != 0) {
            return 0;
        }
        cam->roll = cam->goalRoll;
        ent->savedRoll = cam->goalRoll;
        return -1;
    }
    if (kind == 2) {
        if (cam->viewFade[1].total != 0) {
            return 0;
        }
        cam->screenDepth = cam->goalScreenDepth;
        ent->savedScreenDepth = cam->goalScreenDepth;
        return -1;
    }
    ok = (rec->useDirection == 0);
    for (i = 0; i < 3; i++) {
        if (rec->fade[i].total != 0 && rec->polarFade == 1) {
            ok = 0;
        }
    }
    MsCameraMoveStep(rec, &cam->rec[1 - which], area = &rec->area[(id & 0xFF00) >> 8], flag);
    if (ok != 0) {
        for (i = 0; i < 3; i++) {
            if (rec->fade[i].total == 0) {
                rec->point[i] = rec->goal[i];
                area->savedPoint[i] = rec->point[i];
            }
        }
        return -1;
    }
    return 0;
}

void MsCameraSetFadeSkipMask(int id, int which, int mask) {
    if (MsCameraIDcheck(id)) {
        MsCameraTrack *r;
        int index;
        int slot;
        MsCameraArea *area;

        index = id & 0xFF;
        slot = (id & 0xFF00) >> 8;
        which &= 1;
        r = &g_MsCameraTracks[index].rec[which];
        area = &r->area[slot];
        area->fadeSkipMask = mask;
    }
}

void Cam_SetPolar(int id, int which, float x, float y, float z) {
    MsCameraTrack *rec;
    MsCameraArea *area;
    int r;
    float fz = z;
    float fx = x;
    float fy = y;

    if (MsCameraIDcheck(id)) {
        which &= 1;
        rec = &g_MsCameraTracks[id & 0xFF].rec[which];
        area = &rec->area[(id & 0xFF00) >> 8];
        area->polar = 1;
        area->mode = CAMERA_POLAR;
        area->fadeSkipMask = 0;
        area->polarPoint[0] = fx;
        area->polarPoint[1] = fy;
        area->polarPoint[2] = fz;
        r = MsCameraGetID(id);
        if (r == id) {
            rec->goalPolar[2] = fz;
            rec->goalPolar[0] = fx;
            rec->goalPolar[1] = fy;
            rec->otherHeightOffset = 0.0f;
            MsSetCheckChange(r, which, 1, 0);
        }
    }
}

void MsCameraSetAtelYaw(int id, int which, float x, float y, float z, float unused)
{
    MsCameraTrack *rec;
    MsCameraArea *area;
    MsCameraArea *other;
    int ow;
    int r;

    if (MsCameraIDcheck(id)) {
        which &= 1;
        ow = (which == 0) ? 1 : 0;
        rec = &g_MsCameraTracks[id & 0xFF].rec[which];
        area = &rec->area[(id & 0xFF00) >> 8];
        other = &g_MsCameraTracks[id & 0xFF].rec[ow].area[(id & 0xFF00) >> 8];
        area->polar = 1;
        area->mode = CAMERA_ACTOR_YAW;
        area->polarPoint[0] = x;
        area->polarPoint[1] = y;
        area->polarPoint[2] = z;
        area->fadeSkipMask = 0;
        r = MsCameraGetID(id);
        if (r == id) {
            MsCameraAtelYaw(rec, area, other);
            MsSetCheckChange(r, which, 1, 0);
        }
    }
}

void MsCameraAtelYaw(MsCameraTrack *rec, MsCameraArea *area, MsCameraArea *other)
{
    u16 *ids = other->actorIds;
    float sum = 0.0f;
    int n = 0;
    int i;

    for (i = 0; i < 2; i++) {
        if (ids[i] != 0xFFFF) {
            n++;
            sum += AtelGetRotYawFromID(ids[i]);
        }
    }
    if (n > 0) {
        sum /= n;
    }
    rec->otherHeightOffset = 0.0f;
    rec->goalPolar[0] = area->polarPoint[0] + sum;
    rec->goalPolar[1] = area->polarPoint[1];
    rec->goalPolar[2] = area->polarPoint[2];
}

void MsCameraSetSpline(s32 id, s32 which, ScriptSpline *path, float start, float step, s32 flags)
{
    MsCameraArea *area;
    MsCameraState *state;
    MsCameraTrack *record;
    s32 current;

    if (MsCameraIDcheck(id) && path != 0) {
        which &= 1;
        state = &g_MsCameras[id & 0xFF];
        record = &state->rec[which];
        area = &record->area[(id & 0xFF00) >> 8];
        area->obj = path;
        area->mode = CAMERA_SPLINE_MOVE;
        area->splineFlags = flags;
        area->splineT = start;
        area->splineStep = step;
        area->fadeSkipMask = 0;
        area->polar = 0;
        current = MsCameraGetID(id);
        if (current == id) {
            MsCameraSplineMove(current, which, state, record, area);
            MsSetCheckChange(current, which, 0, 0);
        }
    }
}

void MsCameraSetRoll(s32 id, float roll);

void MsCameraSplineMove(int id, int which, MsCameraState *state, MsCameraTrack *rec, MsCameraArea *area)
{
    float pos[4];
    float dir[4];
    int done = 0;
    s8 c;

    if (area->splineT < 0.0) {
        area->splineT = 0.0f;
        done = 1;
    }
    if (area->splineT > 1.0) {
        area->splineT = 1.0f;
        done = 1;
    }
    c = area->splineFlags;
    if ((c & 3) == 3) {
        /* the four spline functions are called without a prototype: the float goes as a double */
        EE_PROTO(int (*)(float *, Vec4 *, int, double), TkMtCalcSpline3)(pos, area->obj->points, area->obj->count, area->splineT);
        if (c & 4) {
            EE_PROTO(int (*)(float *, Vec4 *, int, double), TkMtCalcSpline3Tangent)(dir, area->obj->points, area->obj->count, area->splineT);
            if (area->splineStep >= 0.0f) {
                MsAddPoint(pos, pos, dir);
            } else {
                MsSubPoint(pos, pos, dir);
            }
        }
    } else {
        EE_PROTO(int (*)(float *, Vec4 *, int, double), TkMtCalcSpline)(pos, area->obj->points, area->obj->count, area->splineT);
        if (c & 4) {
            EE_PROTO(int (*)(float *, Vec4 *, int, double), TkMtCalcSplineTangent)(dir, area->obj->points, area->obj->count, area->splineT);
            if (area->splineStep >= 0.0f) {
                MsAddPoint(pos, pos, dir);
            } else {
                MsSubPoint(pos, pos, dir);
            }
        }
    }
    MMI_COPY_VEC_T0(rec->goal, pos);
    MsCameraSetRoll(id, pos[3]);
    rec->otherHeightOffset = 0.0f;
    area->splineT += area->splineStep;
    if (done != 0 || area->splineStep == 0.0) {
        MsCameraSetRect(id, which, rec->goal);
    }
}

void MsCameraSetSpline2(int id, int which, ScriptSpline *path, int flags) {
    MsCameraTrack *record;
    MsCameraArea *area;
    int current;

    if (MsCameraIDcheck(id) != 0 && path != 0) {
        which &= 1;
        record = &g_MsCameraTracks[id & 0xFF].rec[which];
        area = &record->area[(id & 0xFF00) >> 8];
        area->obj = path;
        area->mode = CAMERA_SPLINE_NEAREST;
        area->splineFlags = flags;
        area->fadeSkipMask = 0;
        area->polar = 0;
        current = MsCameraGetID(id);
        if (current == id) {
            MsCameraSplinePos(current, which, record, area, area);
            MsSetCheckChange(current, which, 0, 0);
        }
    }
}

void MsCameraSplinePos(int id, int which, MsCameraTrack *rec, MsCameraArea *area, MsCameraArea *area2) {
    float pos[4];
    s8 c = area->splineFlags;

    if ((c & 3) == 3) {
        /* called without a prototype: the float goes as a double */
        EE_PROTO(int (*)(float *, Vec4 *, int, double), TkMtCalcSpline3)(pos, area->obj->points, area->obj->count, area2->nearestT);
    } else {
        EE_PROTO(int (*)(float *, Vec4 *, int, double), TkMtCalcSpline)(pos, area->obj->points, area->obj->count, area2->nearestT);
    }
    MMI_COPY_VEC_T0(rec->goal, pos);
    rec->otherHeightOffset = 0.0f;
}

void Cam_AddPolar(int id, int which, float x, float y, float z)
{
    MsCameraTrack *rec;
    MsCameraArea *area;

    if (MsCameraIDcheck(id)) {
        which &= 1;
        rec = &g_MsCameraTracks[id & 0xFF].rec[which];
        area = &rec->area[(id & 0xFF00) >> 8];
        area->fadeSkipMask = 0;
        if (area->polar == 0) {
            MsVectorRect2Polar(rec->goal, rec->origin, &area->polarPoint[0], &area->polarPoint[1], &area->polarPoint[2]);
        }
        area->polar = 1;
        area->mode = CAMERA_ADD_POLAR;
        area->polarPoint[0] += x;
        area->polarPoint[1] += y;
        area->polarPoint[2] += z;
        if (MsCameraGetID(id) == id) {
            rec->otherHeightOffset = 0.0f;
            rec->goalPolar[0] = area->polarPoint[0];
            rec->goalPolar[1] = area->polarPoint[1];
            rec->goalPolar[2] = area->polarPoint[2];
            MsSetCheckChange(id, which, 1, 0);
        }
    }
}

void MsCameraSetRect(int id, int which, void *point) {
    MsCameraTrack *record;
    MsCameraArea *area;
    int current;

    if (MsCameraIDcheck(id)) {
        which &= 1;
        record = &g_MsCameraTracks[id & 0xFF].rec[which];
        area = &record->area[(id & 0xFF00) >> 8];
        area->mode = CAMERA_RECT;
        area->fadeSkipMask = 0;
        area->polar = 0;
        MMI_COPY_VEC_T0(area->point, point);
        current = MsCameraGetID(id);
        if (current == id) {
            record->otherHeightOffset = 0.0f;
            MMI_COPY_VEC_T0(record->goal, point);
            MsSetCheckChange(current, which, 0, 0);
        }
    }
}

void MsCameraSetAct(int id, int which, int firstActor, int secondActor, void *offset) {
    MsCameraTrack *record;
    MsCameraArea *area;
    int current;

    if (MsCameraIDcheck(id)) {
        which &= 1;
        record = &g_MsCameraTracks[id & 0xFF].rec[which];
        area = &record->area[(id & 0xFF00) >> 8];
        area->mode = CAMERA_ACTOR_FOCUS;
        area->actorIds[0] = firstActor;
        area->actorIds[1] = secondActor;
        area->fadeSkipMask = 0;
        area->polar = 0;
        MMI_COPY_VEC_T0(area->point, offset);
        current = MsCameraGetID(id);
        if (current == id) {
            MsCameraAtelFocus(record, area);
            MsSetCheckChange(current, which, 0, 0);
        }
    }
}

void MsCameraAtelFocus(MsCameraTrack *rec, MsCameraArea *area) {
    float sum[4];
    float pos[3];
    float *p = &sum[3];
    float *src;
    u16 *ids;
    float *dst;
    int count = 0;
    int i;

    for (i = 3; i >= 0; i--) {
        *p-- = 0.0f;
    }
    ids = area->actorIds;
    for (i = 0; i < 2; i++, ids++) {
        if (*ids != 0xFFFF) {
            Atel_GetEventActorPos(*ids, &pos[0], &pos[1], &pos[2]);
            count++;
            sum[0] += pos[0];
            sum[1] += pos[1];
            sum[2] += pos[2];
        }
    }
    if (count >= 2) {
        float c = count;

        p = sum;
        for (i = 0; i < 3; i++, p++) {
            *p /= c;
        }
    }
    dst = rec->goal;
    src = area->point;
    p = sum;
    for (i = 0; i < 3; i++) {
        float s = *src;

        *dst = *p + s;
        src++;
        p++;
        dst++;
    }
    rec->otherHeightOffset = 0.0f;
}

void MsCameraSetAimPolar(int id, int which, float x, float z, float pitch, float pitchDivisor, float radius, float radiusDivisor)
{
    MsCameraTrack *rec;
    MsCameraArea *area;
    int r;

    if (MsCameraIDcheck(id)) {
        which &= 1;
        rec = &g_MsCameraTracks[id & 0xFF].rec[which];
        area = &rec->area[(id & 0xFF00) >> 8];
        area->polar = 1;
        area->mode = CAMERA_AIM_XZ;
        area->point[0] = x;
        area->point[2] = z;
        area->polarPoint[1] = pitch;
        area->polarPoint[2] = radius;
        area->aim.pitchDivisor = pitchDivisor;
        area->aim.radiusDivisor = radiusDivisor;
        area->fadeSkipMask = 0;
        r = MsCameraGetID(id);
        if (r == id) {
            MsCameraAimPolar(rec, area);
            MsSetCheckChange(r, which, 1, 0);
        }
    }
}

void MsCameraAimPolar(MsCameraTrack *rec, MsCameraArea *area) {
    float dummy;
    float r;

    MsVectorRect2Polar(area->point, rec->origin, &rec->goalPolar[0], &dummy, &r);
    rec->goalPolar[1] = area->polarPoint[1];
    if (area->aim.pitchDivisor != 0.0) {
        rec->goalPolar[1] += r / area->aim.pitchDivisor;
    }
    rec->goalPolar[2] = area->polarPoint[2];
    if (area->aim.radiusDivisor != 0.0) {
        rec->goalPolar[2] += r / area->aim.radiusDivisor;
    }
    rec->otherHeightOffset = 0.0f;
}

void MsCameraSetAimPolar2(int id, int which, int mode, float x, float y, float z, float pitchDivisor, float radius, float radiusDivisor)
{
    MsCameraTrack *rec;
    MsCameraArea *area;

    if (MsCameraIDcheck(id)) {
        which &= 1;
        rec = &g_MsCameraTracks[id & 0xFF].rec[which];
        area = &rec->area[(id & 0xFF00) >> 8];
        area->polar = 1;
        area->fadeSkipMask = 0;
        if (mode) {
            area->mode = CAMERA_AIM_FROM_TARGET;
        } else {
            area->mode = CAMERA_AIM_XYZ;
        }
        area->point[0] = x;
        area->point[1] = y;
        area->point[2] = z;
        area->polarPoint[2] = radius;
        area->aim.pitchDivisor = pitchDivisor;
        area->aim.radiusDivisor = radiusDivisor;
        if (MsCameraGetID(id) == id) {
            if (mode) {
                MsCameraAimPolar3(rec, area);
            } else {
                MsCameraAimPolar2(rec, area);
            }
            MsSetCheckChange(id, which, 1, 0);
        }
    }
}

void MsCameraAimPolar2(MsCameraTrack *rec, MsCameraArea *area) {
    float r;

    MsVectorRect2Polar(area->point, rec->origin, &rec->goalPolar[0], &rec->goalPolar[1], &r);
    if (area->aim.pitchDivisor != 0.0) {
        rec->goalPolar[1] += r / area->aim.pitchDivisor;
    }
    rec->goalPolar[2] = area->polarPoint[2];
    if (area->aim.radiusDivisor != 0.0) {
        rec->goalPolar[2] += r / area->aim.radiusDivisor;
    }
    rec->otherHeightOffset = 0.0f;
}

void MsCameraAimPolar3(MsCameraTrack *rec, MsCameraArea *area) {
    float r;
    float z;

    MsVectorRect2Polar(area->point, rec->origin, &rec->goalPolar[0], &rec->goalPolar[1], &r);
    if (area->aim.pitchDivisor != 0.0) {
        rec->goalPolar[1] += r / area->aim.pitchDivisor;
    }
    z = area->polarPoint[2];
    if (area->aim.radiusDivisor != 0.0) {
        z += r / area->aim.radiusDivisor;
    }
    rec->goalPolar[2] = r - z;
    rec->otherHeightOffset = 0.0f;
}

void MsCameraSetRoll(s32 id, float roll) {
    MsCameraState *p;
    MsCameraArea *area;
    struct MsCameraSlotParams *e;
    s32 cur;

    if (MsCameraIDcheck(id) != 0) {
        p = &g_MsCameras[id & 0xFF];
        area = &g_MsCameras[id & 0xFF].rec[1].area[(id & 0xFF00) >> 8];
        e = &p->slotParams[(id & 0xFF00) >> 8];
        area->fadeSkipMask = 0;
        e->roll = roll;
        cur = MsCameraGetID(id);
        if (cur == id) {
            p->goalRoll = roll;
            MsSetCheckChange(cur, 1, 0, 1);
        }
    }
}

void MsCameraSetScrDpt(s32 id, float depth) {
    MsCameraState *p;
    MsCameraArea *area;
    struct MsCameraSlotParams *e;
    s32 cur;

    if (MsCameraIDcheck(id) != 0) {
        p = &g_MsCameras[id & 0xFF];
        area = &g_MsCameras[id & 0xFF].rec[1].area[(id & 0xFF00) >> 8];
        e = &p->slotParams[(id & 0xFF00) >> 8];
        area->fadeSkipMask = 0;
        e->screenDepth = depth;
        cur = MsCameraGetID(id);
        if (cur == id) {
            p->goalScreenDepth = depth;
            MsSetCheckChange(cur, 1, 0, 2);
        }
    }
}

void MsCameraSetFocusEnable(int id, int on)
{
    MsCameraState *p;
    struct MsCameraSlotParams *e;

    if (MsCameraIDcheck(id) != 0) {
        p = &g_MsCameras[id & 0xFF];
        e = &p->slotParams[(id & 0xFF00) >> 8];
        p->focusSet = 1;
        if (on < 0) {
            on = e->focusOn | 2;
        }
        e->focusOn = on;
        if (MsCameraGetID(id) == id) {
            p->focusOn = on;
        }
    }
}

void MsCameraSetFocus(int id, int which, int range)
{
    MsCameraState *p;
    struct MsCameraSlotParams *e;

    if (MsCameraIDcheck(id) != 0) {
        p = &g_MsCameras[id & 0xFF];
        which &= 1;
        p->focusSet = 1;
        e = &p->slotParams[(id & 0xFF00) >> 8];
        e->focusRange[which] = range;
        if (MsCameraGetID(id) == id) {
            p->focusRange[which] = range;
        }
    }
}

void MsCameraSetFocusList(int id, int which, int flags, ScriptSpline *obj, float r)
{
    MsCameraTrack *rec;
    MsCameraArea *area;
    int cur;

    if (MsCameraIDcheck(id)) {
        which &= 1;
        rec = &g_MsCameraTracks[id & 0xFF].rec[which];
        area = &rec->area[(id & 0xFF00) >> 8];
        area->polar = 1;
        area->mode = CAMERA_FOCUS_LIST;
        area->fadeSkipMask = 0;
        area->focusFlags = obj->flags | flags;
        area->obj = obj;
        area->polarPoint[0] = r;
        cur = MsCameraGetID(id);
        if (cur == id) {
            MsCameraFocusWeights(rec, area);
            MsSetCheckChange(cur, which, 1, 0);
        }
    }
}

typedef struct {
    float x, y, z, w;
    float yaw, pitch, radius, cost;
    float heightOffset;
    u8 pad[0xC];
} CameraFocusPoint;

typedef struct {
    int count;
    u8 pad4[0xC];
    CameraFocusPoint pts[1];
} CameraFocusList;

/* A focus list shares the script spline header. Each point occupies
 * three vectors and contributes inversely to its distance cost. */
void MsCameraFocusWeights(MsCameraTrack *rec, MsCameraArea *area)
{
    CameraFocusList *list = (CameraFocusList *)area->obj;
    CameraFocusPoint *p = list->pts;
    int count = list->count;
    u8 flags = area->focusFlags;
    float total = 0.0f;
    float height, yaw, pitch, radius, wsum;
    int i;

    if (flags & 1) {
        for (i = 0; i < count; i++, p++) {
            float dx = (flags & 2) ? 0.0f : (rec->otherPoint[0] - p->x);
            float dy = (flags & 4) ? 0.0f : (rec->otherPoint[1] - p->y);
            float dz = (flags & 8) ? 0.0f : (rec->otherPoint[2] - p->z);
            float dist = sqrtf(dx * dx + dy * dy + dz * dz) + 1.0;

            p->cost = (dist * dist) / p->w;
            total += p->cost;
        }
    } else {
        for (i = 0; i < count; i++, p++) {
            float dx = (flags & 2) ? 0.0f : (rec->otherPoint[0] - p->x);
            float dy = (flags & 4) ? 0.0f : (rec->otherPoint[1] - p->y);
            float dz = (flags & 8) ? 0.0f : (rec->otherPoint[2] - p->z);
            float dist = sqrtf(dx * dx + dy * dy + dz * dz) + 1.0;

            p->cost = dist / p->w;
            total += p->cost;
        }
    }
    p = ((CameraFocusList *)area->obj)->pts;
    wsum = 0.0f;
    yaw = 0.0f;
    pitch = 0.0f;
    radius = 0.0f;
    height = 0.0f;
    for (i = 0; i < count; i++, p++) {
        float w = total / p->cost;

        yaw += w * p->yaw;
        pitch += w * p->pitch;
        radius += w * p->radius;
        height += w * p->heightOffset;
        wsum += w;
    }
    rec->goalPolar[0] = yaw / wsum + area->polarPoint[0];
    rec->goalPolar[1] = pitch / wsum;
    rec->goalPolar[2] = radius / wsum;
    rec->otherHeightOffset = height / wsum;
}

void MsCameraSetTargetPolar(int id, int which, int flags, ScriptSpline *obj, float y, float x, float z) {
    MsCameraTrack *rec;
    MsCameraArea *area;
    int r;

    if (MsCameraIDcheck(id)) {
        which &= 1;
        rec = &g_MsCameraTracks[id & 0xFF].rec[which];
        area = &rec->area[(id & 0xFF00) >> 8];
        area->polar = 1;
        area->mode = CAMERA_TARGET_POLAR;
        area->fadeSkipMask = 0;
        area->focusFlags = obj->flags | flags;
        area->obj = obj;
        area->point[0] = x;
        area->point[2] = z;
        area->aim.yawOffset = y;
        r = MsCameraGetID(id);
        if (r == id) {
            MsCameraTargetPolar(rec, area);
            MsCameraFocusWeights(rec, area);
            MsSetCheckChange(r, which, 1, 0);
        }
    }
}

void MsCameraTargetPolar(MsCameraTrack *rec, MsCameraArea *area) {
    MsVectorRect2Polar(area->point, rec->origin, area->polarPoint, 0, 0);
    area->polarPoint[0] += area->aim.yawOffset;
}

void MsCameraAddLineFilter(int id, int which, int hard, float x1, float z1, float x2, float z2, float strength)
{
    MsCameraArea *area;
    R2Limit *l;
    float dx;
    float dz;

    if (MsCameraIDcheck(id)) {
        which &= 1;
        area = &g_MsCameraTracks[id & 0xFF].rec[which].area[(id & 0xFF00) >> 8];
        if (area->nlim < 5) {
            l = &area->lim[area->nlim];
            if (hard) {
                l->type = LIMIT_LINE_LINEAR;
            } else {
                l->type = LIMIT_LINE_SOFT;
            }
            l->k = strength;
            l->x = x1;
            l->z = z1;
            dx = x2 - x1;
            dz = z2 - z1;
            l->nx = dx;
            l->nz = dz;
            l->d = -x1 * dx - z1 * dz;
            l->len = dx * dx + dz * dz;
            area->nlim++;
        }
    }
}

void MsCameraAddYFilter(int id, int which, int ceil, float lo, float hi, float strength) {
    MsCameraArea *area;
    R2Limit *l;

    if (MsCameraIDcheck(id)) {
        which &= 1;
        area = &g_MsCameraTracks[id & 0xFF].rec[which].area[(id & 0xFF00) >> 8];
        if (area->nlim < 5) {
            l = &area->lim[area->nlim];
            if (ceil) {
                l->type = LIMIT_Y_LINEAR;
            } else {
                l->type = LIMIT_Y_SOFT;
            }
            l->x = lo;
            l->z = hi;
            l->k = strength;
            area->nlim++;
        }
    }
}

void MsCameraSetSplineFilter(int id, int which, ScriptSpline *obj, float distanceScale, int type) {
    MsCameraArea *area;
    R2Limit *l;

    if (MsCameraIDcheck(id)) {
        which &= 1;
        area = &g_MsCameraTracks[id & 0xFF].rec[which].area[(id & 0xFF00) >> 8];
        if (area->nlim < 5) {
            l = &area->lim[area->nlim];
            if (type == 3) {
                area->nearestMode = 1;
                l->type = LIMIT_SPLINE3;
            } else {
                area->nearestMode = 0;
                l->type = LIMIT_SPLINE;
            }
            area->obj = obj;
            area->splineDistanceScale = distanceScale;
            area->nlim++;
            area->initNearest = 1;
            area->nearestT = 0.0f;
        }
    }
}

void MsCameraResetFilter(int id, int which) {
    if (MsCameraIDcheck(id)) {
        which &= 1;
        g_MsCameras[id & 0xFF].rec[which].area[(id & 0xFF00) >> 8].nlim = 0;
    }
}

void MsCameraSleepFilter(int id, int which, int disabled) {
    if (MsCameraIDcheck(id)) {
        MsCameraTrack *r;
        int index;
        int slot;
        MsCameraArea *area;

        index = id & 0xFF;
        slot = (id & 0xFF00) >> 8;
        which &= 1;
        r = &g_MsCameraTracks[index].rec[which];
        area = &r->area[slot];
        area->limitsDisabled = disabled & 1;
    }
}

int MsCameraLimits(MsCameraTrack *rec, MsCameraArea *area);

int MsCameraNearPoints(MsCameraState *cam, MsCameraTrack *rec, MsCameraArea *area) {
    float x, y, z;
    int count = 0;
    int i;

    for (i = 0; i < area->nlim; i++) {
        u32 type = area->lim[i].type;

        if (type == LIMIT_SPLINE || type == LIMIT_SPLINE3) {
            int mode;

            if (area->polar == 1) {
                MsVectorPolar2Rect(rec->goal, rec->origin, rec->goalPolar[0], rec->goalPolar[1], rec->goalPolar[2]);
            }
            area->initNearest = 0;
            count++;
            spline_get_near_point_init(area->obj, rec->goal[0], rec->goal[1], rec->goal[2], area->nearestMode);
            mode = 0;
            if (type != LIMIT_SPLINE) {
                mode = 1;
            }
            area->nearestT = spline_get_near_point(area->obj, rec->goal[0], rec->goal[1], rec->goal[2], &x, &y, &z, mode);
        }
    }
    return count;
}

int MsCameraMoveStep(MsCameraTrack *rec, MsCameraTrack *other, MsCameraArea *area, int flag) {
    if (flag == 1) {
        MsVectorPolar2Rect(rec->goal, rec->origin, rec->goalPolar[0], rec->goalPolar[1], rec->goalPolar[2]);
    }
    other->otherPoint[0] = rec->goal[0];
    other->otherPoint[1] = rec->goal[1];
    other->otherPoint[2] = rec->goal[2];
    if (area->initNearest != 0) {
        area->initNearest = 0;
        spline_get_near_point_init(area->obj, rec->goal[0], rec->goal[1], rec->goal[2], area->nearestMode);
    }
    if (area->nlim != 0 && area->limitsDisabled == 0) {
        if (MsCameraLimits(rec, area) != 0) {
            flag = 0;
        }
    }
    if (other->otherHeightOffset != 0.0) {
        flag = 0;
        rec->goal[1] += other->otherHeightOffset;
    }
    return flag;
}

int MsCameraLimits(MsCameraTrack *rec, MsCameraArea *area) {
    float pt[4];
    float diff[4];
    float scale;
    float dist;
    int hit = 0;
    int i;

    for (i = 0; i < area->nlim; i++) {
        R2Limit *lim = &area->lim[i];
        switch (lim->type) {
        case LIMIT_LINE_SOFT:
        case LIMIT_LINE_LINEAR: {
            float t = (rec->goal[0] * lim->nx + rec->goal[2] * lim->nz + lim->d) / lim->len;
            float px = t * lim->nx + lim->x;
            float pz = t * lim->nz + lim->z;
            float dx = rec->goal[0] - px;
            float dz = rec->goal[2] - pz;
            pt[0] = px;
            pt[2] = pz;
            if (lim->type == LIMIT_LINE_SOFT) {
                dist = sqrtf(dx * dx + dz * dz);
                scale = atanf(dist * lim->k) / lim->k;
                if (dist != 0.0) {
                    pt[0] = (scale * dx) / dist + pt[0];
                    pt[2] = (scale * dz) / dist + pt[2];
                }
            } else {
                pt[0] = dx * lim->k + px;
                pt[2] = dz * lim->k + pz;
            }
            if (MsVectorGetSide(lim->nx, lim->nz, dx, dz) != 0) {
                rec->goal[0] = pt[0];
                rec->goal[2] = pt[2];
                hit++;
            }
            break;
        }
        case LIMIT_Y_SOFT:
            dist = lim->x - rec->goal[1];
            if (dist > 0.0) {
                hit++;
                scale = atanf(dist * lim->k) / lim->k;
                rec->goal[1] = lim->x - scale;
            }
            dist = rec->goal[1] - lim->z;
            if (dist > 0.0) {
                hit++;
                scale = atanf(dist * lim->k) / lim->k;
                rec->goal[1] = lim->z + scale;
            }
            break;
        case LIMIT_Y_LINEAR:
            dist = rec->goal[1] - lim->x;
            if (dist > 0.0) {
                hit++;
                rec->goal[1] = dist * lim->k + lim->x;
            }
            dist = rec->goal[1] - lim->z;
            if (dist < 0.0) {
                hit++;
                rec->goal[1] = dist * lim->k + lim->z;
            }
            break;
        case LIMIT_SPLINE:
            area->nearestT = spline_get_near_point(area->obj, rec->goal[0], rec->goal[1], rec->goal[2], &pt[0], &pt[1], &pt[2], 0);
            MsSubPoint(diff, rec->goal, pt);
            MsMulVector(diff, area->splineDistanceScale);
            MsAddPoint(rec->goal, pt, diff);
            hit++;
            break;
        case LIMIT_SPLINE3:
            area->nearestT = spline_get_near_point(area->obj, rec->goal[0], rec->goal[1], rec->goal[2], &pt[0], &pt[1], &pt[2], 1);
            MsSubPoint(diff, rec->goal, pt);
            MsMulVector(diff, area->splineDistanceScale);
            MsAddPoint(rec->goal, pt, diff);
            hit++;
            break;
        }
    }
    return hit;
}

void MsCameraSetStartPos(MsCameraState *cam, MsCameraTrack *rec, MsCameraArea *area) {
    int chg = 0;
    int i;

    if (area->polar == 1) {
        if (!(area->fadeSkipMask & 1)) {
            chg = 1;
            rec->fadeStartPolar[0] = rec->goalPolar[0];
        }
        if (!(area->fadeSkipMask & 2)) {
            chg++;
            rec->fadeStartPolar[1] = rec->goalPolar[1];
        }
        if (!(area->fadeSkipMask & 4)) {
            chg++;
            rec->fadeStartPolar[2] = rec->goalPolar[2];
        }
        if (chg != 0) {
            MsVectorPolar2Rect(rec->fadeStart, rec->origin, rec->goalPolar[0], rec->goalPolar[1], rec->goalPolar[2]);
        }
    } else {
        for (i = 0; i < 3; i++) {
            if (!((area->fadeSkipMask >> i) & 1)) {
                chg++;
                rec->fadeStart[i] = rec->goal[i];
            }
        }
        if (chg != 0) {
            MsVectorRect2Polar(rec->goal, rec->origin, &rec->fadeStartPolar[0], &rec->fadeStartPolar[1], &rec->fadeStartPolar[2]);
        }
    }
    if (cam != 0) {
        if (!(area->fadeSkipMask & 8)) {
            cam->fadeStartRoll = cam->goalRoll;
        }
        if (!(area->fadeSkipMask & 0x10)) {
            cam->fadeStartScreenDepth = cam->goalScreenDepth;
        }
    }
}

void MsCameraSetMoveFrame(int id, int which, int polar, int total, int mode) {
    int r;
    int i;
    MsCameraState *cam;
    MsCameraTrack *rec;
    MsCameraArea *area;

    r = MsCameraGetID(id);
    if (r == id) {
        which &= 1;
        cam = &g_MsCameras[r & 0xFF];
        rec = &cam->rec[which];
        rec->polarFade = polar;
        area = &rec->area[(r & 0xFF00) >> 8];
        if (which == 0) {
            cam = 0;
        } else {
            for (i = 0; i < 2; i++) {
                if (!((area->fadeSkipMask >> (i + 3)) & 1)) {
                    cam->viewFade[i].mode = mode;
                    cam->viewFade[i].total = total;
                    cam->viewFade[i].time = 0;
                }
            }
        }
        for (i = 0; i < 3; i++) {
            if (!((area->fadeSkipMask >> i) & 1)) {
                rec->fade[i].mode = mode;
                rec->fade[i].total = total;
                rec->fade[i].time = 0;
            }
        }
        MsCameraSetStartPos(cam, rec, area);
        area->fadeSkipMask = 0;
    }
}

void MsCameraSetMoveAcc(int id, int which, int polar, int t0, int t1, int t2, int startDivisor) {
    int r;
    int i;
    MsCameraState *cam;
    MsCameraTrack *rec;
    MsCameraArea *area;

    r = MsCameraGetID(id);
    if (r == id) {
        which &= 1;
        cam = &g_MsCameras[r & 0xFF];
        rec = &cam->rec[which];
        rec->polarFade = polar;
        area = &rec->area[(r & 0xFF00) >> 8];
        if (which == 0) {
            cam = 0;
        } else {
            for (i = 0; i < 2; i++) {
                if (!((area->fadeSkipMask >> (i + 3)) & 1)) {
                    cam->viewFade[i].mode = FADE_ACCEL;
                    cam->viewFade[i].total = t0 + t1 + t2;
                    cam->viewFade[i].time = 0;
                    cam->viewFade[i].startDivisor = startDivisor;
                    cam->viewFade[i].t0 = t0;
                    cam->viewFade[i].t1 = t1;
                    cam->viewFade[i].t2 = t2;
                }
            }
        }
        for (i = 0; i < 3; i++) {
            if (!((area->fadeSkipMask >> i) & 1)) {
                rec->fade[i].mode = FADE_ACCEL;
                rec->fade[i].total = t0 + t1 + t2;
                rec->fade[i].time = 0;
                rec->fade[i].startDivisor = startDivisor;
                rec->fade[i].t0 = t0;
                rec->fade[i].t1 = t1;
                rec->fade[i].t2 = t2;
            }
        }
        MsCameraSetStartPos(cam, rec, area);
        area->fadeSkipMask = 0;
    }
}

void MsCameraSetMoveDivide(int id, int which, float divisorX, float divisorY, float divisorZ, float divisorRoll) {
    MsCameraArea *area;

    if (MsCameraIDcheck(id)) {
        which &= 1;
        area = &g_MsCameraTracks[id & 0xFF].rec[which].area[(id & 0xFF00) >> 8];
        area->smoothing.f[0] = divisorX;
        area->smoothing.f[1] = divisorY;
        area->smoothing.f[2] = divisorZ;
        area->smoothing.f[3] = divisorRoll;
    }
}

void MsCameraSetShakeOffsetNow(int which, float x, float y, float z) {
    MsCameraTrack *r = &ms_camera_now->rec[which & 1];

    r->shakeOffset[0] = x;
    r->shakeOffset[1] = y;
    r->shakeOffset[2] = z;
}

void MsCameraSetShakeOffset(int id, int which, float x, float y, float z) {
    if (MsCameraGetID(id) == id) {
        MsCameraSetShakeOffsetNow(which, x, y, z);
    }
}

void MsCameraSetDirVector(int id, int which, float speed, float maxSpeed, float acceleration) {
    int r = MsCameraGetID(id);
    MsCameraTrack *p;
    if (r == id) {
        which &= 1;
        p = &g_MsCameraTracks[r & 0xFF].rec[which];
        p->useDirection = 1;
        p->maxSpeed = maxSpeed;
        p->acceleration = acceleration;
        MsVectorNormal2(p->velocity, p->point, p->origin, speed);
    }
}

void MsCameraProcessDirVector(MsCameraTrack *o) {
    float tmp[4];

    MsVectorNormal2(tmp, o->goal, o->point, o->acceleration);
    MsAddPoint(o->velocity, o->velocity, tmp);
    if (o->maxSpeed < MsVectorLen(o->velocity)) {
        MsVectorNormal(o->velocity, o->velocity);
        MsMulVector(o->velocity, o->maxSpeed);
    }
    MsAddPoint(o->goal, o->point, o->velocity);
}

void MsCameraResetDirVector(int id, int which) {
    int r = MsCameraGetID(id);
    MsCameraTrack *p;

    if (r == id) {
        which &= 1;
        p = &g_MsCameraTracks[r & 0xFF].rec[which];
        p->useDirection = 0;
        p->velocity[0] = 0.0f;
        p->velocity[1] = 0.0f;
        p->velocity[2] = 0.0f;
    }
}

void MsCameraSetScale(s32 handle, float x, float y, float z, float scaleX, float scaleY, float scaleZ) {
    MsCameraState *cam;
    s32 id;

    id = MsCameraGetID(handle);
    if (id == handle) {
        cam = &g_MsCameras[id & 0xFF];
        cam->scaleEnabled = 1;
        cam->scale[0] = scaleX;
        cam->scale[1] = scaleY;
        cam->scale[2] = scaleZ;
        cam->scaleCenter[0] = x;
        cam->scaleCenter[1] = y;
        cam->scaleCenter[2] = z;
    }
}

void MsCameraResetScale(int id) {
    int r = MsCameraGetID(id);
    if (r == id) {
        MsCameraState *p = &g_MsCameras[(u8)r];
        p->scaleEnabled = 0;
    }
}

int Cam_IsMoving(int id, int which)
{
    MsCameraState *state;
    MsCameraTrack *rec;
    MsCameraArea *area;
    int ret = 0;
    int i;

    which &= 1;
    state = &g_MsCameras[id & 0xFF];
    rec = &state->rec[which];
    area = &rec->area[MsCameraFindTopSlot(id & 0xFF)];
    if (which == 1) {
        for (i = 0; i < 2; i++) {
            if (state->viewFade[i].total != 0) {
                ret = 1;
                break;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (rec->fade[i].total != 0) {
            ret = 1;
            break;
        }
    }
    if (rec->smoothing != 0) {
        ret |= 2;
    }
    if (area->mode == CAMERA_SPLINE_MOVE) {
        ret |= 4;
    }
    return ret;
}

int MsCameraResetMove(int id, int which) {
    MsCameraState *cam;
    MsCameraTrack *rec;
    int flag;
    int i;

    if (MsCameraGetID(id) == id) {
        flag = which & 8;
        cam = &g_MsCameras[id & 0xFF];
        which &= 1;
        rec = &cam->rec[which];
        if (which == 1) {
            for (i = 0; i < 2; i++) {
                cam->viewFade[i].total = 0;
            }
        }
        for (i = 0; i < 3; i++) {
            rec->fade[i].total = 0;
        }
        if (flag == 0) {
            MsCameraSetRect(id, which, rec->goal);
            if (which == 1) {
                MsCameraSetScrDpt(id, cam->goalScreenDepth);
                MsCameraSetRoll(id, cam->goalRoll);
            }
        }
    }
    return 0;
}

void *MsGetCameraMatrix(void) {
    return ms_camera_matrix;
}

void MsCopyCameraMatrix(void *dst) {
    sceVu0CopyMatrix(dst, ms_camera_matrix);
}

void Cam_GetPos(u32 id, int which, float *x, float *y, float *z) {
    MsCameraTrack *r = &g_MsCameraTracks[id & 0xFF].rec[which & 1];

    if (x != 0) {
        *x = r->point[0];
    }
    if (y != 0) {
        *y = r->point[1];
    }
    if (z != 0) {
        *z = r->point[2];
    }
}

void Cam_GetRefPos(u32 id, int which, float *x, float *y, float *z) {
    MsCameraTrack *r = &g_MsCameraTracks[id & 0xFF].rec[which & 1];

    if (x != 0) {
        *x = r->viewPoint[0];
    }
    if (y != 0) {
        *y = r->viewPoint[1];
    }
    if (z != 0) {
        *z = r->viewPoint[2];
    }
}

float MsCameraGetYaw(void) {
    float v;

    MsVectorRect2Polar(ms_camera_now->rec[0].point, ms_camera_now->rec[1].point, &v, 0, 0);
    return v;
}

void MsCameraGetPosNow(int which, float *out) {
    MsCameraTrack *r = &ms_camera_now->rec[which & 1];

    if (out != 0) {
        out[0] = r->point[0];
        out[1] = r->point[1];
        out[2] = r->point[2];
    }
}

float MsCameraGetRollNow(void) {
    return ms_camera_now->roll;
}

float MsCameraGetScrDpt(void) {
    return ms_camera_now->screenDepth;
}

ScriptSpline *MsCameraGetSplineAddress(int side)
{
    int id = ms_screen_now->camera;
    MsCameraState *cam = &g_MsCameras[id];
    MsCameraArea *area;

    side &= 1;
    area = &cam->rec[side].area[MsCameraFindTopSlot(id)];
    return area->obj;
}

void MsSetCameraMatrix(float depth, s32 flags, void *screen, void *camera, void *lookAt, void *eye) {
    s32 enabled;

    enabled = flags & 1;
    g_MsCameraMatrixOverride = enabled;
    if (enabled != 0) {
        sceVu0CopyMatrix(g_ScreenMatrix, screen);
        sceVu0CopyMatrix(ms_camera_matrix, camera);
        MMI_COPY_VEC_T0(&g_MsCameraOverridePoints[0], lookAt);
        MMI_COPY_VEC_T0(&g_MsCameraOverridePoints[1], eye);
        g_MsCameraOverrideDepth = depth;
    }
}

void MsCameraBlurIfCurrent(int id, int amount) {
    if (MsCameraGetID(id) == id) {
        Sg_Blur(amount);
    }
}

void MsCameraGetAngle(float *yaw, float *pitch, float *dist) {
    MsVectorRect2Polar(ms_camera_now->rec[0].point, ms_camera_now->rec[1].point, yaw, pitch, dist);
}

void MsSetNormalUpVector(Vec4 *p) {
    if (p != 0) {
        p->x = 0;
        p->y = -1.0f;
        p->z = 0;
        p->w = 1.0f;
    }
}

extern char g_MsCameraResetDebugFmt[];
int Cam_IsMoving(int id, int which);

int MsCameraReset(int id, int which) {
    int cur;
    MsCameraState *cam;
    MsCameraTrack *rec;
    struct MsCameraSlotParams *ent;
    MsCameraArea *area;

    printf(g_MsCameraResetDebugFmt, which, MsCameraGetID(id), id, Cam_IsMoving(id, which));
    cur = MsCameraGetID(id);
    if (cur == id) {
        int k = (cur & 0xFF00) >> 8;

        cam = &g_MsCameras[cur & 0xFF];
        rec = &cam->rec[which];
        ent = &cam->slotParams[k];
        area = &rec->area[k];
        MMI_COPY_VEC_T0(rec->point, area->savedPoint);
        MMI_COPY_VEC_T0(rec->goal, area->savedPoint);
        if (which == 1) {
            cam->goalRoll = ent->savedRoll;
            cam->roll = ent->savedRoll;
            cam->goalScreenDepth = ent->savedScreenDepth;
            cam->screenDepth = ent->savedScreenDepth;
        }
    }
    return 0;
}

void MsEffectCameraInit(void) {
    ms_effect_camera_flag = 0;
    g_MsEffectCameraDepth = 1024.0f;
    g_MsEffectCameraRoll = 0;
    MMI_SQ_ZERO(0x0, &g_MsEffectCameraLookAt);
    MMI_SQ_ZERO(0x0, &g_MsEffectCameraEye);
    MMI_SQ_ZERO(0x0, &g_MsEffectCameraUp);
    g_MsEffectCameraUp.f[1] = -1.0f;
}

void MsEffectCameraSet(float *lookAt, float *eye, float depth, float roll) {
    ms_effect_camera_flag = 1;
    if (lookAt != 0) {
        MMI_COPY_VEC_T0(&g_MsEffectCameraLookAt, lookAt);
    }
    if (eye != 0) {
        MMI_COPY_VEC_T0(&g_MsEffectCameraEye, eye);
    }
    g_MsEffectCameraDepth = depth;
    g_MsEffectCameraRoll = roll;
}

void MsEffectCameraReset(void) {
    ms_effect_camera_flag = 0;
}

int MsCameraMoveCalc(int is_ang, float *cur, R2Fade *fade, float start);

int MsScreenProcess(int idx)
{
    MsScreen *p;
    int c;
    int i;
    int j;
    float *cur;
    float *oth;
    float *v60;

    if (idx >= 3) {
        return 1;
    }
    p = &ms_screen[idx];
    if (p->active != 0) {
        c = p->camera;
#if !defined(FFX_BTL_LEGACY) || defined(FFX_TARGET_USA)
        MsCameraFindTopSlot(c);
#endif
        ms_screen_now = p;
        ms_camera_now = &g_MsCameras[c];
        for (i = 0; i < 2; i++) {
            cur = p->current[i];
            oth = p->current[1 - i];
            v60 = p->offset[i];
            MMI_COPY_VEC_T0(cur, p->base[i]);
            v60[0] = (oth[2] - (float)g_MsScreenWidth) * 0.5f;
            v60[1] = (oth[3] - (float)g_MsScreenHeight) * 0.5f;
            if (p->moveMode[i] != 0) {
                switch (p->moveMode[i]) {
                case 1:
                    cur[2] = oth[2];
                    cur[3] = oth[3];
                    break;
                case 2:
                    v60[0] = 0.0f;
                    v60[1] = 0.0f;
                    MMI_COPY_VEC_T0(cur, oth);
                    break;
                }
            }
            for (j = 0; j < 4; j++) {
                MsCameraMoveCalc(0, &p->current[i][j], &p->fade[i][j], p->target[i][j]);
            }
            if (p->moveMode[i] == 3) {
                cur[0] += ((float)g_MsScreenWidth - cur[2]) * 0.5f;
                cur[1] += ((float)g_MsScreenHeight - cur[3]) * 0.5f;
            }
        }
        for (j = 0; j < 2; j++) {
            if (p->shake[j].mode != 0) {
                float *phase = &p->shakePhase[j];
                MsCameraShakeProcess(&p->shake[j], &p->shakeOffset[j], *phase);
                *phase += p->shakeStep[j];
            }
        }
        for (i = 0; i < 2; i++) {
            cur = p->current[i];
            v60 = p->offset[i];
            for (j = 0; j < 4; j++) {
                cur[j] = (float)(int)cur[j];
            }
            v60[0] = (float)(int)v60[0];
            v60[1] = (float)(int)v60[1];
        }
        if (ms_effect_camera_flag != 0) {
            MsScreenMatrix(g_ScreenMatrix, p);
            MsCameraMatrix(ms_camera_matrix, &g_MsEffectCameraEye, &g_MsEffectCameraLookAt, &g_MsEffectCameraUp, g_MsEffectCameraRoll);
        } else if (g_MsCameraMatrixOverride == 0) {
            MsScreenMatrix(g_ScreenMatrix, p);
            MsCameraMatrix(ms_camera_matrix, &ms_camera_now->rec[1].viewPoint, &ms_camera_now->rec[0].viewPoint, ms_camera_now, ms_camera_now->roll);
        }
        if (ms_camera_now->focusSet != 0) {
            if (ms_screen_now->focusOn != ms_camera_now->focusOn || ms_screen_now->focusNear != ms_camera_now->focusRange[0] || ms_screen_now->focusFar != ms_camera_now->focusRange[1]) {
                ms_screen_now->focusOn = ms_camera_now->focusOn;
                ms_screen_now->focusNear = ms_camera_now->focusRange[0];
                ms_screen_now->focusFar = ms_camera_now->focusRange[1];
                Sg_SetFocus(0, ms_screen_now->focusNear);
                Sg_SetFocus(1, ms_screen_now->focusFar);
                Sg_EnFocus(ms_screen_now->focusOn);
            }
        }
        return 0;
    }
    return -1;
}

void MsSetScreenInfo(u32 idx, int active, int camera) {
    if (idx < 3) {
        ms_screen[idx].active = active;
        ms_screen[idx].camera = camera;
    }
}

void Cam_SetScreenCameraOn(u32 idx, int on) {
    if (idx < 3) {
        ms_screen[idx].active = on;
    }
}

void Cam_SetScreenCameraNo(u32 idx, int cameraNo) {
    if (idx < 3) {
        ms_screen[idx].camera = cameraNo;
    }
}

void MsSetScreenData(u32 idx, int x, int y, int width, int height, int drawTarget, int unused) {
    if (idx < 3) {
        MsScreen *p = &ms_screen[idx];

        p->base[0][0] = x;
        p->base[0][1] = y;
        p->base[0][2] = width;
        p->base[0][3] = height;
        MMI_COPY_VEC_T0(p->current[0], p->base[0]);
        p->drawTarget = drawTarget;
    }
}

void MsSetDrawData(u32 idx, int x, int y, int width, int height) {
    if (idx < 3) {
        MsScreen *p = &ms_screen[idx];

        p->base[1][0] = x;
        p->base[1][1] = y;
        p->base[1][2] = width;
        p->base[1][3] = height;
        MMI_COPY_VEC_T0(p->current[1], p->base[1]);
    }
}

int MsGetScreenData(int *x, int *y, int *w, int *h, s32 *unused) {
    if (x != 0) {
        *x = ms_screen_now->current[0][0];
    }
    if (y != 0) {
        *y = ms_screen_now->current[0][1];
    }
    if (w != 0) {
        *w = ms_screen_now->current[0][2];
    }
    if (h != 0) {
        *h = ms_screen_now->current[0][3];
    }
    return ms_screen_now->drawTarget;
}

void MsGetDrawData(int *x, int *y, int *w, int *h) {
    if (x) {
        *x = ms_screen_now->current[1][0];
    }
    if (y) {
        *y = ms_screen_now->current[1][1];
    }
    if (w) {
        *w = ms_screen_now->current[1][2];
    }
    if (h) {
        *h = ms_screen_now->current[1][3];
    }
}

void MsScreenMoveReset(u32 idx, int rect) {
    if (idx < 3) {
        MsScreen *p = &ms_screen[idx];
        R2Fade *s;
        int i;

        rect &= 1;
        s = p->fade[rect];
        for (i = 0; i < 4; i++) {
            s[i].mode = 0;
            s[i].total = 0;
            s[i].time = 0;
            p->base[rect][i] = p->current[rect][i];
        }
    }
}

int MsScreenMoveCheck(u32 idx, int rect) {
    MsScreen *p;
    R2Fade *s;
    int r = 0;
    int i;

    if (idx < 3) {
        rect &= 1;
        p = &ms_screen[idx];
        s = p->fade[rect];
        for (i = 0; i < 4; i++) {
            if (s[i].total != 0) {
                r++;
            }
        }
    }
    return r;
}

void MsScreenMove(u32 idx, int rect, int frames, int mode) {
    if (idx < 3) {
        MsScreen *p = &ms_screen[idx];
        R2Fade *s;
        int i;

        rect &= 1;
        s = p->fade[rect];
        for (i = 0; i < 4; i++) {
            s[i].mode = mode;
            s[i].total = frames;
            s[i].time = 0;
        }
        MMI_COPY_VEC_T0(p->target[rect], p->current[rect]);
    }
}

void MsScreenMoveAcc(u32 idx, int rect, int t0, int t1, int t2) {
    if (idx < 3) {
        MsScreen *p = &ms_screen[idx];
        R2Fade *s;
        int i;

        rect &= 1;
        s = p->fade[rect];
        for (i = 0; i < 4; i++) {
            s[i].mode = FADE_ACCEL;
            s[i].total = t0 + t1 + t2;
            s[i].time = 0;
            s[i].startDivisor = 0;
            s[i].t0 = t0;
            s[i].t1 = t1;
            s[i].t2 = t2;
        }
        MMI_COPY_VEC_T0(p->target[rect], p->current[rect]);
    }
}

void MsScreenOffset(float x, float y) {
    ms_screen_now->shakeOffset[0] = x;
    ms_screen_now->shakeOffset[1] = y;
}

void MsScreenOffsetID(int id, float x, float y) {
    if (MsCameraGetID(id) == id) {
        MsScreenOffset(x, y);
    }
}

void *MsGetScreenMatrix(void) {
    return g_ScreenMatrix;
}

void MsCopyScreenMatrix(void *dst) {
    sceVu0CopyMatrix(dst, g_ScreenMatrix);
}

void MsSetScreen(s32 index, float depth, float scaleX, float scaleY, float originX, float originY,
                 float minZ, float maxZ, float nearPlane, float farPlane) {
    MsScreen *scr;
    float range;

    if (index < 3) {
        scr = &ms_screen[index];
        scr->minZ = minZ;
        scr->maxZ = maxZ;
        scr->nearPlane = nearPlane;
        range = -nearPlane + farPlane;
        scr->depthOffset = ((-maxZ * nearPlane) + (minZ * farPlane)) / range;
        scr->depthScale = (farPlane * nearPlane * (-minZ + maxZ)) / range;
        scr->screenDepth = depth;
        scr->scaleX = scaleX;
        scr->scaleY = scaleY;
        scr->originX = originX;
        scr->originY = originY;
        scr->farPlane = farPlane;
    }
}

void MsScreenLinkSet(u32 idx, int rect, int mode) {
    if (idx < 3) {
        ms_screen[idx].moveMode[rect] = mode;
    }
}

#if !defined(FFX_BTL_LEGACY) || defined(FFX_TARGET_USA)
void MsScreenFocusReset(void) {
    int i;
    for (i = 0; i < 3; i++) {
        ms_screen[i].focusOn = -1;
    }
}
#endif

void MsScreenFocusResetAll(void) {
    int i;
    for (i = 0; i < 3; i++) {
        ms_screen[i].focusOn = -1;
    }
    Sg_EnFocus(0);
}

int MsGetChrBit(int id, int kind, int dead, int all);
void MsCameraSetBtl(u32 id, int which, int actor, int mode, int firstTarget, int secondTarget,
                    float heightScale, float yawOffset, float pitch, float distanceFactor) {
    if (MsCameraIDcheck(id) != 0) {
        /* Signed shift in the original slot lookup. */
        int sub = (int)(id & 0xFF00) >> 8;
        int idx;
        int ow;
        MsCameraTrack *rec;
        MsCameraTrack *other_rec;
        MsCameraArea *area;
        MsCameraArea *other_area;

        which &= 1;
        ow = (which == 0) ? 1 : 0;
        idx = id & 0xFF;
        rec = &g_MsCameraTracks[idx].rec[which];
        other_rec = &g_MsCameraTracks[idx].rec[ow];
        area = &rec->area[sub];
        other_area = &other_rec->area[sub];

        area->polar = 0;
        switch (mode) {
        case 0:
            area->mode = CAMERA_BATTLE_CENTER;
            break;
        case 1:
            area->mode = CAMERA_BATTLE_SCALE;
            break;
        case 2:
            area->mode = CAMERA_BATTLE_OFFSET;
            break;
        case 3:
            area->mode = CAMERA_BATTLE_POLAR_SCALE;
            area->polar = 1;
            break;
        case 4:
            area->mode = CAMERA_BATTLE_POLAR_OFFSET;
            area->polar = 1;
            break;
        }
        area->targetIds[0] = firstTarget;
        area->targetIds[1] = secondTarget;
        if (((id >> 16) & 0xF) == 5) {
            area->targetBits[0] = MsGetChrBit(actor, firstTarget, 1, 1);
            area->targetBits[1] = MsGetChrBit(actor, secondTarget, 1, 1);
        } else {
            area->targetBits[0] = firstTarget;
            area->targetBits[1] = secondTarget;
        }
        area->aim.heightScale = heightScale;
        if (mode != 0) {
            area->polarPoint[0] = yawOffset;
            area->polarPoint[1] = pitch;
            area->distanceFactor = distanceFactor;
        }
        area->point[0] = other_rec->otherPoint[0];
        area->point[1] = other_rec->otherPoint[1];
        area->point[2] = other_rec->otherPoint[2];
        area->captureYaw = 1;
        area->savedYaw = 0.0f;
        if (MsCameraGetID(id) == id) {
            MsCamSetBtl(id, mode, rec, area, other_rec, other_area);
            MsSetCheckChange(id, which, 0, 0);
        }
    }
}

int MsGetChrInfo(int type, int bit, int id, float *out);

int MsCamSetBtl(u32 cameraId, int mode, MsCameraTrack *rec, MsCameraArea *area, MsCameraTrack *other_rec, MsCameraArea *other_area) {
    float sum_pos[4];
    float pos[2][4];
    float tmp[4];
    float ang;
    float sum_h;
    float sum_w;
    int cnt;
    int flag;
    float *src;
    float *dst;
    s16 *ids;
    s32 *bits;
    int i;

    if (other_area->polar == 1) {
        MsVectorPolar2Rect(other_rec->goal, other_rec->origin, other_rec->goalPolar[0], other_rec->goalPolar[1], other_rec->goalPolar[2]);
    }
    flag = BTL_INFO_ATEL;
    if (((cameraId >> 16) & 0xF) == 5) {
        flag = 0;
    }
    cnt = 0;
    sum_w = 0.0f;
    sum_h = 0.0f;
    ang = 0.0f;
    dst = rec->goal;
    src = area->point;
    ids = area->targetIds;
    bits = area->targetBits;
    for (i = 3; i >= 0; i--) {
        sum_pos[i] = 0.0f;
    }
    for (i = 0; i < 2; i++) {
        int id = ids[i];
        int bit = bits[i];
        if (id != -1) {
            float *p = pos[i];
            if (MsGetChrInfo(flag | BTL_INFO_ORIGIN_CENTER, bit, id, p) > 0) {
                cnt++;
                sum_pos[0] += p[0];
                sum_pos[1] += p[1];
                sum_pos[2] += p[2];
                MsGetChrInfo(flag | BTL_INFO_CAMERA_HEIGHT, bit, id, tmp);
                sum_h += tmp[0];
                MsGetChrInfo(flag | BTL_INFO_TARGET_DIRECTION, bit, id, tmp);
                ang += tmp[0];
                MsGetChrInfo(flag | BTL_INFO_CAMERA_WIDTH, bit, id, tmp);
                sum_w += tmp[0];
            }
        }
    }
    if (cnt > 0) {
        for (i = 0; i < 3; i++) {
            sum_pos[i] /= (float)cnt;
        }
        sum_w /= (float)cnt;
        sum_h /= (float)cnt;
        ang /= (float)cnt;
        for (i = 0; i < 3; i++) {
            dst[i] = sum_pos[i];
        }
        rec->goal[1] -= sum_h * area->aim.heightScale;
        if (mode != 0) {
            int ok = -1;
            if (cnt >= 2 && area->targetBits[0] != area->targetBits[1]) {
                MsVectorRect2Polar(pos[0], pos[1], &ang, 0, 0);
                ok = 0;
            }
            if (ok < 0 && other_area->mode == CAMERA_BATTLE_SCALE) {
                if ((area->targetBits[0] | area->targetBits[1]) == (other_area->targetBits[0] | other_area->targetBits[1])) {
                    ok = 1;
                }
            }
            if (flag != 0 && ok < 0 && rec->endpoint != 0) {
                if (rec->goal[0] != other_rec->goal[0] || rec->goal[2] != other_rec->goal[2]) {
                    MsVectorRect2Polar(dst, other_rec->goal, &ang, 0, 0);
                    ok = 0;
                }
            }
            if (ok != 0 && flag != 0) {
                if (area->captureYaw != 0) {
                    area->captureYaw = 0;
                    area->savedYaw = ang;
                } else {
                    ang = area->savedYaw;
                }
            }
            if (mode == 2 || mode == 4) {
                sum_w += area->distanceFactor * 10.0f;
            } else {
                sum_w *= area->distanceFactor;
            }
            if (area->polar == 0) {
                MsVectorPolar2Rect(sum_pos, 0, area->polarPoint[0] + ang, area->polarPoint[1], sum_w);
                for (i = 0; i < 3; i++) {
                    dst[i] += sum_pos[i];
                }
            } else {
                rec->goalPolar[0] = area->polarPoint[0] + ang;
                rec->goalPolar[1] = area->polarPoint[1];
                rec->goalPolar[2] = sum_w;
                MsVectorPolar2Rect(dst, rec->origin, rec->goalPolar[0], rec->goalPolar[1], rec->goalPolar[2]);
            }
        }
        for (i = 0; i < 3; i++) {
            src[i] = dst[i];
        }
    } else {
        for (i = 0; i < 3; i++) {
            dst[i] = src[i];
        }
    }
    rec->otherHeightOffset = 0.0f;
    return cnt;
}

void MsCameraShake(int id, int which, int mask, int mode, float step, int frames, int amplitude, int random) {
    int cur = MsCameraGetID(id);
    if (cur == id) {
        MsCameraState *u = &g_MsCameras[cur & 0xFF];
        MsCameraTrack *r;
        int i;
        which &= 1;
        r = &u->rec[which];
        for (i = 0; i < 3; i++) {
            if ((mask >> i) & 1) {
                MsShakeParam *e = &r->shake[i];
                e->mode = mode;
                e->rnd = random;
                e->prev = 0.0f;
                e->amp = amplitude;
                e->timer = frames;
                e->total = frames;
                r->shakePhase[i] = 0.0f;
                r->shakeStep[i] = step;
            }
        }
    }
}

void MsScreenShake(u32 idx, int mask, int mode, float step, int frames, int amplitude, int random) {
    if (idx < 3) {
        MsScreen *r = &ms_screen[idx];
        int i;
        for (i = 0; i < 2; i++) {
            if ((mask >> i) & 1) {
                MsShakeParam *e = &r->shake[i];
                e->mode = mode;
                e->rnd = random;
                e->prev = 0.0f;
                e->amp = amplitude;
                e->timer = frames;
                e->total = frames;
                r->shakePhase[i] = 0.0f;
                r->shakeStep[i] = step;
            }
        }
    }
}

#ifndef FFX_BTL_LEGACY
void MsScreenShake2(u32 idx, int mask, int mode, int steps, int frames, float velocity, int variation, float acceleration, int decay) {
    if (idx < 3 && frames != 0) {
        MsScreen *r = &ms_screen[idx];
        int i;
        for (i = 0; i < 2; i++) {
            if ((mask >> i) & 1) {
                MsShakeParam *e = &r->shake[i];
                e->steps = steps;
                e->mode = mode;
                e->timer = frames;
                e->total = frames;
                e->pos = 0.0f;
                e->startVelocity = velocity;
                e->variation = variation;
                e->startAcceleration = acceleration;
                if (variation < 0) {
                    velocity = -velocity;
                    variation = -variation;
                }
                if (variation != 0) {
                    float scale = 0x100 - (brnd(9) % variation);
                    velocity = velocity * scale * 0.00390625f;
                    acceleration = acceleration * scale * 0.00390625f;
                }
                e->vel = velocity;
                e->acc = acceleration;
                e->decay = decay;
            }
        }
    }
}
#endif

void MsCameraShakeProcess(MsShakeParam *s, float *out, float phase) {
    int r;
    float v;

    if (s->mode == 0) {
        return;
    }
    if (s->rnd == 0) {
        r = 0;
    } else {
        int m = brnd(9) % s->rnd;
        r = (s->rnd >> 1) - m;
    }
    switch (s->mode) {
    case 1:
        v = sinf(phase) * s->amp * (r + 32) * 0.03125f;
        if (s->total != 0) {
            *out = (v * s->timer) / s->total;
            if (--s->timer < 0) {
                s->mode = 0;
                *out = 0.0f;
            }
        }
        break;
    case 2:
        v = sinf(phase) * s->amp * (r + 32) * 0.03125f;
        if (s->total != 0) {
            *out = (v * (s->total - s->timer)) / s->total;
            if (--s->timer < 0) {
                s->mode = 0;
                *out = 0.0f;
            }
        }
        break;
    case 3:
        v = (sinf(phase) + cosf(phase + 0.3)) * 0.5f * s->amp * (r + 32) * 0.03125f;
        if (s->total != 0) {
            *out = (v * s->timer) / s->total;
            if (--s->timer < 0) {
                s->mode = 0;
                *out = 0.0f;
            }
        }
        break;
    case 4:
        v = (sinf(phase) + cosf(phase + 0.3)) * 0.5f * s->amp * (r + 32) * 0.03125f;
        if (s->total != 0) {
            *out = (v * (s->total - s->timer)) / s->total;
            if (--s->timer < 0) {
                s->mode = 0;
                *out = 0.0f;
            }
        }
        break;
    case 5: {
        int k = brnd(9) & 0xF;
        v = (sinf(phase) + cosf(phase + 0.1)) * 0.5f * s->amp * (r + 32) * 0.03125f;
        if (s->total != 0) {
            if ((s->timer & 1) || k == 0) {
                v = s->prev * 0.5f;
            }
            *out = (v * s->timer) / s->total;
            s->prev = v;
            if (--s->timer < 0) {
                s->mode = 0;
                *out = 0.0f;
            }
        }
        break;
    }
    case 6: {
        int k = brnd(9) & 0xF;
        v = (sinf(phase) + cosf(phase + 0.1)) * 0.5f * s->amp * (r + 32) * 0.03125f;
        if (s->total != 0) {
            if ((s->timer & 1) || k == 0) {
                v = s->prev * 0.5f;
            }
            *out = (v * (s->total - s->timer)) / s->total;
            s->prev = v;
            if (--s->timer < 0) {
                s->mode = 0;
                *out = 0.0f;
            }
        }
        break;
    }
    case 7:
        v = sinf(phase) * s->amp * (r + 32) * 0.03125f;
        if (s->total != 0) {
            *out = v;
            if (--s->timer < 0 && s->total > 0) {
                s->mode = 0;
                *out = 0.0f;
            }
        }
        break;
    case 8: {
        double d = sinf(phase);
        v = (d + cos(phase + 0.1)) * 0.5f * s->amp * (r + 32) * 0.03125f;
        if (s->total != 0) {
            *out = v;
            if (--s->timer < 0 && s->total > 0) {
                s->mode = 0;
                *out = 0.0f;
            }
        }
        break;
    }
#ifndef FFX_BTL_LEGACY
    case 9:
        if (s->total != 0) {
            int i;
            for (i = 0; i < s->steps; i++) {
                float a = s->acc;
                s->pos += s->vel;
                if (s->pos > 0.0) {
                    a = -a;
                }
                s->vel += a;
            }
            v = s->pos;
            switch (s->decay) {
            case 1:
                v = (v * s->timer) / s->total;
                break;
            case 2:
                v = (v * (s->total - s->timer)) / s->total;
                break;
            }
            *out = v;
            if (--s->timer < 0 && s->total > 0) {
                s->mode = 0;
                *out = 0.0f;
            }
        }
        break;
#endif
    }
}

void MsCameraResetShake(int id, int which) {
    int cur = MsCameraGetID(id);
    if (cur == id) {
        int i;
        MsCameraState *u = &g_MsCameras[cur & 0xFF];
        MsCameraTrack *r;
        which &= 1;
        r = &u->rec[which];
        for (i = 0; i < 3; i++) {
            r->shake[i].mode = 0;
            r->shakeOffset[i] = 0.0f;
        }
    }
}

void MsScreenResetShake(u32 idx) {
    int j;
    MsScreen *r;

    if (idx < 3) {
        r = &ms_screen[idx];
        for (j = 0; j < 2; j++) {
            r->shake[j].mode = 0;
            r->shakeOffset[j] = 0.0f;
        }
    }
}

#ifndef FFX_PARTIAL_EE
/* Initial dimensions of the PAL viewport before MsScreenInit. */
int g_MsScreenWidth PAL_DATA("ms_screen_width") = 512;
int g_MsScreenHeight PAL_DATA("ms_screen_height") = 416;

/* MsScreenProcess writes one matrix of four vectors to each destination.
 * The public matrix accessors also expose these as byte buffers. */
u8 g_ScreenMatrix[sizeof(float[4][4])] PAL_DATA("ms_screen_matrix") = { 0 };
u8 ms_camera_matrix[sizeof(float[4][4])] PAL_DATA("ms_camera_matrix") = { 0 };
s32 g_MsCameraMatrixOverride PAL_DATA("ms_matrix_override") = 0;

/* MsCameraInit clears each screen and camera separately. The movie depth
 * belongs to screen zero. g_MsCameraTracks addresses the rec pair of the
 * first camera and advances by the full MsCameraState stride. */
MsScreen ms_screen[3] PAL_DATA("ms_screens") = { 0 };
MsScreen *ms_screen_now PAL_DATA("ms_current_screen") = 0;
MsCameraState g_MsCameras[3] PAL_DATA("ms_cameras") = { 0 };
MsCameraState *ms_camera_now PAL_DATA("ms_current_camera") = 0;
s32 ms_effect_camera_flag PAL_DATA("ms_effect_camera_flag") = 0;
float g_MsEffectCameraDepth PAL_DATA("ms_effect_camera_depth") = 0.0f;
int g_MsCameraPriorityMask PAL_DATA("ms_camera_priority") = 0;
#endif
