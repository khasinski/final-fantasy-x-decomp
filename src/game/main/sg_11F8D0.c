/* tu_036 0x11f8d0-0x11fc58: low; ~Sg (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_motion_names.h"

void Sg_CaptureToFile(char *);

s32 Sg_CaptureGetGuiHide(void)
{
    s32 r = 0;

    if (D_00307FE0 != 0) {
        r = g_SgCaptureGuiHide != 0;
    }
    return r;
}

void Sg_CaptureEnable(void)
{
    D_00307FE0 = 1;
    g_SgCaptureGuiHide = 1 - (g_SgCaptureGui & 1);
    g_SgCaptureDelay = 3;
    g_SgCaptureId = 0;
    D_00307FEC = 0;
    D_00580B10[0] = D_02004A28;
    D_00580B10[1] = D_02004A2C;
    D_00580B10[2] = D_02004A1C;
    D_00580B10[3] = D_02004A20;
    D_00580B10[4] = D_02004A24;
}

void Sg_CaptureEnable_Kari(int a, int b)
{
    if (b != 0) {
        g_SgCaptureId = a;
        D_00307FE0 = b;
        g_SgCaptureGuiHide = 1;
        g_SgCaptureDelay = 3;
        D_00307FEC = 0;
        g_SgCaptureCounter = 0;
        D_00580B10[0] = D_02004A28;
        D_00580B10[1] = D_02004A2C;
        D_00580B10[2] = D_02004A1C;
        D_00580B10[3] = D_02004A20;
        D_00580B10[4] = D_02004A24;
    }
}

void Sg_CaptureEnable_KariOn(int v)
{
    g_SgCaptureId = v;
    D_00307FE0 = 1;
    g_SgCaptureGuiHide = 1;
    D_00307FEC = 1;
    g_SgCaptureCounter = 0;
    D_00580B10[0] = D_02004A28;
    D_00580B10[1] = D_02004A2C;
    D_00580B10[2] = D_02004A1C;
    D_00580B10[3] = D_02004A20;
    D_00580B10[4] = D_02004A24;
}

void Sg_CaptureEnable_KariOff(void)
{
    D_00307FE0 = 0;
}

extern s32 D_00307FF4;
extern char D_00569E48[];
extern char D_00569E70[];
extern char D_00569EA0[];
extern char D_00569EE0[];
s32 Sg_Capture(void) {
    char buf[0x200];

    if (D_00307FE0 == 0) {
        return 0;
    }
    if (Sg_GetUserName() != 0) {
        if (D_00307FF4 != 0) {
            func_002F0008(buf, D_00569E48, Sg_GetUserName());
            func_202CF08(buf, buf);
            func_002F0008(buf, D_00569E70, Sg_GetUserName());
            func_202CF08(buf, buf);
            D_00307FF4 = 0;
        }
        func_002F0008(buf, D_00569EA0, Sg_GetUserName(), g_SgCaptureId, D_00580B10[0], D_00580B10[1], D_00580B10[2], D_00580B10[3], (s32) D_00580B10[4], g_SgCaptureCounter);
    } else {
        func_002F0008(buf, D_00569EE0, g_SgCaptureId, (s32) D_00580B10[0], D_00580B10[1], D_00580B10[2], D_00580B10[3], D_00580B10[4], g_SgCaptureCounter);
    }
    if (D_00307FEC != 0) {
        Sg_CaptureToFile(buf);
        g_SgCaptureCounter += 1;
    } else if (g_SgCaptureDelay == 0) {
        Sg_CaptureToFile(buf);
        g_SgCaptureCounter += 1;
        D_00307FE0 -= 1;
    } else {
        g_SgCaptureDelay -= 1;
    }
    return 1;
}
