/* tu_029 0x11a538-0x11ba20: low; ~Sg (config/tu_map.tsv) */
/* Start and main loop of the game: Sg_Main sets up the hardware and all modules, then runs one frame after the other.
 * A frame reads the pads, runs battle, menu, camera, characters and effects, draws map, characters, effects and
 * menus, and swaps the screen buffers. The file also holds the switches that turn parts of this on and off, the
 * screen size and double buffer, and the time counters of the frame. */
#define g_SgEffectMatrix _hdr_g_SgEffectMatrix
#include "common.h"
#include "ffx/gs_psm.h"
#include "ffx/effect_overlay.h"
#include "ffx/dma_channel.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/chr_motion_names.h"
#undef g_SgEffectMatrix

extern s8 g_SgEffectMatrix;
void MsCameraProcess(void);
void MsEffectProcess(int);
void Sg_SetDBuffDc(int);
void AtelDrawSemiTrans_thunk(void);
int TkSyncV(s32);

SgDBuffDc *Sg_GetDBuffDC(s32 *frameCount)
{
    if (frameCount != 0) {
        *frameCount = g_SgFrameCount;
    }
    return &g_SgDBuffDc;
}

s32 Sg_GetScreenWidth(void)
{
    return g_SgScreenWidth;
}

s32 Sg_GetScreenHeight(void)
{
    return g_SgScreenHeight;
}

s8 Sg_GetDispMode(void)
{
    return g_SgDispMode;
}

void Sg_SetScreenWH(s32 width, s32 height)
{
    g_SgScreenWidth = width;
    g_SgScreenHeight = height;
}

void Sg_SetDispMode(s8 mode)
{
    g_SgDispMode = mode;
}

void Sg_SetDispModeBef(s8 mode)
{
    g_SgDispModeBef = mode;
}

void Sg_SetMovieGomiAvoid(int on)
{
    g_SgMovieGomiAvoid = on;
}

extern s16 g_SgScreenSizeTable[];
void Sg_SetDBuffDc(int side)
{
  int odd;
  int ztest = 3;
#ifdef FFX_TARGET_JP
  enum { dy = 0xE };
#else
  int dy = 0xE;
#endif
  int w;
  int h;
  u32 fbp;
  u32 fbp0;
  unsigned short zbp;
#ifndef FFX_TARGET_JP
  if (FFXGetVideoMode() == 1)
  {
    dy = 0x34;
  }
#endif
  Sg_SetScreenWH(g_SgScreenSizeTable[g_SgDispMode * 2], g_SgScreenSizeTable[(g_SgDispMode * 2) + 1]);
  if (g_SgDispMode != 0)
  {
    ztest = 0;
  }
  w = g_SgScreenWidth;
  h = g_SgScreenHeight;
  /* DEBT(FAKE): both arms are equal and fbp0 is always 0. Retail keeps this 0 in a register; a plain `fbp0 = 0` becomes a
     constant, equal arms are merged only after fbp0 has its register. */
  if (ztest)
  {
    fbp0 = 0;
    fbp = (w * h) / 2048;
  }
  else
  {
    fbp0 = 0;
    fbp = (w * h) / 2048;
  }
  odd = side & 1;
  if (odd)
  {
    sceGsSetDefDispEnv(&g_SgDBuffDc.disp[0], SCE_GS_PSMCT24, w, h, 0, dy);
    g_SgDBuffDc.disp[0].dispfb.bits.FBP = fbp0;
  }
  else
  {
    sceGsSetDefDispEnv(&g_SgDBuffDc.disp[1], SCE_GS_PSMCT24, w, h, 0, dy);
    g_SgDBuffDc.disp[1].dispfb.bits.FBP = fbp;
  }
  if (!odd)
  {
    g_SgDBuffDc.page[0].tag.NLOOP = 16;
    g_SgDBuffDc.page[0].tag.EOP = 1;
    g_SgDBuffDc.page[0].tag.NREG = 1;
    g_SgDBuffDc.page[0].tag.PRE = 0;
    g_SgDBuffDc.page[0].tag.REGS0 = 0xE;
    sceGsSetDefDrawEnv(&g_SgDBuffDc.page[0].draw[0], SCE_GS_PSMCT24, w, h, ztest, SCE_GS_PSMZ24);
    sceGsSetDefDrawEnv2(&g_SgDBuffDc.page[0].draw[1], SCE_GS_PSMCT24, w, h, ztest, SCE_GS_PSMZ24);
    g_SgDBuffDc.page[0].draw[1].bits.frame.FBP = fbp;
    g_SgDBuffDc.page[0].draw[0].bits.frame.FBP = fbp;
    zbp = Sg_VramGetAddrZ() / 2048;
    g_SgDBuffDc.page[0].draw[1].bits.zbuf.ZBP = zbp;
    g_SgDBuffDc.page[0].draw[0].bits.zbuf.ZBP = zbp;
  }
  else
  {
    g_SgDBuffDc.page[1].tag.NLOOP = 16;
    g_SgDBuffDc.page[1].tag.EOP = 1;
    g_SgDBuffDc.page[1].tag.NREG = 1;
    g_SgDBuffDc.page[1].tag.PRE = 0;
    g_SgDBuffDc.page[1].tag.REGS0 = 0xE;
    sceGsSetDefDrawEnv(&g_SgDBuffDc.page[1].draw[0], SCE_GS_PSMCT24, w, h, ztest, SCE_GS_PSMZ24);
    sceGsSetDefDrawEnv2(&g_SgDBuffDc.page[1].draw[1], SCE_GS_PSMCT24, w, h, ztest, SCE_GS_PSMZ24);
    g_SgDBuffDc.page[1].draw[1].bits.frame.FBP = 0;
    g_SgDBuffDc.page[1].draw[0].bits.frame.FBP = 0;
    zbp = Sg_VramGetAddrZ() / 2048;
    g_SgDBuffDc.page[1].draw[1].bits.zbuf.ZBP = zbp;
    g_SgDBuffDc.page[1].draw[0].bits.zbuf.ZBP = zbp;
  }
}


s8 Sg_EnableCalcMap(s32 on)
{
    s8 old = g_SgEnableCalcMap;

    g_SgEnableCalcMap = on & 1;
    return old;
}

s8 Sg_EnableGetCalcMap(void)
{
    return g_SgEnableCalcMap;
}

s8 Sg_EnableCalcChr(s32 on)
{
    s8 old = g_SgEnableCalcChr;

    g_SgEnableCalcChr = on & 1;
    return old;
}

s8 Sg_EnableGetCalcChr(void)
{
    return g_SgEnableCalcChr;
}

s8 Sg_EnableCalcCam(s32 on)
{
    s8 old = g_SgEnableCalcCam;

    g_SgEnableCalcCam = on & 1;
    return old;
}

s8 Sg_EnableGetCalcCam(void)
{
    return g_SgEnableCalcCam;
}

s8 Sg_EnableDrawMap(s32 on)
{
    s8 old = g_SgEnableDrawMap;

    g_SgEnableDrawMap = on & 1;
    return old;
}

s8 Sg_EnableGetDrawMap(void)
{
    return g_SgEnableDrawMap;
}

s8 Sg_EnableDrawChr(s32 on)
{
    s8 old = g_SgEnableDrawChr;

    g_SgEnableDrawChr = on & 1;
    return old;
}

s8 Sg_EnableGetDrawChr(void)
{
    return g_SgEnableDrawChr;
}

s8 Sg_EnableDrawGui(s32 on)
{
    s8 old = g_SgEnableDrawGui;

    g_SgEnableDrawGui = on & 1;
    return old;
}

s8 Sg_EnableGetDrawGui(void)
{
    return g_SgEnableDrawGui;
}

s8 Sg_EnableDrawMenu(s32 on)
{
    s8 old = g_SgEnableDrawMenu;

    g_SgEnableDrawMenu = on & 1;
    return old;
}

s8 Sg_EnableGetDrawMenu(void)
{
    return g_SgEnableDrawMenu;
}

void func_0011AA80(int v) {
}

s8 Sg_GetMainScreenIndex(void)
{
    return g_SgMainScreenIndex;
}

void Sg_SetMapAlphaFast(int on)
{
    g_SgMapAlphaFast = on;
}

s8 Sg_GetMapAlphaFast(void)
{
    return g_SgMapAlphaFast;
}

void Sg_SetResource9(s32 on)
{
    g_SgResource9 = on & 0x1;
}

s8 Sg_GetResource9(void)
{
    return g_SgResource9;
}

void Sg_SetEnableChDrawMain(s8 on)
{
    g_SgEnableChDrawMain = on;
}

s8 Sg_GetEnableChDrawMain(void)
{
    return g_SgEnableChDrawMain;
}

s32 Sg_ToggleResource9(void)
{
    g_SgResource9 = (g_SgResource9 + 1) & 1;
    Sg_RegStoreResource9(g_SgResource9);
    return 1 - g_SgResource9;
}

void Sg_ToggleTkAnti(void)
{
    g_SgTkAnti = ((u8)g_SgTkAnti + 1) & 1;
}

s8 Sg_EnableGetTkAnti(void)
{
    return g_SgTkAnti;
}

s8 Sg_EnableTkAnti(s32 on)
{
    s8 old = g_SgTkAnti;

    g_SgTkAnti = on & 1;
    return old;
}

void Sg_EffectRoutineEnable(s8 on)
{
    g_SgEffectRoutineEnable = on;
}

void Sg_ToggleEffectMatrix(void)
{
    g_SgEffectMatrix = (g_SgEffectMatrix + 1) & 1;
}

void Sg_SetPause(s8 on)
{
    g_SgPause = on;
}

s8 Sg_GetPause(void)
{
    return g_SgPause;
}

void Counters_Snapshot(void)
{
    g_SgCounters.counters[0] += T0_COUNT;
    g_SgCountersSnapshot = g_SgCounters;
}

s32 Sg_GetFukaTotal(int unused)
{
    return g_SgCountersSnapshot.counters[0];
}

void Sg_ClearCounters(void)
{
    memset(&g_SgCounters, 0, sizeof(g_SgCounters));
    T0_COUNT = 0;
}

s32 Sg_GetVif1IntrTime(void)
{
    return g_SgVif1IntrTime;
}

s32 Sg_GetFuka(int i)
{
    return g_SgCountersSnapshot.counters[i];
}

void Sg_StoreVif1IntrTime(void)
{
    g_SgVif1IntrTime = g_SgCounters.counters[0] + *(volatile s32 *)0x10000800; /* volatile: EE T1_COUNT (HW MMIO) */
}

s32 Counters_Flush(int i)
{
    u32 t = T0_COUNT;

    g_SgCounters.counters[0] += t;
    if (i != -1) {
        g_SgCounters.counters[i] += t;
    }
    T0_COUNT = 0;
    return 0;
}

s32 Sg_SetKeepFps(int mode)
{
    s8 old = g_SgKeepFps;
    g_SgKeepFps = mode;
    return old;
}

int Sg_GetKeepFps(void)
{
    return g_SgKeepFps;
}

float Sg_GetFrameStepScale(void)
{
    return g_SgFrameStepScale;
}

s32 Sg_GetFrameStepFixed(void)
{
    return g_SgFrameStepFixed;
}

void Sg_SyncVCallback(void)
{
    g_SgVCount++;
    g_SgVCount2++;
    TkScanControler();
    if (ffx_debugmode) {
        func_20318A8();
    }
}

void Ch_ChrMemHeapSet();
void Ch_InitAll();
void MsBattleInit();
void MsDebugInfoRead();
void Sg_DebugFill(s32);
void Sg_InitAll();
void Sg_PlayerInitAll();
void TkSg_IOPInit();
void Sg_SetScreenCenter(s32, s32);
void Sg_IdInitAll();
void Sg_MapInitAll();
void TkInit();
void MovieSysInit();
void MsScreenInit(s32, s32);
void pppOtListInit();
void op_loop_ffx_before();
s32 SsInitIopSound(int unused);
void sceGsResetGraph(s32, s32, s32, s32);
void sceGsResetPath();
int sceDmaReset(s32);
void sceDevVu0Reset();
void sceDevVu1Reset();
void sceDevVif0Reset();
void sceVpu0Reset();
int scePadInit(s32);
void func_202C7C8();
void func_2031620();
void op_init_ffx();
void op_loop_ffx_after();
void yiInit();
extern DmaChannel *g_SgDmaVif0Chan;
extern DmaChannel *dmaVif1;
#ifdef FFX_TARGET_OPM
extern const s8 g_FFXPcFlag;
extern char g_SgProjectSoundPath[], g_SgMainRoutineMsg[];
s32 SsSetProjectBase(const char *path);
void DebugPrintf(char *fmt, ...);
#endif

void Sg_MainInit(void) {
    s32 videoMode;

    sceDevVif0Reset();
    sceDevVu0Reset();
    sceDevVu1Reset();
    sceVpu0Reset();
    sceDmaReset(1);
#if !defined(FFX_BTL_EARLY) || defined(FFX_TARGET_SEP28)
    MsBattleMemInit();
    MsDebugInfoRead();
#endif
#ifdef FFX_TARGET_JP
    videoMode = 2;
#else
    videoMode = FFXGetVideoMode() != 1 ? 2 : 3;
#endif
    sceGsResetGraph(0, 1, videoMode, 0);
    sceGsResetPath();
    dmaGif = sceDmaGetChan(2);
    g_SgDmaVif0Chan = sceDmaGetChan(0);
    dmaVif1 = sceDmaGetChan(1);
    sceGsSyncPath(0, 0);
    Sg_SetDispMode(0);
    sceGsResetGraph(0, 1, videoMode, 0);
    Sg_SetDBuffDc(1);
    Sg_SetDBuffDc(0);
    FlushCache(0);
    sceGsSwapDBuffDc(&g_SgDBuffDc, 0);
    Sg_DebugFill(-1);
    TkSg_IOPInit();
    SsInitIopSound(0);
#ifdef FFX_TARGET_OPM
    if (g_FFXPcFlag != 0) {
        SsSetProjectBase(g_SgProjectSoundPath);
    }
#endif
    Cache_Init();
    scePadInit(0);
    MovieSysInit();
#if defined(FFX_BTL_EARLY) && !defined(FFX_TARGET_SEP28)
    MsBattleMemInit();
#endif
    TkInit();
    Sg_InitAll();
    Ch_InitAll();
    Sg_MapInitAll();
    yiInit();
    MsScreenInit(0x200, 0x1A0);
    MsCameraInit();
    if (ffx_debugmode != 0) {
        func_2031620();
        func_202C7C8();
    }
    Sg_IdInitAll();
    Sg_PlayerInitAll();
    MsBattleInit();
    pppOtListInit();
    op_init_ffx();
    op_loop_ffx_before();
    op_loop_ffx_after();
    MsEffectInit();
    Ch_ChrMemHeapSet();
    Sg_SetExecSpecialSpeed(6);
    Sg_SetTkAntiEnable(1);
    Sg_EnableDrawMap(1);
    Sg_EnableDrawChr(1);
    Sg_EnableCalcMap(1);
    Sg_EnableCalcChr(1);
    Sg_EnableCalcCam(1);
    Sg_EnableDrawGui(1);
    Sg_EnableDrawMenu(1);
    Sg_SetMouseCameraEnable(1);
    Sg_EffectRoutineEnable(1);
    Sg_EnableTkAnti(1);
    func_0011AA80(0);
    Sg_SetResource9(1);
    Sg_SetEnableChDrawMain(1);
    Sg_GuiSetTextureAnim(1);
    Sg_SetPause(0);
#ifndef FFX_MSG_EARLY
    Sg_MenuSetReserve(-1);
#endif
    TkSetSyncVCallback(1, &Sg_SyncVCallback);
    Sg_SetMovieGomiAvoid(0);
    g_SgMainPrevCount = g_SgVCount;
    g_SgFrameCount = 0;
    TkSetupScene(ffx_debugmode != 0 ? 0 : 0x17);
    Sg_SetScreenCenter(0x100, 0xD0);
    EE_PROTO(s32 (*)(void), Sg_CalcScreenMatrix)(); /* a plain call at the end becomes a jump */
#ifdef FFX_TARGET_OPM
    if (ffx_debugmode != 0) {
        DebugPrintf(g_SgMainRoutineMsg);
    }
#endif
}

int Sg_MenuSetReserve(s32 id)
{
    g_SgMenuPendingId = id;
    g_SgMenuResult = -1;
    NO_RESULT;
}

s32 Sg_MenuGetResult(void)
{
    return g_SgMenuResult;
}

s32 Sg_MainCheckMenu(void)
{
    s32 result = 0;

    if (g_SgMenuPendingId != -1) {
        s32 count = g_SgVCount;

        g_SgMenuResult = TOMenuOpen(g_SgMenuPendingId);
        if (g_SgMenuResult == 0) {
            g_SgMainPrevCount = g_SgVCount = count + 1;
            result = 1;
        }
        g_SgMenuPendingId = -1;
    }
    if (g_SgPadPressed & 0x10) {
        Sg_MenuSetReserve(0);
    }
    return result;
}

void Sg_MainCalcRate(void)
{
    u32 diff = (g_SgVCount - g_SgMainPrevCount) << 7;

    g_SgFrameStepFixed = diff;
    g_SgFrameStepScale = (float)diff * (1.0f / 256.0f);
    g_SgMainPrevCount = g_SgVCount;
    if (Sg_GetCurExecFrames() != 1) {
        g_SgFrameStepFixed = 0x100;
        g_SgFrameStepScale = 1.0f;
    }
}

void Sg_MainDebug(int dummy)
{
    Sg_IdDrawMain();
    Counters_Flush(4);
    if (ffx_debugmode) {
        Sg_DbDraw();
        if (Sg_CaptureGetGuiHide() == 0 && g_SgEnableDrawGui != 0) {
            func_20318C8(dmaGif, Sg_PacketGetPtr());
            Sg_RegUpdate();
        }
        func_202A528();
        if (Sg_Capture() != 0) {
            *(int *)&dummy;
            Sg_SetTkAntiXYB(0, 1, 0x80);
        }
    }
}

void Sg_MainLoop(void)
{
    float m0[16];
    float m1[16];
    float v[4];
    int i, pass, ret, d;

    v[2] = 10.0f;
    v[1] = 10.0f;
    v[0] = 10.0f;
    Sg_ControlMain();
    if (Sg_MainCheckMenu() == 0) {
        Sg_MainCalcRate();
        Sg_ClearCounters();
        Ch_AllClearFlags24();
        for (i = 0; i < Sg_GetCurExecFrames(); i++) {
            Sg_ControlPlayer();
            MsBattleProcess();
            TkCtrl();
            TOControlMessageWindow();
            Counters_Flush(5);
            if (g_SgDispMode == 0) {
                op_loop_ffx_before();
                MsEffectProcess(EFFECT_BEFORE_CAMERA);
                Counters_Flush(0xB);
            }
            MsCameraProcess();
            if (g_SgDispMode == 0) {
                Yn_FieldProc();
                Counters_Flush(5);
            }
            if (g_SgEnableCalcChr != 0) {
                Ch_CalcMain();
            }
            Counters_Flush(2);
            Sg_CameraSetPlayer();
        }
        if (Sg_GetCurExecFrames() == 0) {
            MsEffectProcess(EFFECT_BEFORE_CAMERA);
            if (g_SgEnableCalcCam != 0) {
                Sg_CameraSetPlayer();
                MsCameraProcess();
            }
        }
        Counters_Flush(5);
        if (g_SgEnableCalcChr != 0) {
            Ch_CalcMiddle_Batch();
            Counters_Flush(2);
        }
        if (g_SgEnableDrawMap != 0 && g_SgResource9 != 0) {
            yiAnimMain();
            Counters_Flush(4);
        }
        g_SgDispModeBef = g_SgDispMode;
        MovieMainUpdate();
        Counters_Flush(7);
        Sg_SetDBuffDc(g_SgFrameCount);
        if (g_SgDispMode != 0) {
            Sg_DrawSetEnvironmentInitMovie();
        }
        if (g_SgDispMode == 0) {
            Sg_DrawSetEnvironmentInit();
            Yn_SetChadist();
            Sg_MFIFOReset();
            Sg_CalcCameraMatrix();
            for (pass = 0; pass < 2; pass++) {
                for (i = 0; (ret = MsScreenProcess(i)) <= 0; i++) {
                    if (ret != 0) {
                        continue;
                    }
                    d = MsGetScreenData(0, 0, 0, 0, 0);
                    if (d == 0 && pass == 0) {
                        continue;
                    }
                    if (d == 1 && pass != 0) {
                        continue;
                    }
                    if (d == 0) {
                        g_SgMainScreenIndex = i;
                    }
                    if ((s8)g_SgEffectMatrix != 0) {
                        pppEffectMatrixHookStub(m1, m0);
                    } else {
                        MsCopyCameraMatrix(m1);
                        MsCopyScreenMatrix(m0);
                        pppCameraMatrixHookStub(m1, m0);
                    }
                    yiSetScaleFactor(v);
                    yiSetScreenMatrix(m0);
                    yiSetCameraMatrix(m1);
                    Ch_SysSetCameraMatrix(m0);
                    Ch_SysSetScreenMatrix(m1);
                    Sg_DrawSetEnvironment(i);
                    Counters_Flush(3);
                    Sg_AccSetFrameMap();
                    if (g_SgEnableDrawMap != 0 && g_SgResource9 != 0) {
                        Sg_AccSetFrameChr();
                        yiDisp();
                        Counters_Flush(4);
                    }
                    if (g_SgMapAlphaFast != 0) {
                        if (g_SgEnableDrawMap != 0 && g_SgResource9 != 0) {
                            yiDisp2();
                            Counters_Flush(4);
                        }
                        if (g_SgEnableDrawChr != 0 && g_SgEnableChDrawMain != 0) {
                            Sg_AccDrawBG();
                            Ch_DrawMain();
                            Counters_Flush(2);
                        }
                    } else {
                        if (g_SgEnableDrawChr != 0 && g_SgEnableChDrawMain != 0) {
                            Sg_AccDrawBG();
                            Ch_DrawMain();
                            Counters_Flush(2);
                        }
                        if (g_SgEnableDrawMap != 0 && g_SgResource9 != 0) {
                            Sg_AccSetFrameChr();
                            yiDisp2();
                            Counters_Flush(4);
                        }
                    }
                }
            }
            MsScreenProcess(g_SgMainScreenIndex);
            Sg_DrawSetEnvironment(g_SgMainScreenIndex);
            Sg_MFIFOEnd();
            Sg_MFIFOSpadSync();
            Sg_MFIFOSync();
            Counters_Flush(8);
            if (g_SgEffectRoutineEnable != 0 && g_SgDispModeBef == 0 && g_SgMovieGomiAvoid == 0) {
                int n;
                for (i = 0; (n = Sg_GetCurExecFrames()) ? (i < n) : (i < 1); i++) {
                    op_loop_ffx_after();
                    Counters_Flush(0xB);
                    if (i == 0) {
                        MsBattleDraw();
                        TkDrawNoTrans();
                        Counters_Flush(3);
                        if (g_SgEnableDrawMap != 0 && g_SgResource9 != 0) {
                            Yn_DrawScene();
                            if (Ch_IsShadowDrawDeferred() != 0) {
                                Ch_DrawShadow(0);
                            }
                            Counters_Flush(4);
                        }
                    }
                    EE_PROTO(s32 (*)(void), op_gs1_transfer)();
                    if (g_SgTkAnti != 0) {
                        yiCallFieldParticle();
                    }
                    MsEffectProcess(EFFECT_DRAW_PASS);
                    func_00293168();
                    Counters_Flush(0xB);
                    Sg_MFIFOSync();
                    Counters_Flush(8);
                    op_ot_draw();
                    Counters_Flush(0xC);
                }
            }
        }
        Sg_MFIFOSync();
        Counters_Flush(8);
        MovieDrawMemFrame();
        Counters_Flush(7);
        Sg_DrawFilter();
        sg_AccSetCurrent();
        if (g_SgDispMode == 0) {
            if (g_SgEnableDrawMap != 0 && g_SgResource9 != 0) {
                yiScreff_entryIfEnabled();
            }
            AtelDrawSemiTrans_thunk();
            if (g_SgEnableDrawMenu != 0) {
                TODrawMessageWindow();
            }
            TkDrawDebug();
            Counters_Flush(3);
            if (g_SgEffectRoutineEnable != 0 && ffx_debugmode != 0) {
                func_002B4340();
            }
            Counters_Flush(0xB);
            EE_PROTO(void (*)(void), Sg_MainDebug)(HOST_ONLY(0)); /* called without its argument in the original */
            Counters_Flush(1);
            op_loop_end_ffx();
            Counters_Flush(0xB);
        }
    }
    FlushCache(0);
    sceGsSyncPath(0, 0);
    Cache_SweepBG(1);
    Ch_MemMove();
    Counters_Flush(3);
    Counters_Snapshot();
    TkSyncV(2);
    g_SgFrameCount++;
    sceGsSwapDBuffDc(&g_SgDBuffDc, g_SgFrameCount);
    Sg_SetTkAntiXYB(0, 1, 0x80);
    Sg_SetDispTkAnti(&g_SgDBuffDc.disp[g_SgFrameCount & 1]);
    if (MovieGetFrameOutFlag() != 0) {
        TOSetEnvMovieMessage();
    }
}

/* program entry after crt0: init, then run the main loop forever */
void Sg_Main(int argc, char **argv) {
    __main();
    Sg_MemSetup();
    Sg_InitViewerArgs(argc, argv);
    Sg_MainInit();
    for (;;) {
        Sg_MainLoop();
    }
}

#ifndef FFX_PARTIAL_EE
/* Width and height pairs selected by g_SgDispMode in Sg_SetDBuffDc. */
s16 g_SgScreenSizeTable[] PAL_DATA("sg_screen_sizes") = {
    512, 416, 640, 448, 320, 448, 320, 224, 640, 416, 320, 416, 512, 416
};
s32 g_SgFrameCount PAL_DATA("sg_frame_count") = 0;
#endif
