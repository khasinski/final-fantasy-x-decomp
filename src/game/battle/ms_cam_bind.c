/* tu_096 0x153ea0-0x1543e0: low; ~Ms (config/tu_map.tsv) */
/* Hands out cameras to ATEL scripts. It keeps one camera handle for each of four kinds and three cameras, asks
 * ms_camera.c for it on first use and stores it in the work area of the script actor. Kinds 2 and 3 are the battle
 * cameras; one call frees them all. The camera script functions in ms_cam_cmd.c, ms_cam_cmd_target.c, ms_cam_cmd_screen.c
 * and ms_cam_cmd_spline.c use it to find their camera. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"

void MsAtelCameraInit(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        g_MsAtelCameraIdKind1[i] = 0;
        g_MsAtelCameraIdKind0[i] = 0;
        g_MsAtelCameraIdKind2[i] = 0;
        g_MsAtelCameraIdKind3[i] = 0;
    }
}

int MsAtelGetCameraID(int a, int kind, u32 i)
{
    int *p;
    int h = 0;

    if (i < 3) {
        switch (kind) {
        case 0:
            p = &g_MsAtelCameraIdKind0[i];
            if (*p == 0) {
                *p = MsCameraGet(a, i, 3);
            }
            h = *p;
            break;
        case 1:
            p = &g_MsAtelCameraIdKind1[i];
            if (*p == 0) {
                *p = MsCameraGet(a, i, 1);
            }
            h = *p;
            break;
        case 2:
            p = &g_MsAtelCameraIdKind2[i];
            if (*p == 0) {
                *p = MsCameraGet(a, i, 5);
            }
            h = *p;
            break;
        case 3:
            p = &g_MsAtelCameraIdKind3[i];
            if (*p == 0) {
                *p = MsCameraGet(a, i, 7);
            }
            h = *p;
            break;
        }
    }
    return h;
}

void MsAtelFreeCameraID(int kind, u32 i)
{
    if (i < 3) {
        switch (kind) {
        case 0:
            MsCameraFree(g_MsAtelCameraIdKind0[i]);
            g_MsAtelCameraIdKind0[i] = 0;
            break;
        case 1:
            MsCameraFree(g_MsAtelCameraIdKind1[i]);
            g_MsAtelCameraIdKind1[i] = 0;
            break;
        case 2:
            MsCameraFree(g_MsAtelCameraIdKind2[i]);
            g_MsAtelCameraIdKind2[i] = 0;
            break;
        case 3:
            MsCameraFree(g_MsAtelCameraIdKind3[i]);
            g_MsAtelCameraIdKind3[i] = 0;
            break;
        }
    }
}

void MsAtelResetMoveCameraID(int kind)
{
    int i;

    switch (kind) {
    case 0:
        for (i = 0; i < 3; i++) {
            MsCameraResetMove(g_MsAtelCameraIdKind0[i], 0);
            MsCameraResetMove(g_MsAtelCameraIdKind0[i], 1);
        }
        break;
    case 1:
        for (i = 0; i < 3; i++) {
            MsCameraResetMove(g_MsAtelCameraIdKind1[i], 0);
            MsCameraResetMove(g_MsAtelCameraIdKind1[i], 1);
        }
        break;
    case 2:
        for (i = 0; i < 3; i++) {
            MsCameraResetMove(g_MsAtelCameraIdKind2[i], 0);
            MsCameraResetMove(g_MsAtelCameraIdKind2[i], 1);
        }
        break;
    case 3:
        for (i = 0; i < 3; i++) {
            MsCameraResetMove(g_MsAtelCameraIdKind3[i], 0);
            MsCameraResetMove(g_MsAtelCameraIdKind3[i], 1);
        }
        break;
    }
}

int MsAtelGetCamera(Actor *a, int kind, int i)
{
    int *h = AtelGetCameraWorkAdrs(a);

    if (*h == 0) {
        if (kind == 0) {
            kind = AtelGetEventMapCameraId() == AtelGetActorId(a);
        }
        *h = MsAtelGetCameraID(5, kind, i);
    }
    return *h;
}

int MsBindCamera(Actor *a, int kind, int i)
{
    int r = 0;

    switch (kind) {
    case 0:
    case 1:
    case 2:
    case 3:
        r = MsAtelGetCamera(a, kind, i);
        break;
    }
    return r;
}

void MsBindOffCamera(Actor *a)
{
    int *w = AtelGetCameraWorkAdrs(a);
    int h = *w;
    int i;

    if (h != 0) {
        for (i = 0; i < 3; i++) {
            if (h == g_MsAtelCameraIdKind1[i]) {
                g_MsAtelCameraIdKind1[i] = 0;
            }
            if (h == g_MsAtelCameraIdKind0[i]) {
                g_MsAtelCameraIdKind0[i] = 0;
            }
            if (h == g_MsAtelCameraIdKind2[i]) {
                g_MsAtelCameraIdKind2[i] = 0;
            }
            if (h == g_MsAtelCameraIdKind3[i]) {
                g_MsAtelCameraIdKind3[i] = 0;
            }
        }
        MsCameraFree(h);
        *w = 0;
    }
}

void MsBattleCameraFree(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        MsAtelFreeCameraID(2, i);
        MsAtelFreeCameraID(3, i);
    }
#if !defined(FFX_BTL_LEGACY) || defined(FFX_TARGET_USA)
    MsScreenFocusReset();
#endif
}
