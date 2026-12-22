/* tu_029 0x11a538-0x11ba20: low; ~Sg (config/tu_map.tsv) */
#define Sg_Main _hdr_Sg_Main
#define Sg_MainInit _hdr_Sg_MainInit
#define D_00580821 _hdr_D_00580821
#define op_gs1_transfer _hdr_op_gs1_transfer
#define TkSyncV _hdr_TkSyncV
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/chr_motion_names.h"
#undef TkSyncV
#undef op_gs1_transfer
#undef D_00580821
#undef Sg_MainInit
#undef Sg_Main

extern s8 D_00580821;
void MsCameraProcess(void);
void MsEffectProcess(int);
void Sg_SetDBuffDc(int);
s32 op_gs1_transfer(void);
void AtelDrawSemiTrans_thunk(void);
int TkSyncV(s32);

SgDBuffDc *Sg_GetDBuffDC(s32 *p)
{
    if (p != 0) {
        *p = D_00307F2C;
    }
    return &D_005804F0;
}

s32 Sg_GetScreenWidth(void)
{
    return D_00307F40;
}

s32 Sg_GetScreenHeight(void)
{
    return D_00307F44;
}

s8 Sg_GetDispMode(void)
{
    return D_00580823;
}

void Sg_SetScreenWH(s32 a, s32 b)
{
    D_00307F40 = a;
    D_00307F44 = b;
}

void Sg_SetDispMode(s8 v)
{
    D_00580823 = v;
}

void Sg_SetDispModeBef(s8 v)
{
    D_00580824 = v;
}

void Sg_SetMovieGomiAvoid(s8 v)
{
    D_00580825 = v;
}

extern s16 D_00307F10[];
void Sg_SetDBuffDc(int side)
{
  int odd;
  int ztest = 3;
  int dy = 0xE;
  int w;
  int h;
  int fbp;
  int fbp0;
  unsigned int t;
  int c;
  unsigned short zbp;
  if (FFXGetVideoMode() == 1)
  {
    dy = 0x34;
  }
  Sg_SetScreenWH(D_00307F10[D_00580823 * 2], D_00307F10[(D_00580823 * 2) + 1]);
  if (D_00580823 != 0)
  {
    ztest = 0;
  }
  w = D_00307F40;
  h = D_00307F44;
  /* DEBT(FAKE): fbp0 is always 0 and both arms compute the same fbp; the
     arms are cross-jumped into one. A plain `fbp0 = 0` constant-folds into
     the disp[0] store; the original keeps it in a ($s8). The
     constant arm must come first: it halves fbp0's allocation priority. */
  if (ztest)
  {
    fbp0 = 0;
    fbp = (w * h) / 2048;
  }
  else
  {
    t = dy & 1;
    c = t > 1;
    fbp0 = -c;
    fbp = (w * h) / 2048;
  }
  odd = side & 1;
  if (odd)
  {
    sceGsSetDefDispEnv(&D_005804F0.disp[0], 1, w, h, 0, dy);
    D_005804F0.disp[0].dispfb.bits.FBP = fbp0;
  }
  else
  {
    sceGsSetDefDispEnv(&D_005804F0.disp[1], 1, w, h, 0, dy);
    D_005804F0.disp[1].dispfb.bits.FBP = fbp;
  }
  if (!odd)
  {
    D_005804F0.page[0].tag.NLOOP = 16;
    D_005804F0.page[0].tag.EOP = 1;
    D_005804F0.page[0].tag.NREG = 1;
    D_005804F0.page[0].tag.PRE = 0;
    D_005804F0.page[0].tag.REGS0 = 0xE;
    sceGsSetDefDrawEnv(&D_005804F0.page[0].draw[0], 1, w, h, ztest, 0x31);
    sceGsSetDefDrawEnv2(&D_005804F0.page[0].draw[1], 1, w, h, ztest, 0x31);
    D_005804F0.page[0].draw[1].bits.frame.FBP = fbp;
    D_005804F0.page[0].draw[0].bits.frame.FBP = fbp;
    zbp = Sg_VramGetAddrZ() / 2048;
    D_005804F0.page[0].draw[1].bits.zbuf.ZBP = zbp;
    D_005804F0.page[0].draw[0].bits.zbuf.ZBP = zbp;
  }
  else
  {
    D_005804F0.page[1].tag.NLOOP = 16;
    D_005804F0.page[1].tag.EOP = 1;
    D_005804F0.page[1].tag.NREG = 1;
    D_005804F0.page[1].tag.PRE = 0;
    D_005804F0.page[1].tag.REGS0 = 0xE;
    sceGsSetDefDrawEnv(&D_005804F0.page[1].draw[0], 1, w, h, ztest, 0x31);
    sceGsSetDefDrawEnv2(&D_005804F0.page[1].draw[1], 1, w, h, ztest, 0x31);
    D_005804F0.page[1].draw[1].bits.frame.FBP = 0;
    D_005804F0.page[1].draw[0].bits.frame.FBP = 0;
    zbp = Sg_VramGetAddrZ() / 2048;
    D_005804F0.page[1].draw[1].bits.zbuf.ZBP = zbp;
    D_005804F0.page[1].draw[0].bits.zbuf.ZBP = zbp;
  }
}


s8 Sg_EnableCalcMap(s32 v)
{
    s8 old = D_00580826;

    D_00580826 = v & 1;
    return old;
}

s8 Sg_EnableGetCalcMap(void)
{
    return D_00580826;
}

s8 Sg_EnableCalcChr(s32 v)
{
    s8 old = D_00580827;

    D_00580827 = v & 1;
    return old;
}

s8 Sg_EnableGetCalcChr(void)
{
    return D_00580827;
}

s8 Sg_EnableCalcCam(s32 v)
{
    s8 old = D_00580828;

    D_00580828 = v & 1;
    return old;
}

s8 Sg_EnableGetCalcCam(void)
{
    return D_00580828;
}

s8 Sg_EnableDrawMap(s32 v)
{
    s8 old = D_00580829;

    D_00580829 = v & 1;
    return old;
}

s8 Sg_EnableGetDrawMap(void)
{
    return D_00580829;
}

s8 Sg_EnableDrawChr(s32 v)
{
    s8 old = D_0058082A;

    D_0058082A = v & 1;
    return old;
}

s8 Sg_EnableGetDrawChr(void)
{
    return D_0058082A;
}

s8 Sg_EnableDrawGui(s32 v)
{
    s8 old = D_0058082B;

    D_0058082B = v & 1;
    return old;
}

s8 Sg_EnableGetDrawGui(void)
{
    return D_0058082B;
}

s8 Sg_EnableDrawMenu(s32 v)
{
    s8 old = D_0058082C;

    D_0058082C = v & 1;
    return old;
}

s8 Sg_EnableGetDrawMenu(void)
{
    return D_0058082C;
}

void func_0011AA80(void) {
}

s8 func_0011AA88(void)
{
    return D_0058082D;
}

void Sg_SetMapAlphaFast(s8 v)
{
    D_0058082E = v;
}

s8 Sg_GetMapAlphaFast(void)
{
    return D_0058082E;
}

void func_0011AAB8(s32 v)
{
    D_00580831 = v & 0x1;
}

s8 func_0011AAC8(void)
{
    return D_00580831;
}

void func_0011AAD8(s8 v)
{
    D_00580832 = v;
}

s8 func_0011AAE8(void)
{
    return D_00580832;
}

s32 Sg_ToggleResource9(void)
{
    D_00580831 = ((u8)D_00580831 + 1) & 1; /* DEBT(TYPE): read unsigned here, signed below */
    func_00104518(D_00580831);
    return 1 - D_00580831;
}

void Sg_ToggleTkAnti(void)
{
    D_0058082F = ((u8)D_0058082F + 1) & 1;
}

s8 Sg_EnableGetTkAnti(void)
{
    return D_0058082F;
}

s8 Sg_EnableTkAnti(s32 v)
{
    s8 old = D_0058082F;

    D_0058082F = v & 1;
    return old;
}

void Sg_EffectRoutineEnable(s8 v)
{
    D_00580830 = v;
}

void func_0011AB90(void)
{
    D_00580821 = (D_00580821 + 1) & 1;
}

void Sg_SetPause(s8 v)
{
    D_00580833 = v;
}

s8 Sg_GetPause(void)
{
    return D_00580833;
}

void Counters_Snapshot(void)
{
    D_00580838.counters[0] += T0_COUNT;
    D_00580870 = D_00580838;
}

s32 func_0011AC68(void)
{
    return D_00580870.counters[0];
}

void TOInitFont1208(void)
{
    func_002EF0D0(&D_00580838, 0, sizeof(D_00580838));
    T0_COUNT = 0;
}

s32 func_0011ACB0(void)
{
    return D_005808AC;
}

s32 Sg_GetFuka(int i)
{
    return D_00580870.counters[i];
}

void func_0011ACD8(void)
{
    D_005808AC = D_00580838.counters[0] + *(volatile s32 *)0x10000800; /* volatile: EE T1_COUNT (HW MMIO) */
}

s32 Counters_Flush(int i)
{
    u32 t = T0_COUNT;

    D_00580838.counters[0] += t;
    if (i != -1) {
        D_00580838.counters[i] += t;
    }
    T0_COUNT = 0;
    return 0;
}

s32 Sg_SetKeepFps(int v)
{
    s8 old = D_005808B4;
    D_005808B4 = v;
    return old;
}

s8 Sg_GetKeepFps(void)
{
    return D_005808B4;
}

float func_0011AD70(void)
{
    return D_00307F3C;
}

s32 func_0011AD80(void)
{
    return D_00307F38;
}

void func_0011AD90(void)
{
    D_00307F30++;
    D_00307F34++;
    TkScanControler();
    if (ffx_debugmode) {
        func_20318A8();
    }
}

void Ch_ChrMemHeapSet();
void Ch_InitAll();
void MsBattleInit();
void MsDebugInfoRead();
s32 Sg_CalcScreenMatrix();
void Sg_DebugFill(s32);
void Sg_InitAll();
void Sg_PlayerInitAll();
void TkSg_IOPInit();
void Sg_SetScreenCenter(s32, s32);
void Sg_IdInitAll();
void Sg_MapInitAll();
void func_00125E40();
void MovieSysInit();
void MsScreenInit(s32, s32);
void func_00293148();
void op_loop_ffx_before();
s32 SsInitIopSound(int unused);
void sceGsResetGraph(s32, s32, s32, s32);
void sceGsResetPath();
int sceDmaReset(s32);
void sceDevVu0Reset();
void sceDevVu1Reset();
void sceDevVif0Reset();
void func_002DDAE8();
int scePadInit(s32);
void func_202C7C8();
void func_2031620();
void op_init_ffx();
void op_loop_ffx_after();
void yiInit();
extern DmaChannel *D_00307F48;
extern DmaChannel *D_00307F4C;
s32 Sg_MainInit(void) {
    s32 temp_16;

    sceDevVif0Reset();
    sceDevVu0Reset();
    sceDevVu1Reset();
    func_002DDAE8();
    sceDmaReset(1);
    MsBattleMemInit();
    MsDebugInfoRead();
    temp_16 = ((CALL_FFXGetVideoMode_INT() ^ 1) != 0) ? 2 : 3;
    sceGsResetGraph(0, 1, temp_16, 0);
    sceGsResetPath();
    dmaGif = sceDmaGetChan(2);
    D_00307F48 = sceDmaGetChan(0);
    D_00307F4C = sceDmaGetChan(1);
    func_002DA610(0, 0);
    Sg_SetDispMode(0);
    sceGsResetGraph(0, 1, temp_16, 0);
    Sg_SetDBuffDc(1);
    Sg_SetDBuffDc(0);
    FlushCache(0);
    sceGsSwapDBuffDc(&D_005804F0, 0);
    Sg_DebugFill(-1);
    TkSg_IOPInit();
    SsInitIopSound(0);
    Cache_Init();
    scePadInit(0);
    MovieSysInit();
    func_00125E40();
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
    func_00293148();
    op_init_ffx();
    op_loop_ffx_before();
    op_loop_ffx_after();
    MsEffectInit();
    Ch_ChrMemHeapSet();
    Sg_SetExecSpecialSpeed(6);
    func_0011FD00(1);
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
    ((void (*)(int))func_0011AA80)(0); /* DEBT(TYPE): the empty setter is called with a value */
    func_0011AAB8(1);
    func_0011AAD8(1);
    Sg_GuiSetTextureAnim(1);
    Sg_SetPause(0);
    Sg_MenuSetReserve(-1);
    TkSetSyncVCallback(1, &func_0011AD90);
    Sg_SetMovieGomiAvoid(0);
    D_005808B0 = D_00307F30;
    D_00307F2C = 0;
    ((void (*)(int, int, s8))func_00124E00)((ffx_debugmode != 0) ? 0 : 0x17, D_00307F30, ffx_debugmode); /* DEBT(TYPE): tklib.c reads only the first argument */
    Sg_SetScreenCenter(0x100, 0xD0);
    return Sg_CalcScreenMatrix();
}

void Sg_MenuSetReserve(s32 a)
{
    D_005808B8 = a;
    D_005808BC = -1;
}

s32 Sg_MenuGetResult(void)
{
    return D_005808BC;
}

/* DEBT(ORDER): independent counter/result updates retain the original schedule. */
s32 Sg_MainCheckMenu(void)
{
    s32 saved_count;
    s32 status;
    s32 next_count;
    s32 result;

    result = 0;
    if (D_005808B8 != -1)
    {
        saved_count = D_00307F30;
        status = TOMenuOpen(D_005808B8);
        D_005808BC = status;
        if (status == 0)
        {
            next_count = saved_count + 1;
            result = 1;
            D_00307F30 = next_count;
            D_005808B0 = next_count;
        }
        D_005808B8 = -1;
    }
    if (D_003038F8 & 0x10)
    {
        Sg_MenuSetReserve(0U);
    }
    return result;
}

void Sg_MainCalcRate(void)
{
    u32 diff = (D_00307F30 - D_005808B0) << 7;

    D_00307F38 = diff;
    D_00307F3C = (float)diff * (1.0f / 256.0f);
    D_005808B0 = D_00307F30;
    if (Sg_GetCurExecFrames() != 1) {
        D_00307F38 = 0x100;
        D_00307F3C = 1.0f;
    }
}

void Sg_MainDebug(int dummy)
{
    Sg_IdDrawMain();
    Counters_Flush(4);
    if (ffx_debugmode) {
        Sg_DbDraw();
        if (Sg_CaptureGetGuiHide() == 0 && D_0058082B != 0) {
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
        TOInitFont1208();
        Ch_AllClearFlags24();
        for (i = 0; i < Sg_GetCurExecFrames(); i++) {
            Sg_ControlPlayer();
            MsBattleProcess();
            TkCtrl();
            TOControlMessageWindow();
            Counters_Flush(5);
            if (D_00580823 == 0) {
                op_loop_ffx_before();
                MsEffectProcess(0);
                Counters_Flush(0xB);
            }
            MsCameraProcess();
            if (D_00580823 == 0) {
                Yn_FieldProc();
                Counters_Flush(5);
            }
            if (D_00580827 != 0) {
                Ch_CalcMain();
            }
            Counters_Flush(2);
            Sg_CameraSetPlayer();
        }
        if (Sg_GetCurExecFrames() == 0) {
            MsEffectProcess(0);
            if (D_00580828 != 0) {
                Sg_CameraSetPlayer();
                MsCameraProcess();
            }
        }
        Counters_Flush(5);
        if (D_00580827 != 0) {
            Ch_CalcMiddle_Batch();
            Counters_Flush(2);
        }
        if (D_00580829 != 0 && D_00580831 != 0) {
            yiAnimMain();
            Counters_Flush(4);
        }
        D_00580824 = D_00580823;
        MovieMainUpdate();
        Counters_Flush(7);
        Sg_SetDBuffDc(D_00307F2C);
        if (D_00580823 != 0) {
            Sg_DrawSetEnvironmentInitMovie();
        }
        if (D_00580823 == 0) {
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
                        D_0058082D = i;
                    }
                    if ((s8)D_00580821 != 0) {
                        func_00293158(m1, m0);
                    } else {
                        MsCopyCameraMatrix(m1);
                        MsCopyScreenMatrix(m0);
                        func_00293160(m1, m0);
                    }
                    yiSetScaleFactor(v);
                    yiSetScreenMatrix(m0);
                    yiSetCameraMatrix(m1);
                    Ch_SysSetCameraMatrix(m0);
                    Ch_SysSetScreenMatrix(m1);
                    Sg_DrawSetEnvironment(i);
                    Counters_Flush(3);
                    Sg_AccSetFrameMap();
                    if (D_00580829 != 0 && D_00580831 != 0) {
                        Sg_AccSetFrameChr();
                        yiDisp();
                        Counters_Flush(4);
                    }
                    if (D_0058082E != 0) {
                        if (D_00580829 != 0 && D_00580831 != 0) {
                            yiDisp2();
                            Counters_Flush(4);
                        }
                        if (D_0058082A != 0 && D_00580832 != 0) {
                            Sg_AccDrawBG();
                            Ch_DrawMain();
                            Counters_Flush(2);
                        }
                    } else {
                        if (D_0058082A != 0 && D_00580832 != 0) {
                            Sg_AccDrawBG();
                            Ch_DrawMain();
                            Counters_Flush(2);
                        }
                        if (D_00580829 != 0 && D_00580831 != 0) {
                            Sg_AccSetFrameChr();
                            yiDisp2();
                            Counters_Flush(4);
                        }
                    }
                }
            }
            MsScreenProcess(D_0058082D);
            Sg_DrawSetEnvironment(D_0058082D);
            Sg_MFIFOEnd();
            Sg_MFIFOSpadSync();
            Sg_MFIFOSync();
            Counters_Flush(8);
            if (D_00580830 != 0 && D_00580824 == 0 && D_00580825 == 0) {
                int n;
                for (i = 0; (n = Sg_GetCurExecFrames()) ? (i < n) : (i < 1); i++) {
                    op_loop_ffx_after();
                    Counters_Flush(0xB);
                    if (i == 0) {
                        MsBattleDraw();
                        TkDrawNoTrans();
                        Counters_Flush(3);
                        if (D_00580829 != 0 && D_00580831 != 0) {
                            Yn_DrawScene();
                            if (func_0010EB38() != 0) {
                                Ch_DrawShadow(0);
                            }
                            Counters_Flush(4);
                        }
                    }
                    op_gs1_transfer();
                    if (D_0058082F != 0) {
                        yiCallFieldParticle();
                    }
                    MsEffectProcess(1);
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
        if (D_00580823 == 0) {
            if (D_00580829 != 0 && D_00580831 != 0) {
                func_00173108();
            }
            AtelDrawSemiTrans_thunk();
            if (D_0058082C != 0) {
                TODrawMessageWindow();
            }
            TkDrawDebug();
            Counters_Flush(3);
            if (D_00580830 != 0 && ffx_debugmode != 0) {
                func_002B4340();
            }
            Counters_Flush(0xB);
            ((void (*)(void))Sg_MainDebug)();
            Counters_Flush(1);
            op_loop_end_ffx();
            Counters_Flush(0xB);
        }
    }
    FlushCache(0);
    func_002DA610(0, 0);
    Cache_SweepBG(1);
    Ch_MemMove();
    Counters_Flush(3);
    Counters_Snapshot();
    TkSyncV(2);
    D_00307F2C++;
    sceGsSwapDBuffDc(&D_005804F0, D_00307F2C);
    Sg_SetTkAntiXYB(0, 1, 0x80);
    func_0011FC58(&D_005804F0.disp[D_00307F2C & 1]);
    if (func_001577F8() != 0) {
        TOSetEnvMovieMessage();
    }
}

/* program entry after crt0: init, then run the main loop forever */
void Sg_Main(int argc, char **argv) {
    func_002E9C18();
    Sg_MemSetup();
    SgStrdupD(argc, argv);
    Sg_MainInit();
    for (;;) {
        Sg_MainLoop();
    }
}
