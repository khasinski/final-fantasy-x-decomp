#ifndef FFX_GLOBALS_H
#define FFX_GLOBALS_H

/* Every global of the image, declared exactly once, sorted by address. */

#include "ffx/types.h"

extern Chr *g_ChrPool; /* character pool base */
extern s32 g_ChrPoolCount; /* pool size */
extern void *g_SgPacketPtr;
extern RegEntry g_SgRegTable[];
extern ChrVector g_SgLightDir0;
extern s8 g_ChrDumpMotEv;
extern s8 g_ChrGuiTalkA;
extern s8 g_ChrGuiTalkB;
extern s16 g_ChrMouthTh;
extern V2Vec4 g_SgLightColorMatrix[4];
extern s8 D_00303690;
extern s32 D_003036A0;
extern s8 EnableClothSystem;
extern s8 g_ChrDrawParaEdit;
extern s8 g_ChrDrawFourceSpec;
extern s8 g_ChrDrawDisableSpec;
extern s32 g_ChrEffectTexLinear;
extern s8 g_ChrSkipNextSetPos3;
extern s32 g_ChrDefaultMoves[];
extern s32 g_ChrMotionHalf;
extern s32 D_003038E0;
extern s8 g_SgPlayerCameraFollowFlags;
extern s8 g_SgExecFrames;
extern s32 g_SgIgnoreID;
extern s32 g_SgAccCurrentRequest;
extern s8 g_SgClearIgnoreCount;
extern s8 g_SgClearIgnoreZFlag;
extern float g_SgCameraRef[];
extern sptr g_SgUserName; /* address of the user name */
extern s32 g_SgFrameStepFixed;
extern float g_SgFrameStepScale;
extern s32 g_SgScreenWidth;
extern s32 g_SgScreenHeight;
extern s32 g_SgMemErrorIgnore;
extern s32 g_SgPcReadErrIgnore;
extern s8 g_SgCaptureMode;
extern s8 g_SgCaptureFilter;
extern s32 g_SgCaptureFramesLeft;
extern float g_SgIdMaxStepHeight;
extern s32 g_SgMapDirSelect;
extern u8 g_TkFirstCallFlag;
extern void (*g_HddMenuEnterFunc)(void);
extern void (*g_HddMenuFunc)(void);
extern KernelMonsterRecord *g_KernelMonsterRecords;
extern RcbgMainWork *g_pMainWork; /* the original name, from an assert string */
extern RcefTaskCtrl g_RcefTaskSched;
extern int g_RcefMainColorActive;
extern int g_RcefMainShakeActive;
extern int g_RcefMainBlurActive;
extern u8 g_ScreenMatrix[];
extern u8 ms_camera_matrix[]; /* camera matrix: MsCameraMatrix writes it, MsCopyCameraMatrix copies it */
extern MsScreen ms_screen[3];
extern MsCameraState g_MsCameras[];
extern MsCameraState *ms_camera_now;
extern s32 ms_effect_camera_flag;
extern s32 g_MsRndSeed; /* seed of the LCG in c_1ABFD8.c (x * 0x5D588B65 + 0x3C35) */
extern s8 g_MsMenuTextPreloadIds[];
extern GameState btl;
extern s8 g_BtlStatus;
extern s8 g_BtlEncountRequest;
extern u8 g_BtlCameraState;
extern u8 g_BtlEncountFade;
extern u8 g_BtlDebugCameraSleepOn;
extern s8 g_BtlDebugLookAll;
extern s8 g_BtlMapCircleOn;
extern ExcelTable *g_MsRomPlyCommandTable;
extern ExcelTable *g_MsRomMonCommand1Table;
extern ExcelTable *g_KernelMonMagic2;
extern ExcelTable *g_MsPlayerDataTable;
extern ExcelTable *g_MsRomItemTable;
extern ExcelTable *g_MsRomAbilityTable;
extern ExcelTable *g_KernelCtbBase;
extern u16 *g_BtlEffectFiles;
extern W5OffTbl *g_BtlMotBin;
extern ExcelTable *g_StatusRom;
extern struct Oef2Hdr *g_BtlEffectData;
extern BattleFormation *g_MsBtlFormationTable; /* sceneBanks[1].data */
extern u8 *g_MsBtlEncounterFile; /* GameState.encounterData */
extern u8 g_BtlStartedByScript;
extern u8 g_BtlEncountOn;
extern BattleCommandQueue g_BtlCommandCue;
extern u8 g_BtlRandPosFlag;
extern BattleCommand g_BtlMimic; /* btl.mimicCommand */
extern s32 g_BtlGilAmount;
extern u8 g_BtlReadCueCount;
extern u8 g_BtlMainPhaseStarted;
extern s32 g_BtlStreamStandbyId;
extern u8 g_BtlParty[]; /* party order: 3 front slots first; MsSetLimitParty scans 7 entries, ms_native_action 18 */
extern u8 g_MsPartyReserveList[17];
extern s32 g_BtlScriptTargets;
extern s32 g_BtlParsedCommand;
extern s32 g_BtlLastMagic2;
extern s32 g_BtlVoiceStreamId;
extern s32 g_MsVoiceSystemMessage;
extern s32 g_BtlDebugFrameCounter;
extern s16 g_BtlPendingUseItem;
extern s16 g_BtlGameOverEffect;
extern s8 g_BtlStartReady;
extern s8 g_MsBattleCursorType;
extern s8 g_BtlUnderwater;
extern u8 g_BtlEffectWaitFlag;
extern u8 g_BtlEffectOverlayBusy;
extern s8 g_BtlFirstAttack;
extern u8 g_BtlRetargetDuringCommand;
extern s8 g_BtlTurnEndActor;
extern s8 g_BtlSummonExchanged;
extern u8 g_BtlEndForced;
extern u8 g_BtlSetCommandFlag;
extern u8 g_BtlCameraVisibleChanged;
extern u8 g_BtlEscapeRule;
extern u8 g_BtlMenuSkipOn;
extern s8 g_BtlSummonLimit;
extern s8 g_BtlAnimaChainOff;
extern s8 g_BtlRandomTargetCount;
extern s8 g_BtlChrMotionOutStarted;
extern u8 g_BtlNoSummonReturn;
extern s8 g_BtlCounterOn;
extern s8 g_BtlMessageOff;
extern u16 g_MsBtlReadCueWeaponModels[];
extern BtlPlyWin *btl_ply_win;
extern SaveData g_SaveData;
extern u8 g_SaveAbilityMap[];
extern u8 g_SaveWalkMap[];
extern SaveMenu g_SaveMenu;
extern s32 g_SaveBattleCount;
extern SaveCommandPanel g_SaveMenuPanel;
extern s32 g_SaveGil; /* gil, clamped to 0..999999999 by MsSetGIL */
extern u8 g_SaveInParty[3];
extern s32 g_SaveYoujinbouCom;
extern s32 g_MsYoujinbouType;
extern u8 g_SaveEventFlags[];
extern u8 D_0031D31C[];
extern u16 g_SaveItemCheck[16];
extern u16 g_SaveItemUse[16];
extern u16 g_SaveMonsterMeet[32];
extern u16 g_SaveMonsterDefeat[32];
extern SaveEquipment g_SaveEquipment[200];
extern PartySlot g_SavePartySlots[];
extern SaveCharacterName g_SaveChrNames[];
extern BattleDamagePercent g_MsDamagePercentMods[31];
extern BattleStatusEffect g_StatusTable[12 + 1]; /* includes terminator */
extern BattleEffectTables g_BtlEffectTables;
extern BattleStatusEffect g_StatusTable2[16 + 1]; /* includes terminator */
extern BattleRewards btlgetdata;
extern BattleRewards btlgetdata_mes;
extern volatile int g_TkMenuHddCopyTaskActive; /* DEBT(VOLATILE): set by another menu task, not by an interrupt; the only evidence is the code of TkMenuCtrlHdd */
extern int g_SqsPlayMode;
extern int g_SqsDebugFlags;
extern volatile int g_SqsStandbyCounts[2]; /* requests sent and done; the SIF RPC end callback (interrupt) advances it */
extern int *g_SqsRpcSendBuf;
extern int *g_SqsStandbyRpcSendBuf;
extern int *g_SqsRpcRecvBuf;
extern int *g_SqsStandbyRpcRecvBuf;
extern void (*g_SaDecodeMethods[])(u8 *p, void *dst, int *out);
extern s8 g_ReadChgNameInited;
extern T6_PrOps g_AbmapPppProps[];
extern int g_AbmapRunning;
extern int g_AbmapPppInitDone;
extern HeapCfg g_AbmapPppHeapCfg;
extern u8 g_NkzAuronLimitButtonDataTable[][0x20]; /* 0x20-byte entries (asm indexes with sll 5) */
extern ObjTable g_pppOtList;
extern int g_pppFpDispFlag;
extern int g_pppFpPointLightNext;
extern int g_pppFpPointLightMax;
extern int g_pppFpPointLightMask;
extern int g_pppFpHeapDisplayFlag;
extern int g_pppFpPacketSize;
extern int g_pppFpPacketUsed;
extern int g_pppFpPacketPeak;
extern int g_pppFpHeapUsed;
extern int g_pppFpHeapMaxUse;
extern struct YanagiGridWork *g_pppDrawMdlInfActive;
extern u32 g_KeRandSeed;
extern u8 g_KeLnsLpTPhaseCounter;
extern OpCharacterStatus owu_chr_status[OP_CHARACTER_COUNT];
extern ScriptThread *g_OpActiveThread; /* active script thread during command execution */
extern OpEffectStatus owu_eff_status[OP_EFFECT_STATUS_COUNT];
extern sptr owu_chr_hd[OP_CHARACTER_COUNT];
extern u8 owu_chr_drawoff_back[OP_CHARACTER_COUNT];
extern u8 owu_chr_drawoff[OP_CHARACTER_COUNT];
extern s16 g_SndDefaultCommonWaveList[16];
extern int g_TkIopModLoadedMask;
extern int g_TkHddEnable;
extern s8 ffx_debugmode;
extern GsGParam g_SceGsGParam;
/* DEBT(FAKE): the original codegen keeps the access out of the jr delay slot, which only a volatile
 * access gives (decomp-permuter, ~700k iterations without type mutations: no plain form matches).
 * No interrupt user known for these sound-module bytes. */
extern volatile u8 g_TkLang;
extern volatile u8 g_FFXVideoMode;
extern u8 g_TkTGSFlag;
extern volatile u8 g_FFXAsiaMode;
extern struct _reent *_impure_ptr;
#define stderr (_impure_ptr->_stderr)
extern int g_SceFsSema; /* kernel semaphore id stored from CreateSema and passed to WaitSema/SignalSema */
extern s32 g_TkBuildDateStringA;
extern s32 g_TkBuildDateStringB;
extern const s8 g_FFXPcFlag; /* never written by the program */
extern s32 g_ChrAllocateErr;
extern s32 g_ChrHandleCursor;
extern s8 g_ChrMemMoveTrigger;
extern s32 g_ChrFunctionHistoryIdx;
extern ChrFunctionHistory g_ChrFunctionHistory[];
extern s32 g_ChrTexTbp;
extern s32 g_ChrTexCbp;
extern struct ChrTimHeader *g_ChrTimHeader;
extern u8 g_SgRegBytes[];
extern Blk64 g_ChrCameraMatrix;
extern Blk64 g_ChrScreenMatrix;
extern V2Vec4 g_SgLightDirMatrix[4];
extern s32 g_ChrFuka[];
extern float g_SgWaterSurfaceY;
extern float g_SgWaterLimitY;
extern s32 g_ChrGuiCalcNormal;
extern s8 g_ChrCalcNormalRequest;
extern Chr *g_ChrCalcNormCursor;
extern s8 g_ChrEnableTexture;
extern s8 g_ChrDrawIcon;
extern s8 g_ChrDrawIcon2;
extern s8 g_ChrTextureAnimOn;
extern s8 g_ChrTexFixedUploaded;
extern u8 g_ChrShadowMode;
extern u8 g_ChrShadowSemi;
extern u8 g_ChrShadowColor;
extern u8 g_ChrShadowColorG;
extern u8 g_ChrShadowColorB;
extern s8 g_ChrDrawSituation;
extern SgPointLight *g_SgPLightList; /* entry array */
extern s32 g_SgPLightCount; /* entry count */
extern s32 g_SgMfifoSide;
extern s32 g_SgMfifoBase;
extern volatile s32 g_SgMfifoBusyWaits; /* volatile: DMA fromSPR busy-wait spin counter */
extern s32 g_SgMfifoFullWaits;
extern s8 g_ChrPacketCull;
extern s8 g_ChrPacketShadow;
extern s8 g_ChrPacketSpecular;
extern s8 g_ChrPacketShadowTexture;
extern s8 g_ChrPacketTexture;
extern s8 g_ChrPacketFSpecular;
extern s8 g_ChrPacketShadowColorR;
extern s8 g_ChrPacketShadowColorG;
extern s8 g_ChrPacketShadowColorB;
extern u8 g_ChrPacketShadowSemi;
extern float g_ChrPacketSpecSize;
extern float g_ChrPacketSpecCoefficient;
extern s8 g_ChrPacketSpecColorR;
extern s8 g_ChrPacketSpecColorG;
extern s8 g_ChrPacketSpecColorB;
extern s8 g_ChrPacketSpecColorA;
extern s32 g_ChrPacketChrName;
extern u8 D_0057EB74;
extern u32 g_ChrPacketMaterialTable; /* addresses of the materials */
extern float g_ChrEffectColorR;
extern float g_ChrEffectColorG;
extern float g_ChrEffectColorB;
extern s32 g_ChrEffectPacket;
extern CacheEntry g_CacheHandles[100];
extern CacheEntry *g_CacheHandleList[100];
extern s32 D_0057F5E0;
extern sptr g_EffectPacketWritePtr;
extern s32 g_EffectPacketSize;
extern s16 g_EffectPacketTexIdx;
extern s16 g_EffectPacketMat;
extern s16 g_EffectPacketPrg;
extern s16 Ch_EffectTexAttr;
extern float D_0057F640;
extern s8 g_ChrClothParaEdit;
extern float g_ChrClothY;
extern float g_ChrClothXZ;
extern Chr *g_SgPlayerChr;
extern s32 g_SgPlayerInputUp;
extern s32 g_SgPlayerInputDown;
extern s32 g_SgPlayerInputRight;
extern s32 g_SgPlayerInputLeft;
extern s8 g_SgLRButtonMode;
extern s8 g_SgExecSpecialSpeed;
extern s8 g_SgExecStep;
extern s8 g_SgPlayerDiving;
extern void *g_ChrTexImageUploads;
extern struct ChrTextureUpload *g_ChrTexClutUploads;
extern s32 D_0057F6B8;
extern s32 D_0057F6BC;
extern s32 D_0057F6C0;
extern ChrTextureInfo g_ChrSpecularInfo;
extern s32 g_SgVramAddrDraw;
extern s32 g_SgVramAddrDisp;
extern s16 g_SgAccAlpha;
extern s16 g_SgBlurAmount;
extern s16 g_SgFlashCounter; /* g_SgFlashCmd.counter, declared separately */
extern s16 g_SgFilterCounter; /* counter of the filter FxSlot at g_SgFilterCmd (written by Sg_FilterAdd), declared separately */
extern s16 g_SgFadeCounter;
extern s32 g_SgFocusEnable;
extern s8 g_SgAccDrawMapEnable;
extern s8 g_SgAccDrawChrEnable;
extern s8 g_SgAccBgEnable;
extern s32 g_SgMouseCameraEnable;
extern u8 g_SgSymLoaded;
extern struct Elf32Sym *g_SgSymFound;
extern s8 g_SgViewerMode;
extern s8 g_SgViewerProgram;
extern s8 g_SgDispMode;
extern s8 g_SgDispModeBef;
extern s8 g_SgMovieGomiAvoid;
extern s8 g_SgEnableCalcMap;
extern s8 g_SgEnableCalcChr;
extern s8 g_SgEnableCalcCam;
extern s8 g_SgEnableDrawMap;
extern s8 g_SgEnableDrawChr;
extern s8 g_SgEnableDrawGui;
extern s8 g_SgEnableDrawMenu;
extern s8 g_SgMainScreenIndex;
extern s8 g_SgMapAlphaFast;
extern s8 g_SgTkAnti;
extern s8 g_SgEffectRoutineEnable;
extern s8 g_SgResource9;
extern s8 g_SgEnableChDrawMain;
extern s8 g_SgPause;
extern SgTimer g_SgCounters;
extern SgTimer g_SgCountersSnapshot;
extern s32 g_SgVif1IntrTime;
extern s8 g_SgKeepFps;
extern s32 g_SgMenuResult;
extern u8 g_SgMemCheck;
extern u8 g_SgMemFast;
extern s32 g_SgGsPacketIndex;
extern GsDmaPkt *g_SgGsPacket;
extern u8 *g_SgDbBufferCur; /* write cursor of a record stream (advanced by 4 in c_11E180.c) */
extern s32 g_SgPcReadSize;
extern s8 g_SgCaptureSelect;
extern s8 g_SgCaptureGui;
extern s8 g_SgTkAntiEnable;
extern float g_SgIdScale;
extern struct GuideSrc *g_SgIdMapPtr;
extern s8 g_SgIdEffectTableIndex;
extern s8 g_SgIdShadeFlag;
extern s8 g_SgMapEnableShade;
extern s32 g_TkCtrlStepDone;
extern s32 g_TkEventJumpDelay;
extern s32 g_TkStartMapId;
extern s32 g_TkStartMapEventIndex;
extern s32 g_TkLocalStartMapId;
extern s32 g_TkLocalStartMapEventIndex;
extern s32 g_TkEncountCounterEventStart;
extern u8 g_TkDebugMenuStatus;
extern u8 g_TkOutputEncount;
extern u8 g_TkVU1ChainRequest;
extern u8 g_TkHddErrReported;
extern u8 g_TkSavedLang;
extern s32 g_TkCycleCounter;
extern SqsMusicHeader g_TkSqsMusicHeader;
extern u8 g_TkFFXConfig[];
extern AtelRumbleBank g_TkCommonVibrate;
extern s32 g_TkSqsMusicHeaderSize;
extern Matrix4 g_YnSeaMatrix; /* sea matrix of Yn_SeaSetMatrix, Yn_SeaResetMatrix and Yn_SeaGetMatrix */
extern s32 g_MsDebugBattleLabel;
extern s32 g_BtlMonScriptBinCount;
extern BattleSoundBank *g_MsBtlReadSoundBank;
extern MsAtelRegistry g_MsAtelRegistry[3];
extern s32 g_MsAtelRequestCount;
extern s8 g_MsAtelCamActive;
extern void *g_MsAtelCamScript;
extern MsAtelRequestTable *g_MsAtelCamRequestTable;
extern BtlChr *g_MsBtlChrMemBase; /* BTL_CHR_MAX records, allocated by MsBtlChrGetMem */
extern BtlChr *g_MsBtlMonTable;
extern BtlWeapon *g_MsBtlChrWeaponMem; /* BTL_WEAPON_MAX records (MsGetWeapon) */
extern BtlChr g_MsBtlDummyChr; /* returned by MsGetChr for ids without a record */
extern BtlItemSlot *g_BtlItemMem;
extern s32 g_BtlOrderCount;
extern u8 g_BtlOrders[];
extern s32 g_BtlDebugCameraSleep;
extern BattleEffectOverlay *g_MsEventEffectOverlay;
extern s8 g_MsEventEffectState;
extern BattleEffectScript *g_MsDebugEffectScript;
extern s32 g_MsEventEffectId;
extern struct Oef2Hdr *g_MsEtEffectBuf;
extern void *g_TOPktCursor; /* GS display-list write cursor: lw, store packet words, sw advanced pointer (238 loads, 413 stores) */
extern Task *g_TkMenuItemGearWindow;
extern u8 g_MenuAbilityStatusPlateTick;
extern Task *g_TkMenuItemListWindow;
extern Task *g_TkMenuItemImportantWindow;
extern Task *g_TkMenuItemTargetWindow;
extern u16 g_TkMenuHelpAppliedParam;
extern int g_TkMenuHelpParamLow;
extern int g_SqsStraightStreamSendFlags;
extern int g_SqsBattleWaveSendFlags;
extern int g_SqsBattleWaveSendBlockedFlags;
extern int g_SqsIopStatus[]; /* status words that the sound IOP module writes (address sent in SqsInitIop); [4] is the straight playback index */
extern int g_SqsStraightIopPlaybackIndex;
extern int g_SqsShoutPlayState;
extern int g_SqsVoicePlayFlag;
extern int g_SqsStraightStreamIopStatus;
extern int g_SqsStraightStreamAreaSize;
extern int g_SqsStraightStreamActive;
extern int g_SqsStraightHalfReadyMask;
extern void (*g_SqsStandbyEndFunc)(int);
extern int g_SqsStandbyEndFuncArg;
extern int g_SqsMusicStartFlag;
extern int g_SqsVoiceStartFlag;
extern int g_SqsShoutStartFlag;
extern char *g_ReadChgNamePatterns[16];
extern char *g_ReadChgNameReplacements[16];
extern AbmWork *lpamng;
extern struct PppMngFull g_AbmapPppMng;
extern ExcelTable *g_AbmapExcelTable;
extern ExcelTable *g_AbmapSphereParams;
extern void *g_AbmapGifPackets[2];
extern AbmMenuState *g_AbmapMenuState;
extern HeapMgr *g_PppCurrentHeapMgr;
extern ParticleModelMatrix g_pppWorldMatrix[1];
extern Vec4 g_pppWorldViewMatrix[4]; /* particle view matrix */
extern Vec4 g_pppWorldScreenMatrix[4]; /* projected particle matrix */
extern Vec4 g_pppChrScale; /* particle axis scale */
extern int g_pppUpdatePaused;
extern u8 *g_pppPacketPtr; /* write cursor of a packet buffer (read at start, written back at end: c_2567F0.c) */
extern Slot80 g_pppFpSlotTable[];
extern HeapMgr g_pppFpHeapMgr;
extern HeapMgr g_OpPartHeapMgr;
extern FpPdtTbl *g_pppFpPdt;
extern ParticleAttachment g_pppFpAttachments[];
extern Oef2SoundQueue g_OpOef2SoundQueue;
extern s8 g_OpTimedActiveIds[]; /* per bank: ordered list of active record ids, -1 = end */
extern OpTimedCallback g_OpTimedCallbacks[OP_TIMED_CAPACITY]; /* records, bank * 0x20 + id */
extern HandlePool g_OpusHandlePool;
extern SysFlags g_OpSysFlags;
extern u8 g_OpTexVdispLoadTrigger;
extern u8 g_OpWotTrigger;
extern s8 g_OpDebugMode;
extern s32 g_TkThreadSemas[];
extern s32 g_TkBgThreadIds[]; /* thread ids */
extern s32 g_TkBGThreadSemas[]; /* semaphore ids */
extern void (*g_TkBgThreadFuncs[])(void);
extern s32 g_TkSyncVSema; /* semaphore id */
extern SemaParam g_TkSyncVSemaParam;
extern s32 g_TkThreadIds[3];
extern void (*g_TkThreadFuncs[3])(void); /* handlers installed by TkSetSyncVCallback */
extern s32 g_TkBusyWaitCounter;
extern s32 g_TkControlerOpenMask[2]; /* per-port bit mask of connected slots */
extern TkControler g_TkControlerPads[2][1]; /* [port][slot] */
extern u8 g_TkPadInfo[2][1][32]; /* [port][slot] data of scePadRead */
extern PadBuffer g_TkPadBuffers[2][1]; /* [port][slot] DMA buffers */
extern u8 g_TkPadButtonMap[2][1][16]; /* [port][slot] button-bit remap tables */
/* volatile: shared with the vblank interrupt handler VsyncHandler (sync ... ei, registered via
 * TkSetVsyncHandler), which bumps B100/B110 in TkIncSyncVCounter and stores GS_CSR into B134; TkSyncV
 * polls B100 and reads B130/B134 in the main thread. */
extern volatile s32 g_TkSyncVDICount;
extern volatile s32 g_TkSyncVActive;
extern volatile s32 g_TkSyncVCounter;
extern volatile s64 g_TkTotalSyncVCounter; /* frame counter */
extern volatile s32 g_TkLastSyncVCounter;
extern s32 g_TkSoundSyncVFlag;
extern s32 g_TkSoundSyncVFlag2;
extern s32 g_TkSoundSyncVFlag3;
extern volatile s32 g_TkGsCsrSaved;
extern volatile s32 g_TkGsCsrLatest;
extern s32 D_0078B138[]; /* parallel to g_TkSyncHTable */
extern s32 g_TkSyncHTable[];
extern s32 g_SndStreamBusyFlags;
extern s32 g_SndShoutStreamBusy;
extern s32 g_SndVagStreamBusy;
extern s32 g_SndStandbyVoiceFlag;
extern s32 g_SndDataSendingFlag;
extern u32 g_SndStandbyBusy;
extern s32 g_SndStreamDVDSectorCount;
extern SndFootStatus g_SndFoot3dMask;
extern SndFootStatus g_SndFootMask;
extern SndFootStatus g_SndKinuMask;
extern SndFootStatus g_SndEventMask;
extern s32 g_SndFootKickStay;
extern AtelSoundRecord *g_SndFoot3dCtrl;
extern u32 *g_SndEventSoundTable; /* table: word 0 = entry count, entries follow (SndKickFootEvent) */
extern int g_SndIopSoundStatus[];
extern s32 g_SndPcToActorFoot[16];
extern s32 g_SndNowPlayMusic[1]; /* single handle slot, -1 = none (c_2D6260.c loops run i < 1) */
extern SndClearQueEntry g_SndClearQueue[17];
extern s32 g_SndClearQueueCount; /* number of queued commands */
extern SndStreamState g_SndStandbyState;
extern SndStreamState g_SndShoutStreamState;
extern SndStreamState g_SndVagStreamState;
extern u8 g_SndMusicMute;
extern u8 g_SndSepLockFlag;
extern u8 g_SndSoundMode;
extern u8 g_SndSoundType;
extern u8 g_TkSndKickFlag;
extern u8 g_TkSndLastKickId;
extern u8 g_SndSpuMemorySortSwitch;
extern s32 g_SndStreamFileNameTimer;
extern int g_SndBattleMusicDataSize;
extern char g_SndStreamFileName[];
extern char g_SndCurStreamFileName[];
extern int g_TkMcPortSel;
extern int g_TkMcExecPort;
extern int g_TkMcDebugLock;
extern int g_TkMcLoadFilePos[];
extern SysVt g_CdSys;
extern CdReadRequest g_CdChannels[64];
extern CdDecodeWork g_CdDecodeWork;
extern int g_CdModuleFileBase;
extern s16 *g_CdModuleFileTable;
extern fp_number_type g_FpTheNanDf; /* libgcc fp-bit.c __thenan_df (all-zero CLASS_SNAN), returned by nan() for inf-inf, 0*inf, 0/0, inf/inf */
extern fp_number_sf g_FpTheNanSf; /* libgcc fp-bit.c __thenan_sf, the single-precision counterpart */
extern OpDebugControls g_OpDebugControls;

/* DMA from scratchpad channel control register; hardware clears STR (bit 8). */
#define DMA_FROM_SPR_CHCR (*(volatile u32 *)0x1000D000) /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */

extern s32 g_TOAlbhedFlg;


extern float g_ChrPacketLocalWorldMatrix[4][4];
extern s32 g_SgPadHeld;
extern u8 g_SgPadRightStickX;
extern u8 g_SgPadRightStickY;
extern char g_SgStringWorkBuf[];
extern char g_AtelCardPathBuf[];
extern s32 g_HddSystemCnfSize;
extern u8 g_TONameSeparatorMacro[];
extern s16 g_TkMenuMainBaseX;
extern s16 g_TkMenuMainBaseY;
extern s16 g_TkMenuMainRowStep;
extern s16 g_TOChrPlateHpIconX;
extern s16 g_TOChrPlateHpIconY;
extern s16 g_TOChrPlateHpX;
extern s16 g_TOChrPlateHpY;
extern s16 g_TOChrPlateMpIconX;
extern s16 g_TOChrPlateMpIconY;
extern s16 g_TOChrPlateMpX;
extern s16 g_TOChrPlateMpY;
extern s16 g_MenuMainCmdWindowX;
extern s16 g_MenuMainCmdWindowY;
extern s16 g_MenuMainOptionRowStep;
extern s16 g_TkMenuMainPlateAX;
extern s16 g_TkMenuMainPlateAY;
extern s16 g_TkMenuMainPlateAW;
extern s16 g_TkMenuMainPlateBX;
extern s16 g_TkMenuMainPlateBY;
extern s16 g_TkMenuMainPlateBW;
extern s16 g_TkMenuMainPlateBIconOfsX;
extern s16 g_TkMenuMainPlateBIconOfsY;
extern s16 g_TkMenuMainPlateBTextOfsX;
extern s16 g_TkMenuMainPlateBTextOfsY;
extern s16 g_TOBtlStatusWinX;
extern s16 g_TOBtlStatusWinY;
extern s16 g_TOBtlStatusWinWidth;
extern s16 g_TOBtlStatusWinRowStep;
extern s16 g_TOBtlStatusWinPartOfsX;
extern s16 g_TOBtlStatusWinPartOfsY;
extern s16 g_TOBtlStatusWinParamOfsX;
extern s16 g_TOBtlStatusWinParamOfsY;
extern s16 g_TOBtlParamPlateW;
extern s16 g_TOBtlParamPlateH;
extern u8 g_TOBtlParamPlateColorR;
extern u8 g_TOBtlParamPlateColorG;
extern u8 g_TOBtlParamPlateColorB;
extern u8 g_TOBtlParamPlateColorA;
extern s16 g_TOBtlParamPlateHpIconOfsX;
extern s16 g_TOBtlParamPlateHpIconOfsY;
extern s16 g_TOBtlParamPlateHpValueOfsX;
extern s16 g_TOBtlParamPlateHpValueOfsY;
extern s16 g_TOBtlParamPlateMpIconOfsX;
extern s16 g_TOBtlParamPlateMpIconOfsY;
extern s16 g_TOBtlParamPlateMpValueOfsX;
extern s16 g_TOBtlParamPlateMpValueOfsY;
extern s16 g_TOBtlGaugeFrameX;
extern s16 g_TOBtlGaugeFrameY;
extern s16 g_TOBtlGaugeFrameW;
extern s16 g_TOBtlGaugeFrameH;
extern s16 g_TOBtlGaugeFillOfsX;
extern s16 g_TOBtlGaugeFillOfsY;
extern s16 g_TOBtlGaugeFillH;
extern s16 g_TOBtlSummonListX;
extern s16 g_TOBtlChangeListY;
extern s16 g_TOBtlSummonListRowPitch;
extern s16 g_TOBtlChangePrimNameOfsX;
extern s16 g_TOBtlChangePrimShapeOfsX;
extern s16 g_TOBtlChangePrimShapeOfsY;
extern s16 g_TOBtlCtbWindowX;
extern s16 g_TOBtlCtbWindowY;
extern s16 g_TkMn2IShopRowWidth;
extern sptr g_OpGlobalPacketCursor;
extern char g_SgEmptyStr[];
extern s32 g_HddResourceSize;

#endif /* FFX_GLOBALS_H */
