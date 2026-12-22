#ifndef FFX_S1_H
#define FFX_S1_H

#include "ffx/types.h"

int MsEventEffectStart(int v);
int Atel_EffectIdlePoll(int id); /* id is unused, like Atel_EffectEndPoll it takes an effect id */

void AtelMovieReleaseBuffers(int v);

extern u8 D_0030B968[ATEL_SYSTEM_EVENT_COUNT];
extern u8 D_0030B970[ATEL_SYSTEM_EVENT_COUNT];
extern u8 D_0030B978[ATEL_SYSTEM_EVENT_COUNT];
extern AtelSystemEntries D_0030B980;
extern AtelSystemEntries D_0030B990;
extern AtelSystemEntries D_0030B9A0;
extern AtelSystemEntries D_0030B9B0;

extern char D_0056BF00[];
extern char D_0056BF18[];
extern char D_0056BF30[];
extern char D_0056BF48[];
extern char D_0056BF60[];
extern char D_0056BF78[];
extern char D_0056BF90[];



void Atel_SetPartyMask(void);
void Atel_RestoreLights(void);
void TkSetVibrateMaskBit(int a, int b);
void AtelResetForSoftReset(void);
void AtelResetForGameOver(void);
void Atel_SetRunInBattle(void);
void AtelEventRegistFootInfo(ScrBlobQ *p);
void func_00147C38(s32 a, s32 b);
void Atel_BattleEndMapStart(int a);
void AtelRegistBattleEndDone(int a);
void func_00135E28(int a);

void Sg_GlobalSetWind(float, float, float);

extern char D_0056B0D0[];
extern char D_0056B0E8[];
extern char D_0056B100[];
extern char D_0056B118[];
extern char D_0056B138[];
extern char D_0056B158[];
extern char D_0056B178[];
extern char D_0056B198[];
extern s32 D_0058F920;
void MovieGetCdFileInfo(int a, int *b, int *c);
s32 TkCdSize(int a, int b);
int sa_task_buff_size_get(int a);
s32 MovieCalcMemWorkSize(const MovieHeader *header);
int yiFieldTexReadNB();

int yiFieldObjReadNB();

int yiPopRenderState();

int Yn_GuideMapSetMapNo();

void AtelRecoverPreBgPage(void);

int AtelSetGuideMapFlag();

extern s32 D_0058E418;

extern s32 D_0058E428;

extern FieldParticleSnapshot D_0058E490;

extern s32 D_0058E3E4;

int AtelGetSepGroupMask(void);

void AtelEventKickBGSep(ScrBlobQ *p, int flag);

#endif
