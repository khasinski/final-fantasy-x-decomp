#ifndef FFX_S6_H
#define FFX_S6_H

#include "common.h"
#include "ffx/oef2.h"

extern char g_NkzIllegalPcNumberFmt[];

void MsEffectReady(int id, int flag);


extern char g_OpuEnLockFieldErrMsg[];
extern char g_OpuEnLockNoChrNoFmt[];
extern char g_OpuEnLockNoWeaponHandleMsg[];

extern int g_TkMn2MainPlateColor0;
extern int g_TkMn2MainPlateColor1;
extern MenuPos g_TkMn2MainPlatePos;
extern s16 g_TkMn2MainPlateHeight;
extern SifDmaTransfer g_SqsSifDmaTransfers[2];
extern int g_SqsSifDmaId;
void TOMenuDrawStatusPlayerPlate(int chr, int x, int y);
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
extern char g_SqsSeBlockSendSizeErrFmt[];
extern char g_SqsSoundTagStr[];


extern char g_PrcPrintPacketGifTagFmt[];
extern char g_PrcPrintPacketUvHeaderMsg[];
extern char g_PrcPrintPacketUvFmt[];
extern char g_PrcPrintPacketXyz2HeaderMsg[];
extern char g_PrcPrintPacketXyz2Fmt[];
extern char g_PrcPrintPacketAdHeaderMsg[];
extern char g_PrcPrintPacketAdDataFmt[];
extern char g_PrcPrintPacketAdAddrFmt[];

void *op_malloc(void *a, int b);
struct OpWeaponTrail;
void op_2point_shadow(struct OpWeaponTrail *list, void *a, void *b);
void opus_get_bone_matrix(void *dst, Chr *chr, int id);
void op_mul_m(void *a, void *b, void *c);

extern int g_SqsStraightPlaybackIndex;
extern SqsStreamStatus g_SqsStraightStreamStatus;
extern char g_SqsStraightPlaybackIndexFmt[];
long __divdi3(long a, long b); /* libgcc: 64-bit divide */

void *TOAddPktBaseMesFontRGBA(void *list, void *text, int x, int y, int clut, int r, int g, int b, int a);
void *TOAdpStrFontMCode(void *list, u8 *text, int x, int y, int clut, int r, int g, int b, int a);
u8 *TOAddPktMesValueRGBA(void *list, int value, int x, int y, int clut, int r, int g, int b, int a);

void *TOAddPktBaseMesFontPlain(void *list, void *text, int x, int y);
void *TOAddPktBaseMesFontLClutRGBA(void *list, int id, void *text, int x, int y, int clut, int r, int g, int b, int a);
extern char g_AbmapDumpBytesHeaderFmt[];
extern char g_AbmapDumpBytesByteNewlineFmt[];
extern char g_AbmapDumpBytesByteFmt[];
extern char g_AbmapDumpBytesNewlineStr[];

extern u8 g_pppScreenMatrix[];
extern int g_AbmapPacketBufIndex;
extern HeapMgr g_AbmapHeapMgr[];
extern u8 g_pppCameraMatrix[];
extern u8 g_pppFpWoodMatrix[];

u8 *TOAdpValueFontLClutRightRGBA(void *list, int value, int x, int y, int clut, int r, int g, int b, int a);

extern u8 g_AbmapKindSizeIndexTable[];
int AbmapRangesOverlap(float a, float b, float c, float d);

void abmap_start_window_tween(int a, int b, int c, int d, int e);
void AbmapShowItemTargets(int a, int b, int c);

#endif
