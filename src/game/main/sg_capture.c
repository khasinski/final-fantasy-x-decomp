/* tu_036 0x11f8d0-0x11fc58: low; ~Sg (config/tu_map.tsv) */
/* Control of the screen captures in debug mode. A capture is requested by a pad button in sg_camera.c, or by the
 * debug script functions c004 and c005; the latter captures every frame. Sg_Capture, called at the end of each frame
 * by the main loop, builds the file name from user name, capture number and time and lets util.c write the
 * picture. The debug display can be hidden for it. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_motion_names.h"

void Sg_CaptureToFile(char *);

s32 Sg_CaptureGetGuiHide(void)
{
    s32 r = 0;

    if (g_SgCaptureFramesLeft != 0) {
        r = g_SgCaptureGuiHide != 0;
    }
    return r;
}

void Sg_CaptureEnable(void)
{
    g_SgCaptureFramesLeft = 1;
    g_SgCaptureGuiHide = 1 - (g_SgCaptureGui & 1);
    g_SgCaptureDelay = 3;
    g_SgCaptureId = 0;
    g_SgCaptureContinuous = 0;
    g_SgCaptureTimestamp[0] = g_SgCaptureTimePart0;
    g_SgCaptureTimestamp[1] = g_SgCaptureTimePart1;
    g_SgCaptureTimestamp[2] = g_SgCaptureTimePart2;
    g_SgCaptureTimestamp[3] = g_SgCaptureTimePart3;
    g_SgCaptureTimestamp[4] = g_SgCaptureTimePart4;
}

void Sg_CaptureEnable_Kari(int a, int b)
{
    if (b != 0) {
        g_SgCaptureId = a;
        g_SgCaptureFramesLeft = b;
        g_SgCaptureGuiHide = 1;
        g_SgCaptureDelay = 3;
        g_SgCaptureContinuous = 0;
        g_SgCaptureCounter = 0;
        g_SgCaptureTimestamp[0] = g_SgCaptureTimePart0;
        g_SgCaptureTimestamp[1] = g_SgCaptureTimePart1;
        g_SgCaptureTimestamp[2] = g_SgCaptureTimePart2;
        g_SgCaptureTimestamp[3] = g_SgCaptureTimePart3;
        g_SgCaptureTimestamp[4] = g_SgCaptureTimePart4;
    }
}

void Sg_CaptureEnable_KariOn(int v)
{
    g_SgCaptureId = v;
    g_SgCaptureFramesLeft = 1;
    g_SgCaptureGuiHide = 1;
    g_SgCaptureContinuous = 1;
    g_SgCaptureCounter = 0;
    g_SgCaptureTimestamp[0] = g_SgCaptureTimePart0;
    g_SgCaptureTimestamp[1] = g_SgCaptureTimePart1;
    g_SgCaptureTimestamp[2] = g_SgCaptureTimePart2;
    g_SgCaptureTimestamp[3] = g_SgCaptureTimePart3;
    g_SgCaptureTimestamp[4] = g_SgCaptureTimePart4;
}

void Sg_CaptureEnable_KariOff(void)
{
    g_SgCaptureFramesLeft = 0;
}

extern s32 g_SgCaptureNeedMkdir;
extern char g_SgCaptureMkdirCmdFmt[];
extern char g_SgCaptureChmodCmdFmt[];
extern char g_SgCaptureUserPathFmt[];
extern char g_SgCapturePathFmt[];
#ifdef FFX_TARGET_OPM
extern char g_SgCaptureCmdFmt[], g_SgCaptureContinuousFmt[], g_SgCaptureFileFmt[];
void DebugPrintf(char *fmt, ...);
#endif
s32 Sg_Capture(void) {
    char buf[0x200];

    if (g_SgCaptureFramesLeft == 0) {
        return 0;
    }
    if (Sg_GetUserName() != 0) {
        if (g_SgCaptureNeedMkdir != 0) {
            sprintf(buf, g_SgCaptureMkdirCmdFmt, Sg_GetUserName());
#ifdef FFX_TARGET_OPM
            DebugPrintf(g_SgCaptureCmdFmt, buf);
#endif
            Sg_HostShell(buf, buf);
            sprintf(buf, g_SgCaptureChmodCmdFmt, Sg_GetUserName());
#ifdef FFX_TARGET_OPM
            DebugPrintf(g_SgCaptureCmdFmt, buf);
#endif
            Sg_HostShell(buf, buf);
            g_SgCaptureNeedMkdir = 0;
        }
        sprintf(buf, g_SgCaptureUserPathFmt, Sg_GetUserName(), g_SgCaptureId, g_SgCaptureTimestamp[0], g_SgCaptureTimestamp[1], g_SgCaptureTimestamp[2], g_SgCaptureTimestamp[3], (s32) g_SgCaptureTimestamp[4], g_SgCaptureCounter);
    } else {
        sprintf(buf, g_SgCapturePathFmt, g_SgCaptureId, (s32) g_SgCaptureTimestamp[0], g_SgCaptureTimestamp[1], g_SgCaptureTimestamp[2], g_SgCaptureTimestamp[3], g_SgCaptureTimestamp[4], g_SgCaptureCounter);
    }
    if (g_SgCaptureContinuous != 0) {
#ifdef FFX_TARGET_OPM
        DebugPrintf(g_SgCaptureContinuousFmt, buf);
#endif
        Sg_CaptureToFile(buf);
        g_SgCaptureCounter += 1;
    } else if (g_SgCaptureDelay == 0) {
#ifdef FFX_TARGET_OPM
        DebugPrintf(g_SgCaptureFileFmt, buf);
#endif
        Sg_CaptureToFile(buf);
        g_SgCaptureCounter += 1;
        g_SgCaptureFramesLeft -= 1;
    } else {
        g_SgCaptureDelay -= 1;
    }
    return 1;
}

#ifndef FFX_PARTIAL_EE
/* A capture request sets the count. The first capture creates its directory. */
s32 g_SgCaptureFramesLeft PAL_DATA("sg_capture_frames") = 0;
s32 g_SgCaptureNeedMkdir PAL_DATA("sg_capture_mkdir") = 1;
#endif
