#ifndef FFX_G4_H
#define FFX_G4_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* ---- #82 c_257810 ---- */

/* ---- #83 c_25A8D0 ---- */
u8 *TOAdpShapeCursorId8Id9(void *p, int mode, int x, int y);

/* ---- #84, #85 c_27EBD8 ---- */


typedef struct ParticleShapePlayer {
    DISC_WORD(ShapeAnimation) *anim;
    ParticleFrameCursor *pos;
    u8 pad8[8];
    ShapeDrawWork shape;
} ParticleShapePlayer;

void KeLnsShpPlay_Step(ParticleShapePlayer *p);
void KeLnsShpPlay_Draw(ParticleShapePlayer *p);

/* ---- #88 c_29B560 ---- */
extern struct Oef2Hdr *g_OpEtEncountOef2Hdr;
void op_et_encount_effect_on(int a, int b);

/* ---- #91, #92 c_2D1D68 ---- */
extern s8 g_TkPadButtonBitTable[];
extern char g_TkPadIllegalControllerFmt[];
int TkFindPadButton(int a, int b, int c);
int TkGetControlerBindAnalogIndex(int a, int b, int c);

/* ---- #93, #94, #95 c_2D6260 ---- */
s32 *SndGetFootSepWork(s32 a, s32 b, s32 c);
s32 SndReportStandbyStatus(int wait);
void SndSetFootSep(s32 a, s32 b, s32 c, s32 d);

/* ---- #96 c_2D9398 ---- */
extern char g_FfxVideoModeFmt[];
void FFXSetVideoMode(int a);

/* ---- #97 c_2DB640 ---- */
#define G4_DMAC_ENABLER (*(volatile u32 *)0x1000F520) /* volatile: DMA D_ENABLER (HW MMIO) */
#define G4_DMAC_ENABLEW (*(volatile u32 *)0x1000F590) /* volatile: DMA D_ENABLEW (HW MMIO) */
u32 sceDmaPause(volatile u32 *p);

/* ---- #98 c_2E9828 ---- */
double __floatdidf(s64 u);

/* ---- #99 c_2F8FC8 ---- */
extern u8 g_Deci2OpenWork[];
typedef struct Deci2OpenArgs { /* arguments of Deci2Call for sceDeci2Open */
    int protocol;
    int argument; /* third argument of the handler, see sceTtyHandler */
    int handler;
    int work;
} Deci2OpenArgs;
int sceDeci2Open(u16 a, int b, int c);

/* ---- #100 c_2FE618 ---- */
extern u8 g_SifRpcVersionString[4];
extern void *g_SceLoadFileVersionString;
int _lf_version(void);

#endif
