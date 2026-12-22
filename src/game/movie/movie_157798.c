/* tu_101 0x157798-0x15a560: low; ~movie (config/tu_map.tsv) */
#define MovieDrawMemFrame _hdr_MovieDrawMemFrame
#define MovieSetDolbyFromSaveOption _hdr_MovieSetDolbyFromSaveOption
#define MovieStopAndRelease _hdr_MovieStopAndRelease
#define Sg_SetDispMode _hdr_Sg_SetDispMode
#define MovieBuildFramePacket _hdr_MovieBuildFramePacket
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/atel_rumble.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/assert_funcs.h"
#include "ffx/yi_map.h"
#include "ffx/cd_hdd_install.h"
#include "ffx/movie_work.h"
#include "ffx/chr_motion_names.h"
#undef MovieBuildFramePacket
#undef Sg_SetDispMode
#undef MovieStopAndRelease
#undef MovieSetDolbyFromSaveOption
#undef MovieDrawMemFrame

/* DEBT(TYPE): Both resets clear six GPRs. The disabled camera ignores the missing f12 value. */
void MsSetCameraMatrix(int a, int b, int c, int d, int e, int f);


/* DEBT(TYPE): movie calls clear a1. The single-argument startup call leaves a1 untouched. */
void Sg_SetDispMode(int v, int unused);

u8 *MovieGetBuildDateString(void)
{
    return g_BuildDateString;
}

void movie_err(void *a, void *b, int line)
{
    MovieGetBuildDateString();
    printf_write();
    BREAK();
}

void *MovieWorkAlloc(void)
{
    return op_spr_alloc(sizeof(MovWork));
}

void MovieWorkFree(void) {
    op_spr_free(sizeof(MovWork));
}

s8 MovieGetFrameOutFlag(void)
{
    return g_MovieFrameOutFlag;
}

void MovieSetFrameOutFlag(void)
{
    g_MovieFrameOutFlag = 1;
}

void sa_cd_callback_init(int on)
{
    sa_task_start(on);
    sceCdInitEeCB(0x1E, g_CdCallbackBuf, sizeof(g_CdCallbackBuf));
    MovieCdSetCallback(MovieCdCallback);
    if (FFXIsPC() == 1) {
        if (on == 0) {
            CdEnvInit(0);
        } else {
            CdEnvInit(1);
        }
        if (FFXIsDebug()) {
            MsEnvInit();
        }
    } else {
        CdEnvInit(1);
    }
}

void MovieSysInit(void)
{
    g_MovieReady = 0;
    g_MovieMemActive = 0;
    g_MovieWorkBase = 0;
    g_MovieWork = 0;
    g_MovieMemWorkAlloc = 0;
    g_MovieMemDataAlloc = 0;
    D_0058FE68 = 0;
    D_0058FE6C = 0;
    g_MovieMode = 0;
    D_0030D414 = 0;
    g_MovieMemInUse = 0;
    if (FFXIsDebug()) {
        func_206DC28();
    }
    chr_texanim_init();
}

void func_00157938(void) {
}

void func_00157940(void) {
}

void func_00157948(int a) {
    if (a != 0) {
        D_0030D414 = 3;
    } else {
        D_0030D414 = 0;
    }
}

void MovieStopAndRelease(void);
int read_err_disp_check(void);
void func_20700F8(void);
void ChrMovie_MainIfActive(void);
void func_20728C0(void);
int Sg_GetCurExecFrames(void);

void MovieMainUpdate(void)
{
    s32 dc;

    g_MovieFrameOutFlag = 0;
    read_err_disp_check();
    if (D_0030D414 == 3) {
        func_20700F8();
    }
    ChrMovie_MainIfActive();
    {
        s32 state = g_MovieMode;
        if (state == 0) {
            return;
        }
        switch (state) {
        case 1:
            if (g_MovieWorkBase == 0) {
                return;
            }
            Sg_MFIFOSync();
            func_002DA610(0, 0);
            if (FFXIsPC() == 1) {
                func_20728C0();
            }
            if (g_MovieReady == 0) {
                return;
            }
            MovieStr_SetWork(MovieWorkAlloc());
            Sg_GetDBuffDC(&dc);
            g_MovieWork->w50534 = dc & 1;
            g_MovieWork->w506C8 = g_MovieDolbyFlag;
            g_MovieWork->w50714 = g_MovieDolbyFlag;
            if (Sg_GetCurExecFrames() != 0) {
                g_MovieWork->w505C0 &= 0xFFFFBFBFU;
            } else {
                g_MovieWork->w505C0 |= 0x4040;
            }
            g_MovieTaskGroup->enter.fn();
            MovieWorkFree();
            if (g_MovieWork->b5076D != 0) {
                set_movie_matrix_sub(g_MovieWork);
                g_MovieCameraMatrixActive = 1;
            }
            Sg_SetDispMode(g_MovieDispMode, 0);
            if (g_MovieDispMode == 0 && g_MovieWork->w506DC != 0) {
                Sg_DrawSetClearIgnore(1);
                Sg_DrawSetClearIgnoreZ(1);
            }
            g_MovieFrameNo = g_MovieWork->w50528 + 1;
            if (g_MovieWork->w50528 == g_MovieWork->w5052C) {
                if (g_MovieWork->w505C0 & 4) {
                    if (g_MovieWork->w505C0 & 0x40) {
                        return;
                    }
                    if (g_MovieWork->w505C0 & 0x1000) {
                        return;
                    }
                    g_MovieWork->w50530++;
                    if (g_MovieWork->w50530 >= 0x259) {
                        g_MovieWork->w505C0 |= 0x9000;
                        g_MovieFrameNo = g_MovieWork->w50708 + 1;
                        MovieStopAndRelease();
                    }
                }
            } else {
                g_MovieWork->w5052C = g_MovieWork->w50528;
                g_MovieWork->w50530 = 0;
            }
            break;
        case 2:
            if (g_MovieMemActive != 0) {
                g_MovieTaskGroup->enter.fn();
            }
            break;
        }
    }
}

extern s32 g_MovieDebugDrawNoBlend;
extern s32 g_MovieDebugDrawAlphaFix;
extern s32 g_MovieDebugDrawZoom;
extern s32 g_MovieDebugDrawOfsX;
extern s32 g_MovieDebugDrawOfsY;
extern s32 g_MovieMemFrameTbp;

typedef union {
    u_long128 q;
    struct {
        u64 d0;
        u64 d1;
    } ad;
    struct {
        u32 w0;
        u32 w1;
        u32 w2;
        u32 w3;
    } w;
} MovGifQword;

#define SET_AD(q_elem, d_val, r_val) \
    { \
        (q_elem).ad.d0 = (d_val); \
        (q_elem).ad.d1 = (r_val); \
    }

#define SET_W4(q_elem, a, b, c, d) \
    { \
        (q_elem).w.w0 = (a); \
        (q_elem).w.w1 = (b); \
        (q_elem).w.w2 = (c); \
        (q_elem).w.w3 = (d); \
    }

#define SCE_GS_SET_TEX0_MOV(tbp0, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u64)(tbp0) | ((u64)(tbw) << 14) | ((u64)(psm) << 20) | ((u64)(tw) << 26) | \
     ((u64)(th) << 30) | ((u64)(tcc) << 34) | ((u64)(tfx) << 35) | ((u64)(cbp) << 37) | \
     ((u64)(cpsm) << 51) | ((u64)(csm) << 55) | ((u64)(csa) << 56) | ((u64)(cld) << 61))

#define SET_UV(q_elem, u_val, v_val) \
    { \
        (q_elem).w.w0 = (u_val) << 4; \
        (q_elem).w.w1 = (v_val) << 4; \
        (q_elem).w.w2 = 0x3F800000; \
        (q_elem).w.w3 = 0; \
    }

void MovieBuildFramePacketDebug(MovGifQword *p, u32 tbp0, int x, int y, int w, int h, int psm)
{
    u32 trig;
    u32 hist;
    int sw;
    int sh;
    int tw;
    int c6;

    trig = TkGetControlerTrigHist(1, 0, 0);
    hist = TkGetControlerHist(1, 0, 0);
    if (trig & 0x40) {
        g_MovieDebugDrawNoBlend ^= 1;
    }
    if (hist & 0x80) {
        if (hist & 0x2000) {
            g_MovieDebugDrawOfsX++;
        }
        if (hist & 0x8000) {
            g_MovieDebugDrawOfsX--;
        }
        if (hist & 0x1000) {
            g_MovieDebugDrawOfsY--;
        }
        if (hist & 0x4000) {
            g_MovieDebugDrawOfsY++;
        }
    } else {
        if (hist & 0x2000) {
            g_MovieDebugDrawZoom++;
        }
        if (hist & 0x8000) {
            g_MovieDebugDrawZoom--;
        }
    }
    if (g_MovieDebugDrawZoom < 1) {
        g_MovieDebugDrawZoom = 1;
    }
    if (g_MovieDebugDrawZoom > 0x400) {
        g_MovieDebugDrawZoom = 0x400;
    }
    {
        int cx = x + 0x780;
        int cy = y + 0x7C0;
        sw = (w * g_MovieDebugDrawZoom) / 256;
        sh = (h * g_MovieDebugDrawZoom) / 512;
        x = cx + g_MovieDebugDrawOfsX;
        y = cy + g_MovieDebugDrawOfsY;
    }

    if (g_MovieDebugDrawNoBlend == 0) {
        u64 tex0;

        if (!(hist & 0x80)) {
            if (hist & 0x1000) {
                g_MovieDebugDrawAlphaFix++;
            }
            if (hist & 0x4000) {
                g_MovieDebugDrawAlphaFix--;
            }
            if (g_MovieDebugDrawAlphaFix < 0) {
                g_MovieDebugDrawAlphaFix = 0;
            }
            if (g_MovieDebugDrawAlphaFix > 0xFF) {
                g_MovieDebugDrawAlphaFix = 0xFF;
            }
        }
        tw = 1;
        { int c = 5; if (w > 0x10) tw = c; }
        c6 = 6; if (w > 0x20) tw = c6;
        { int c = 7; if (w > 0x40) tw = c; }
        { int c = 8; if (w > 0x80) tw = c; }
        { int c = 9; if (w > 0x100) tw = c; }
        { int c = 10; if (w > 0x200) tw = c; }

        tex0 = SCE_GS_SET_TEX0_MOV(tbp0, w / 64, psm, tw, tw, 0, 0, 0, 0, 0, 0, 0);
        p[0].q = 0;
        p[0].w.w0 = 0x1000000E;
        SET_AD(p[1], 0x1000000000000006UL, 0xE);
        SET_AD(p[2], 0, 0x3F);
        SET_AD(p[3], tex0, 6);
        SET_AD(p[4], ((u64)g_MovieDebugDrawAlphaFix << 32) | 0x64, 0x42);
        SET_AD(p[5], 0x20403, 0x47);
        SET_AD(p[6], 1, 0x49);
        SET_AD(p[7], 0x60, 0x14);
        SET_AD(p[8], 0x60AB400000008001UL, 0x413413);
        SET_UV(p[9], 1, 1);
        SET_W4(p[10], 0x80, 0x80, 0x80, 0x80);
        SET_W4(p[11], (x - sw) << 4, (y - sh) << 4, 0xFFFFFF, 0);
        SET_UV(p[12], w, h);
        SET_W4(p[13], 0x80, 0x80, 0x80, 0x80);
        SET_W4(p[14], (sw + x) << 4, (sh + y) << 4, 0xFFFFFF, 0);
        p[15].q = 0;
        p[15].w.w0 = 0x70000000;
    } else {
        tw = 1;
        { int c = 5; if (w > 0x10) tw = c; }
        c6 = 6; if (w > 0x20) tw = c6;
        { int c = 7; if (w > 0x40) tw = c; }
        { int c = 8; if (w > 0x80) tw = c; }
        { int c = 9; if (w > 0x100) tw = c; }
        { int c = 10; if (w > 0x200) tw = c; }

        p[0].q = 0;
        p[0].w.w0 = 0x1000000B;
        SET_AD(p[1], 0x1000000000000003UL, 0xE);
        SET_AD(p[2], 0, 0x3F);
        SET_AD(p[3], SCE_GS_SET_TEX0_MOV(tbp0, w / 64, psm, tw, tw, 0, 0, 0, 0, 0, 0, 0), 6);
        SET_AD(p[4], 0x60, 0x14);
        SET_AD(p[5], 0x608B400000008001UL, 0x413413);
        SET_UV(p[6], 1, 1);
        SET_W4(p[7], 0x80, 0x80, 0x80, 0x80);
        SET_W4(p[8], ((x - sw) + x) << 4, ((y - sh) + y) << 4, 0xFFFFFF, 0);
        SET_UV(p[9], w, h);
        SET_W4(p[10], 0x80, 0x80, 0x80, 0x80);
        SET_W4(p[11], (x + sw) << 4, (y + sh) << 4, 0xFFFFFF, 0);
        p[12].q = 0;
        p[12].w.w0 = 0x70000000;
    }
}

void MovieBuildFramePacket(MovGifQword *p, u32 tbp0, int x, int y, int w, int h, int psm)
{
    int tw = 1;

    if (w > 0x10) tw = 5;
    if (w > 0x20) tw = 6;
    if (w > 0x40) tw = 7;
    if (w > 0x80) tw = 8;
    if (w > 0x100) tw = 9;
    if (w > 0x200) tw = 10;

    p[0].q = 0;
    p[0].w.w0 = 0x1000000B;
    SET_AD(p[1], 0x1000000000000003UL, 0xE);
    SET_AD(p[2], 0, 0x3F);
    SET_AD(p[3], SCE_GS_SET_TEX0_MOV(tbp0, w / 64, psm, tw, tw, 0, 0, 0, 0, 0, 0, 0), 6);
    SET_AD(p[4], 0x60, 0x14);
    SET_AD(p[5], 0x608B400000008001UL, 0x413413);

    x += 0x800;
    y += 0x800;
    x -= w / 2;
    y -= h / 2;

    SET_UV(p[6], 1, 1);
    SET_W4(p[7], 0x80, 0x80, 0x80, 0x80);
    SET_W4(p[8], x << 4, y << 4, 0xFFFFFF, 0);
    SET_UV(p[9], w, h);
    SET_W4(p[10], 0x80, 0x80, 0x80, 0x80);
    SET_W4(p[11], (x + w) << 4, (y + h) << 4, 0xFFFFFF, 0);

    p[12].q = 0;
    p[12].w.w0 = 0x70000000;
}

void FileReadMain(void);

void MovieDrawMemFrame(void) {
    s32 mode = g_MovieMode;
    DmaChannel *ch;
    s32 psm;
    MovGifQword *pkt;

    if (mode == 2 && g_MovieMemActive != 0) {
        if (g_MovieMemWork->frameReady != 0 && g_MovieMemWork->wF7148 != 0) {
            func_002DA610(0, 0);
            ch = sceDmaGetChan(2);
            psm = (g_MovieMemWork->output16 == 0) ? 0 : mode;
            pkt = Sg_PacketGetPtr();
            MovieBuildFramePacket(pkt, g_MovieMemFrameTbp, g_MovieMemWork->wF714C, g_MovieMemWork->wF7150, g_MovieMemWork->width, g_MovieMemWork->height, psm);
            FlushCache(0);
            sceDmaSend(ch, pkt);
            func_002DA610(0, 0);
        }
    }
    FileReadMain();
}

void func_00158500(void) {
}

void MovieSetFlags(int bits)
{
    if (g_MovieWorkBase == 0) {
        movie_err(g_MovieAssertBuffOrgNotNull, g_MovieSrcFileName, 0x31F);
    }
    g_MovieWork->w505C0 |= bits;
}

void MovieClearFlags(int bits)
{
    if (g_MovieWorkBase == 0) {
        movie_err(g_MovieAssertBuffOrgNotNull, g_MovieSrcFileName, 0x324);
    }
    g_MovieWork->w505C0 &= ~bits;
}

void MovieReleaseTaskAndWork(void)
{
    if (g_MovieWorkBase == 0) {
        movie_err(g_MovieAssertBuffOrgNotNull, g_MovieSrcFileName, 0x329);
    }
    g_MovieWorkBase = 0;
    if (D_0058FE68 != 0) {
        D_0058FE68 = 0;
        D_0058FE6C = 0;
    }
    g_MovieTaskGroup->leave.fn();
    g_MovieTaskGroup = 0;
    g_MovieReady = 0;
    g_MovieMode = 0;
    g_MovieWork = 0;
}

void MovieEndMessageAndCamera(void)
{
    if (g_MovieMessageActive != 0) {
        g_MovieMessageActive = 0;
        TOMovieMessageEnd();
    }
    if (g_MovieWork != 0) {
        g_MovieWork->b5076D = 0;
        if (g_MovieWork->b50773 != 0) {
            yiRenderDisable(0x800);
        }
    }
    if (g_MovieCameraMatrixActive != 0) {
        MsSetCameraMatrix(0, 0, 0, 0, 0, 0);
        g_MovieCameraMatrixActive = 0;
    }
}

void MovieResetCameraMatrix(void)
{
    if (g_MovieCameraMatrixActive != 0) {
        if (g_MovieWork != 0) {
            g_MovieWork->b5076D = 0;
        }
        MsSetCameraMatrix(0, 0, 0, 0, 0, 0);
        g_MovieCameraMatrixActive = 0;
    }
}

void func_00158758(int *p) {
    p[0] = 0;
    p[1] = 0;
}

void MovieInitIpuAndHardware(void);

void MovieStopMemMovie(void)
{
    g_MovieMemWork->stop = 1;
    do {
        g_MovieTaskGroup->enter.fn();
    } while (g_MovieMemWork->stop != 0);
    MovieInitIpuAndHardware();
    if (g_MovieMemWork->ownsBuffers != 0) {
        user_free((void *)g_MovieMemDataAlloc, 10);
        user_free((void *)g_MovieMemWorkAlloc, 10);
    }
    g_MovieTaskGroup->leave.fn();
    g_MovieTaskGroup = 0;
    g_MovieMemWorkAlloc = 0;
    g_MovieMemDataAlloc = 0;
    g_MovieMemWork = 0;
    g_MovieMemActive = 0;
    g_MovieMode = 0;
    g_MovieMemInUse = 0;
}

int Native_b002_DebugPrint(void)
{
    int result;

    switch (g_MovieMode) {
    case 1:
        if (g_MovieWorkBase && g_MovieReady) {
            return g_MovieWork->w505C0;
        }
        goto inactive; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 2:
        if (!g_MovieMemWorkAlloc || !g_MovieMemDataAlloc) {
        inactive:
            return 0;
        }
        result = g_MovieMemWork->flags;
        break;
    default:
        result = 0;
        break;
    }
    __asm__("");
    return result;
}

int Native_b003_MovieGetFrame(void)
{
    if (!FFXGetVideoMode()) {
        return g_MovieFrameNo;
    }
    return g_MovieFrameNo * 30 / 25;
}

int Native_b00f_DebugPrint(void) {
    return g_MovieFrameNo;
}

int MovieGetFrameNoScaled(void)
{
    if (!FFXGetVideoMode()) {
        return g_MovieFrameNo;
    }
    return g_MovieFrameNo * 30 / 25;
}

int Native_b00c_MovieGetTotalFrames(void) {
    if (g_MovieWorkBase == 0 || g_MovieReady == 0) {
        return 0xFFFF;
    }
    return g_MovieWork->w50708;
}

int MovieGetTotalFrames(void) {
    if (g_MovieWorkBase == 0 || g_MovieReady == 0) {
        return 0xFFFF;
    }
    return g_MovieWork->w50708;
}

int Native_b00d_MovieClearFlagBit16(void) {
    MovieClearFlagBit16();
    return 1;
}

int Native_b00e_DebugPrint(void) {
    int v;

    Sg_GetDBuffDC(&v);
    op_frame_draw_acc_path3(v & 1);
    return 1;
}

void Native_b004_MovieClose(void) {
    if (g_MovieMode == 1 && g_MovieWorkBase != 0 && g_MovieReady != 0) {
        MovieSetFlags(8);
    }
}

extern s8 g_MovieCloseStep;
extern char g_MovieAssertReadyNonZero[];
int syncStrCheck(void *p);
int syncStrCheckPC_HDD(void *p);
void func_206C630(int a);
int sceCdPause(void);
int SndReportStandbyStatus(int a);

int Native_b004_MovieClose_Poll(void)
{
    s32 dc;

    switch (g_MovieMode) {
    case 1:
        if (g_MovieWorkBase == 0) {
            movie_err(g_MovieAssertBuffOrgNotNull, g_MovieSrcFileName, 0x448);
        }
        if (g_MovieReady == 0) {
            movie_err(g_MovieAssertReadyNonZero, g_MovieSrcFileName, 0x449);
        }
        g_MovieWork->b50772 = 0;
        switch (g_MovieCloseStep) {
        case 0:
            ((int (*)(void *, int))audioStop)(g_MovieWork, 0);
            g_MovieCloseStep = 1;
            /* fallthrough */
        case 1:
            if (g_MovieWork->w50544 < 0) {
                goto set40; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            g_MovieCloseStep = 2;
            /* fallthrough */
        case 2:
            if (g_MovieWork->b5075D != 0) {
                g_MovieCloseStep = 10;
            } else {
                if (g_MovieWork->b5075C != 0) {
                    g_MovieCloseStep = 30;
                    goto step30; /* DEBT(GOTO): structured if/loop likely original */
                }
                g_MovieCloseStep = 3;
                /* fallthrough */
            case 3:
                if (syncStrCheck(g_MovieWork) != 0) {
                    break;
                }
                ((int (*)(int))func_206C630)(g_MovieWork->w50544);
                g_MovieCloseStep = 40;
                goto step40; /* DEBT(GOTO): structured if/loop likely original */
            case 10:
            }
            if (syncStrCheckPC_HDD(g_MovieWork) != 0) {
                break;
            }
            ((int (*)(int))func_206C630)(g_MovieWork->w50544);
            g_MovieCloseStep = 40;
            goto step40; /* DEBT(GOTO): preserve ee-gcc CFG */
        case 30:
        step30:
            if (sceCdPause() == 0) {
                break;
            }
            g_MovieCloseStep = 35;
            /* fallthrough */
        case 35:
            if (syncStrCheck(g_MovieWork) != 0) {
                break;
            }
        set40:
            g_MovieCloseStep = 40;
            /* fallthrough */
        case 40:
        step40:
            g_MovieWork->w50544 = -1;
            if (g_MovieWork->w50714 == 0) {
                g_MovieCloseStep = 100;
            } else {
                SndSetStraightStreamDigitalMode(1);
                g_MovieCloseStep = 50;
                /* fallthrough */
            case 50:
                if (SndReportStandbyStatus(0) != 0) {
                    break;
                }
                g_MovieCloseStep = 100;
                g_MovieWork->w50714 = 0;
                /* fallthrough */
            case 100:
            }
            ((void (*)(s32 *))Sg_GetDBuffDC)(&dc);
            if (!(dc & 1)) {
                break;
            }
            if (g_MovieDispMode != 0) {
                Sg_SetDispMode(0, 0);
                g_MovieDispMode = 0;
            }
            MovieEndMessageAndCamera();
            MovieReleaseTaskAndWork();
            if (g_MovieSavedRenderStatus & 0x1000000) {
                yiRenderEnable(0x1000000);
            }
            return 1;
        }
        return 0;
    case 2:
        if (g_MovieMemWorkAlloc == 0) {
            return 1;
        }
        if (g_MovieMemDataAlloc == 0) {
            return 1;
        }
        MovieStopMemMovie();
        break;
    }
    return 1;
}

void mpegstrendsub(void *, int);

void MovieStopAndRelease(void)
{
    switch (g_MovieMode) {
    case 1:
        if (g_MovieWorkBase == 0 || g_MovieReady == 0) {
            return;
        }
        g_MovieWork->b50772 = 0;
        mpegstrendsub(g_MovieWork, 0);
        if (g_MovieDispMode != 0) {
            Sg_SetDispMode(0, 0);
            g_MovieDispMode = 0;
            MovieEndMessageAndCamera();
            MovieReleaseTaskAndWork();
        } else {
            MovieEndMessageAndCamera();
            MovieReleaseTaskAndWork();
        }
        if (g_MovieSavedRenderStatus & 0x1000000) {
            yiRenderEnable(0x1000000);
        }
        break;
    case 2:
        if (g_MovieMemWorkAlloc == 0 || g_MovieMemDataAlloc == 0) {
            return;
        }
        MovieStopMemMovie();
        break;
    }
    g_MovieReady = 0;
    g_MovieMode = 0;
}

int Native_b004_MovieClose_Result(int a, int b, Arg68 r)
{
    return 0;
}

int Native_b005_DebugPrint(Actor *actor, AtelOpState *unused, ScriptCtx *op)
{
    if (g_MovieWorkBase != 0)
    {
        if (g_MovieReady == 0)
            return 0;
        if (AtelPopStackInteger(actor, op) == 0)
            MovieClearFlags(0x40);
        else
            MovieSetFlags(0x40);
    }
    return 0;
}

int Native_b006_MovieSetDolby(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    g_MovieDolbyFlag = v % 2;
    return 0;
}

void MovieSetDolbyFromSaveOption(void) {
    u64 tmp = MsGetSaveMenu()->options.bytes[0];
    if ((tmp >> 7) != 0) {
        g_MovieDolbyFlag = 1;
    } else {
        g_MovieDolbyFlag = 0;
    }
    if (g_MovieWorkBase != 0) {
        g_MovieWork->w50714 = g_MovieDolbyFlag;
        g_MovieWork->w506C8 = g_MovieDolbyFlag;
    }
}

s32 Native_b007_DebugPrint(Actor *arg0, AtelOpState *unused1, ScriptCtx *arg2)
{
    s32 value0;
    s32 value1;

    value0 = AtelPopStackInteger(arg0, arg2);
    value1 = AtelPopStackInteger(arg0, arg2);
    D_0030D3F8 = value0;
    D_0030D3F4 = value1;
    return 0;
}

void Native_b008_DebugPrint(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int flags = AtelPopStackInteger(a, ctx);
    u8 *path = AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx));

    op->movie.flags = flags;
    op->movie.path = path;
}

int Native_b008_DebugPrint_Poll(Actor *a, AtelOpState *op) {
    return TkSndIsRead_thunk() ? 0 : 5;
}

extern s8 _mov_g_MovieMemInUse __asm__("g_MovieMemInUse");
extern char g_MovieAssertPictureFlgZero[];
extern u8 g_MovieAssertBuffOrgNull[];
void MovieMemDecodeTask(MovieWork *work);
void MovieStartById(int id, int flags);
int MovieStr_InitFileSource(char *a, char *b, S58FE54 *e, int f);
void MovieViewer_PlayLoopTask(void);

extern char g_MovieAssertCdReadModePc[];

void MovieStartByName(char *a0, char *a1, int arg2)
{
    int a2 = arg2;
    int new_var2;
    sptr s0;

    {
        register sptr d50 __asm__("$2") = g_MovieWorkBase; /* DEBT(REG): test the existing playback allocation in v0 before initialization. */
        if (d50 != 0) {
            movie_err(g_MovieAssertBuffOrgNull, g_MovieSrcFileName, 0x564);
        }
    }
    new_var2 = 0x15;
    if (D_0078E498.mode != 0) {
        movie_err(g_MovieAssertCdReadModePc, g_MovieSrcFileName, 0x565);
    }
    if (_mov_g_MovieMemInUse != 0) {
        movie_err(g_MovieAssertPictureFlgZero, g_MovieSrcFileName, 0x566);
    }
    g_MovieCameraMatrixActive = 0;
    g_MovieCloseStep = 0;
    g_MovieMessageActive = 1;
    g_MovieFrameOutFlag = 0;
    s0 = sa_task_buff_size_get(1);
    {
        SaTaskGroup *t = sa_task_init2(1, (void *)0x1B00000, 0);
        s16 (*f10)(int) = D_0078E498.f10;
        u8 *p68;
        register u8 *p6c __asm__("$3"); /* DEBT(REG): retain a separate v1 base for the second playback counter. */
        u8 *p50;
        __asm__("" : "+r"(f10) : "r"(a2)); /* DEBT(ORDER): load the group selector before writing the task group. */
        s0 += 0x1B00000;
        *(SaTaskGroup *volatile *)&g_MovieTaskGroup = t;
        __asm__("" : "+r"(s0) : "r"(f10)); /* DEBT(ORDER): keep the work address calculation after the callback load. */
        p68 = (u8 *)0x590000;
        p6c = (u8 *)0x590000;
        __asm__("" : "+r"(p68), "+r"(p6c) : "r"(s0)); /* DEBT(ORDER): materialize separate bases for both playback counters. */
        p50 = (u8 *)0x590000;
        __asm__("" : "+r"(p50) : "r"(p6c)); /* DEBT(ORDER): load the allocation base after the second counter base. */
        *(void *volatile *)&g_MovieWork = (void *)s0;
        *(volatile sptr *)(p50 - 0x1B0) = s0;
        *(s32 *)(p68 - 0x198) = 0;
        *(s32 *)(p6c - 0x194) = 0;
        f10(new_var2);
    }
    g_MovieWork->b50764 = 0x15;
    {
        int d400 = *(volatile s32 *)&g_MovieDispMode; /* DEBT(FAKE): keeps the load before the call setup */
        MovieStr_InitFileSource(a1, a0, g_MovieWork, d400);
    }
    {
        int m = a2 & 0x12000;
        g_MovieWork->w505C0 |= m;
    }
    g_MovieWork->b5075F = g_MovieDispMode;
    g_MovieWork->b50760 = -1;
    g_MovieWork->b50761 = 0;
    g_MovieWork->b5076C = 1;
    g_MovieWork->b5076E = (a2 >> 11) & 1;
    g_MovieTaskGroup->call.streamWithGroup(MovieViewer_PlayLoopTask, 1, 0, g_MovieTaskGroup);
    MovieSetFlags(0x100);
    g_MovieReady = 1;
    g_MovieMode = 1;
}

extern char g_MovieAssertCdModePc[];
extern char g_MovieAssertPtrNotNull[];
extern char g_MovieAssertPtrFirstByteNonZero[];
void MovieStartByName(char *, char *, int);
void MovieMemReadAndDecodeTask(MovieWork *work);

int Native_b008_MovieStartPath_Result(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    char buf0[0x40];
    char buf1[0x40];
    register SysVt *cd __asm__("$18"); /* DEBT(REG): retain the CD interface in s2 across task setup. */
    sptr s0;
    u8 *str;
    int flags;
    register AtelOpState *p __asm__("$19") = op; /* DEBT(REG): keep the flags base in s3 across CD setup. */
    int i;
    int j;

    cd = GetCD();
    __asm__("" : "+r"(p), "+r"(cd)); /* DEBT(ORDER): separate the flags base from the path base before GetCD. */
    if (g_MovieWorkBase != 0) {
        movie_err(g_MovieAssertBuffOrgNull, g_MovieSrcFileName, 0x5A0);
    }
    if (cd->mode != 0) {
        movie_err(g_MovieAssertCdModePc, g_MovieSrcFileName, 0x5A1);
    }
    if (_mov_g_MovieMemInUse != 0) {
        movie_err(g_MovieAssertPictureFlgZero, g_MovieSrcFileName, 0x5A2);
    }
    g_MovieCameraMatrixActive = 0;
    g_MovieCloseStep = 0;
    g_MovieMessageActive = 1;
    g_MovieFrameNo = 0;
    g_MovieFrameOutFlag = 0;
    s0 = sa_task_buff_size_get(1);
    {
        SaTaskGroup *t = sa_task_init2(1, (void *)0x1B00000, 0);
        s0 += 0x1B00000;
        *(SaTaskGroup**)&g_MovieTaskGroup = t;
    }
    *(uptr *)&g_MovieWorkBase = s0;
    g_MovieWork = (S58FE54 *)s0;
    str = op->movie.path;
    flags = p->movie.flags;
    if (str == 0) {
        movie_err(g_MovieAssertPtrNotNull, g_MovieSrcFileName, 0x5BC);
    }
    {
        register s16 (*f10)(int) __asm__("$2"); /* DEBT(REG): keep the indirect CD call target in v0. */
        if (str[0] == 0) {
            movie_err(g_MovieAssertPtrFirstByteNonZero, g_MovieSrcFileName, 0x5BD);
            f10 = cd->f10;
        } else {
            f10 = cd->f10;
        }
        __asm__("" : "+r"(f10)); /* DEBT(ORDER): fetch the CD callback before clearing playback counters. */
        D_0058FE68 = 0;
        D_0058FE6C = 0;
        f10(0x15);
    }
    g_MovieWork->b50764 = 0x15;
    i = 0;
    while (1) {
        buf0[i] = str[i];
        buf1[i] = str[i];
        if (str[i] == 0) {
            break;
        }
        i++;
    }
    j = i;
    if (j != 0) {
        j--;
        if (j > 0 && (u8)buf1[j] != '/' && (u8)buf1[j] != '.') {
            do {
                j--;
            } while (j > 0 && ((u8 *)buf1)[j] != '/' && ((u8 *)buf1)[j] != '.');
        }
        if ((u8)buf1[j] != '.') {
            buf1[i] = '.';
            buf0[i] = '.';
            j = i;
        }
    }
    buf1[j + 1] = 'd';
    buf1[j + 2] = 'a';
    buf1[j + 3] = 't';
    buf1[j + 4] = '\0';
    buf0[j + 1] = 's';
    buf0[j + 2] = 'z';
    buf0[j + 3] = '\0';
    MovieStartByName(buf0, buf1, flags);
    return 0;
}

void MovieSetDispMode(int v) {
    g_MovieDispMode = v;
}

void MovieClearFlagBit16(void) {
    if (g_MovieWorkBase != 0) {
        g_MovieWork->w505C0 &= 0xFFFEFFFF;
    }
}

int yiGetRenderStatus(void);
void yiRenderDisable(int);

void rcuiSceneInit(void)
{
    int r = yiGetRenderStatus();
    int m;
    g_MovieSavedRenderStatus = r;
    m = 0x1000000;
    m = r & m;
    if (m != 0) {
        yiRenderDisable(0x1000000);
    }
}

void MovieGetCdFileInfo(int, int *, int *);
int MovieStr_InitCdSource(int a, int b, int c, int d, S58FE54 *e, int f);

void MovieStartById(int a0, int a1)
{
    char buf0[0x40];
    char buf1[0x40];
    int v80;
    int v84;
    sptr s0;
    SysVt *cd;

    if (g_MovieWorkBase != 0) {
        movie_err(g_MovieAssertBuffOrgNull, g_MovieSrcFileName, 0x5FF);
    }
    if (_mov_g_MovieMemInUse != 0) {
        movie_err(g_MovieAssertPictureFlgZero, g_MovieSrcFileName, 0x601);
    }
    g_MovieCameraMatrixActive = 0;
    g_MovieCloseStep = 0;
    g_MovieMessageActive = 1;
    g_MovieFrameNo = 0;
    g_MovieFrameOutFlag = 0;
    s0 = sa_task_buff_size_get(1);
    g_MovieTaskGroup = sa_task_init2(1, (void *)0x1B00000, 0);
    s0 += 0x1B00000;
    g_MovieWorkBase = s0;
    g_MovieWork = (S58FE54 *)s0;
    cd = GetCD();
    MovieGetCdFileInfo(a0, &v80, &v84);
    cd->f10(v80);
    D_0058FE68 = 0;
    D_0058FE6C = 0;
    if (cd->mode == 0 && *(s8 *)&D_005661F4 == 0) {
        u8 *str = (u8 *)cd->fileName.pc(v84);
        int i = 0;
        while (1) {
            buf0[i] = str[i];
            buf1[i] = str[i];
            if (str[i] == 0) {
                break;
            }
            i++;
        }
        i--;
        if ((u8)buf1[i] != '.') {
            do {
                i--;
            } while (((u8 *)buf1)[i] != '.');
        }
        buf1[i + 1] = 'd';
        buf1[i + 2] = 'a';
        buf1[i + 3] = 't';
        buf1[i + 4] = '\0';
        MovieStr_InitFileSource(buf1, buf0, g_MovieWork, g_MovieDispMode);
    } else {
        int id1 = v84 + 1;
        int p0 = cd->f04(id1);
        register int (*f14)(int) __asm__("$3") = cd->f14; /* DEBT(REG): retain the size callback in v1 across the sector lookup. */
        int p1 = f14(id1);
        int p2 = cd->f04(v84);
        int p3 = cd->f14(v84);
        MovieStr_InitCdSource(p0, p1, p2, p3, g_MovieWork, g_MovieDispMode);
    }
    if (a0 == 0x2E) {
        g_MovieWork->b50773 = 1;
    } else {
        g_MovieWork->b50773 = 0;
    }
    g_MovieWork->b50764 = v80;
    g_MovieWork->w505C0 |= (a1 & 0x12000);
    g_MovieWork->b5075F = g_MovieDispMode;
    g_MovieWork->b50760 = -1;
    g_MovieWork->b50761 = 0;
    if (a0 == 0x20) {
        g_MovieWork->b5076C = 0;
    } else {
        g_MovieWork->b5076C = 1;
    }
    g_MovieWork->b5076E = (a1 >> 11) & 1;
    {
        SaTaskStart fn = g_MovieTaskGroup->call.start;
        fn(MovieViewer_PlayLoopTask, 1, 0);
    }
    MovieSetFlags(0x100);
    g_MovieMode = 1;
    g_MovieReady = 1;
}

void Native_b000_MovieStart(Actor *a, int *out, ScriptCtx *ctx)
{
    int x;
    int y;

    TkSndIsRead_thunk();
    x = AtelPopStackInteger(a, ctx);
    y = AtelPopStackInteger(a, ctx);
    out[0] = x;
    out[1] = y;
}

int Native_b000_MovieStart_Poll(void) {
    return TkSndIsRead_thunk() ? 0 : 5;
}

int Native_b000_MovieStart_Result(int a, int *b) {
    MovieStartById(b[1], b[0]);
    return 0;
}

void Native_b009_MovieCameraWait(void) {
}

int Native_b009_MovieCameraWait_Poll(void)
{
    u32 f;

    if (g_MovieWorkBase == 0 || g_MovieReady == 0) {
        return 5;
    }
    f = g_MovieWork->w505C0;
    if (f & 0x8000) {
        return 5;
    }
    if (!(f & 0x100)) {
        return 5;
    }
    if (f & 0x200) {
        MovieClearFlags(0x100);
    }
    return 0;
}

int Native_b009_MovieCameraWait_Result(int a, int b, Arg68 r)
{
    return 0;
}

void MovieReleaseStartHold(void)
{
    u32 f;

    if (g_MovieWorkBase != 0 && g_MovieReady != 0) {
        f = g_MovieWork->w505C0;
        if (!(f & 0x8000)) {
            if (f & 0x100) {
                MovieClearFlags(0x100);
            }
        }
    }
}

int MovieCalcMemWorkSize(const MovieHeader *header) {
    /* Reserve alignment slack, then round the allocation to a cache line. */
    return (sizeof(MovieWork) + 0x3F + 0x3F) & ~0x3F;
}

void MovieStartFromMemory(int flags, MovieHeader *a1, int a2, MovieWork *a3, SaTaskGroup *group)
{
    SaTask *task;
    MovieWork *p;

    if (_mov_g_MovieMemInUse != 0) {
        movie_err(g_MovieAssertPictureFlgZero, g_MovieSrcFileName, 0x6CC);
    }
    _mov_g_MovieMemInUse = 1;
    g_MovieTaskGroup = sa_task_init2(1, group, 0);
    g_MovieMemDataAlloc = (sptr)a1;
    g_MovieMemWorkAlloc = (sptr)a3;
    g_MovieMemWork = a3;
    a3->stop = 0;
    a3->bytes = a2;
    a3->buffer = a1;
    g_MovieMemWork->ownsBuffers = 0;
    task = g_MovieTaskGroup->call.movie(MovieMemDecodeTask, 0, 0);
    p = g_MovieMemWork;
    task->args.movie = p;
    if (flags & 0x400) {
        g_MovieMemFrameTbp = p->tbp0 = 0;
        g_MovieMemFrameTbp = p->tbp1 = 0xD00;
    } else {
        g_MovieMemFrameTbp = p->tbp0 = 0x2F00;
        g_MovieMemFrameTbp = p->tbp1 = 0x2F00;
    }
    g_MovieMemWork->source = -1;
    g_MovieMemWork->flags = flags & 0x480;
    g_MovieMemWork->frameReady = 0;
    g_MovieMemWork->frame = 0;
    g_MovieMemWork->dither = 0;
    if (flags & 0x800) {
        g_MovieMemWork->output16 = 1;
        if (flags & 0x1000) {
            g_MovieMemWork->dither = 1;
        }
    } else {
        g_MovieMemWork->output16 = 0;
    }
    g_MovieMemActive = 1;
    g_MovieMode = 2;
}

void MovieGetCdFileInfo(int c, int *a, int *b)
{
    if ((u32)(c - 0x68) < 0x11) {
        *b = c - 0x32;
        *a = 0x31;
    } else {
        *b = g_MovieIdCdTable[c];
        *a = g_MovieIdCdTable[c + 1];
    }
}

int Native_b00a_MovieStartPicture_Result(Actor *a0, AtelOpState *unused, ScriptCtx *a2)
{
    register MovieWork *r_3_1 __asm__("$3");
    int v0;
    int v4;
    int flags;
    int id;
    SysVt *cd;
    int size;
    SaTask *task;
    MovieWork *p;
    int one;

    flags = AtelPopStackInteger(a0, a2);
    id = AtelPopStackInteger(a0, a2);
    if (_mov_g_MovieMemInUse != 0) {
        movie_err(g_MovieAssertPictureFlgZero, g_MovieSrcFileName, 0x773);
    }
    one = 1;
    _mov_g_MovieMemInUse = one;
    cd = GetCD();
    MovieGetCdFileInfo(id, &v0, &v4);
    cd->f10(v0);
    size = cd->f14(v4);
    g_MovieTaskGroup = sa_task_init(1);
    g_MovieMemWorkAlloc = (sptr)user_malloc(sizeof(MovieWork) + 0x3F, 10, g_MovieSrcFileName, 0x781);
    g_MovieMemDataAlloc = (sptr)user_malloc(size + 0x3F, 10, g_MovieSrcFileName, 0x782);
    {
        sptr buf = g_MovieMemDataAlloc;
        r_3_1 = (MovieWork *)((g_MovieMemWorkAlloc + 0x3F) & ~(uptr)0x3F);
        g_MovieMemWork = r_3_1;
        r_3_1->stop = 0;
        r_3_1->bytes = size;
        r_3_1->buffer = (MovieHeader *)((buf + 0x3F) & ~(uptr)0x3F);
    }
    {
        int keep5;
        r_3_1 = g_MovieMemWork;
        r_3_1->ownsBuffers = one;
        g_MovieMemWork->group = v0;
    }
    task = g_MovieTaskGroup->call.movie(MovieMemReadAndDecodeTask, 0, 0);
    p = g_MovieMemWork;
    task->args.movie = p;
    if (flags & 0x400) {
        g_MovieMemFrameTbp = p->tbp0 = 0;
        g_MovieMemFrameTbp = p->tbp1 = 0xD00;
    } else {
        g_MovieMemFrameTbp = p->tbp0 = 0x2F00;
        g_MovieMemFrameTbp = p->tbp1 = 0x2F00;
    }
    {
        MovieWork *p3 = g_MovieMemWork;
        int tmp4;
        *(s32 *)&p3->frameReady = 0;
        tmp4 = v4;
        *(u32 *)&p3->flags = flags & 0x480;
        *(s32 *)&p3->source = tmp4;
        *(s32 *)&p3->frame = 0;
        p3->dither = 0;
        if (flags & 0x800) {
            p3->output16 = 1;
            if (flags & 0x1000) {
                p3->dither = 1;
            }
        } else {
            p3->output16 = 0;
        }
    }
    g_MovieMemActive = 1;
    g_MovieMode = 2;
    return 0;
}

int MovieCheckEndAndRelease(void)
{
    int f;

    switch (g_MovieMode) {
    case 1:
        if (g_MovieWorkBase == 0) {
            return 1;
        }
        if (g_MovieWork->w505C0 & 0x8000) {
            if (g_MovieDispMode != 0) {
                Sg_SetDispMode(0, 0);
                g_MovieDispMode = 0;
                MovieEndMessageAndCamera();
                MovieReleaseTaskAndWork();
                if (g_MovieSavedRenderStatus & 0x1000000) {
                    yiRenderEnable(0x1000000);
                }
                return 0;
            }
            MovieEndMessageAndCamera();
            MovieReleaseTaskAndWork();
            if (g_MovieSavedRenderStatus & 0x1000000) {
                yiRenderEnable(0x1000000);
            }
            return 1;
        }
        return 0;
    case 2:
        if (g_MovieMemWorkAlloc == 0) {
            return 1;
        }
        f = g_MovieMemWork->flags;
        if (f & 0x80) {
            return 0;
        }
        if (f & 0x2000) {
            MovieStopMemMovie();
            return 1;
        }
        return 0;
    }
    return 1;
}

void Native_b00b_MovieDestroyWait(void) {
}

int Native_b00b_MovieDestroyWait_Poll(void) {
    if (g_MovieWorkBase == 0) {
        return 5;
    }
    return (g_MovieWork->w505C0 & 0x1000) ? 5 : 0;
}

int Native_b00b_MovieDestroyWait_Result(int a, int b, Arg68 r)
{
    return 0;
}

void Native_b001_MovieWait(int a, int *p) {
    *p = 0;
}

int Native_b001_MovieWait_Poll(int a, int *p)
{
    int f;

    switch (g_MovieMode) {
    case 1:
        if (g_MovieWorkBase == 0) {
            return 5;
        }
        if (*p == 0) {
            if (g_MovieWork->w505C0 & 0x8000) {
                *p = 1;
                if (g_MovieDispMode != 0) {
                    Sg_SetDispMode(0, 0);
                    g_MovieDispMode = 0;
                }
                MovieEndMessageAndCamera();
                MovieReleaseTaskAndWork();
            }
            return 0;
        }
        if (g_MovieSavedRenderStatus & 0x1000000) {
            yiRenderEnable(0x1000000);
        }
        return 5;
    case 2:
        if (g_MovieMemWorkAlloc == 0) {
            return 5;
        }
        f = g_MovieMemWork->flags;
        if (f & 0x80) {
            return 0;
        }
        if (f & 0x2000) {
            MovieStopMemMovie();
            return 5;
        }
        return 0;
    }
    return 5;
}

int Native_b001_MovieWait_Result(int a, int b, Arg68 r)
{
    return 0;
}

int MovieIsActive(void) {
    return g_MovieWorkBase != 0;
}
