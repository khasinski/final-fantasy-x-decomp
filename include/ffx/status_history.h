#ifndef FFX_S6_H
#define FFX_S6_H

#include "common.h"
#include "ffx/oef2.h"

extern char D_00573DF0[];

void MsEffectReady(int id, int flag);


extern char D_005753E0[];
extern char D_00575408[];
extern char D_00575438[];

extern int g_TkMn2MainPlateColor0;
extern int g_TkMn2MainPlateColor1;
typedef struct S6Pt { s16 x; s16 y; } S6Pt; /* DEBT(NAME) */
extern S6Pt g_TkMn2MainPlatePos;
extern s16 g_TkMn2MainPlateHeight;
extern SifDmaTransfer g_SqsSifDmaTransfers[2];
extern int D_0069C8C0;
void TOMenuDrawStatusPlayerPlate(int a, int b, int c);
u16 TOMenuGetControlPad(void);
u16 TOMenuGetControlPadRep(void);
u16 TOMenuGetControlPadTrg(void);
int TkMenuGetPartyBits(void);
int TkMenuGetCurrentPlayer(void);

int SqsSifDmaStart(int unused, const void *source, int iopAddress, int size);
/* Four successive IOP replies, oldest first. */
typedef struct SqsStatusHistory {
    int oldest, older, previous, current;
} SqsStatusHistory;
extern SqsStatusHistory g_SqsStatusHistory;
extern int g_SqsIopMusicBufAddr;
extern char D_00573770[];
extern char D_005736D8[];


extern char D_005742F8[];
extern char D_00574328[];
extern char D_00574338[];
extern char D_00574340[];
extern char D_00574350[];
extern char D_00574360[];
extern char D_00574370[];
extern char D_00574380[];

void *op_malloc(void *a, int b);
struct OpWeaponTrail;
void op_2point_shadow(struct OpWeaponTrail *list, void *a, void *b);
void opus_get_bone_matrix(void *dst, Chr *chr, int id);
void op_mul_m(void *a, void *b, void *c);

extern int g_SqsStraightPlaybackIndex;
extern SqsStreamStatus g_SqsStraightStreamStatus;
extern char D_005737C8[];
long func_002E9C38(long a, long b); /* DEBT(TYPE): guessed 64-bit divide */

void *TOAddPktBaseMesFontRGBA(void *list, void *a, int b, int c, int d, int e, int f, int g, int h);
void *TOAdpStrFontMCode(void *a, u8 *s, int c, int d, int e, int f, int g, int h, int i);
u8 *TOAddPktMesValueRGBA(void *a, int b, int c, int d, int e, int f, int g, int h, int i);

void *TOAddPktBaseMesFontPlain(void *list, void *a, int b, int c);
void *TOAddPktBaseMesFontLClutRGBA(void *list, int a, void *b, int c, int d, int e, int f, int g, int h, int i);
extern char D_005738C8[];
extern char D_005738E0[];
extern char D_005738F0[];
extern char D_005738F8[];

extern u8 D_006A3A70[];
extern int g_AbmapPacketBufIndex;
extern HeapMgr g_AbmapHeapMgr[];
extern u8 D_006A3970[];
extern u8 D_006A3A30[];

u8 *TOAdpValueFontLClutRightRGBA(void *a, int b, int c, int d, int e, int f, int g, int h, int i);

typedef struct S6Hdr { u8 pad0[0xC]; s16 x; s16 y; } S6Hdr; /* DEBT(NAME) */
extern u8 g_AbmapKindSizeIndexTable[];
int AbmapRangesOverlap(float a, float b, float c, float d);

void abmap_start_window_tween(int a, int b, int c, int d, int e);
void AbmapShowItemTargets(int a, int b, int c);

#endif
