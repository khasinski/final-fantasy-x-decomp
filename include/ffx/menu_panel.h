#ifndef FFX_S4_H
#define FFX_S4_H


/* single-byte flags in the system block next to D_003172F0 (set/read by script opcodes in c_1EE1C8) */
extern s8 g_BtlDebugNoDamageMonster;
extern s8 g_BtlDebugNoDamageParty;
extern s8 g_BtlAutoOff;
extern s8 g_BtlDebugTrace;
extern s8 g_BtlDebugFreeMp;
extern s8 g_BtlDebugNoVariance;
extern s8 g_BtlDebugNoCrit;
extern s8 g_BtlDebugAlwaysHit;
extern s8 g_BtlDebugNoCost;
extern s8 g_BtlDebugAlwaysCrit;
extern s8 g_BtlDebugDamage1;
extern s8 g_BtlDebugDamage10000;
extern s8 g_BtlDebugDamage100000;
extern s8 g_BtlDebugRareSteal;
extern s8 g_BtlDebugApX100;
extern s8 g_BtlDebugGilX100;
extern s8 g_BtlNoOverkill;
extern s8 g_BtlMenuSkipAll;
extern u8 g_BtlFirstAttackSet;
extern u8 g_SavePartySlot0Weapon;

/* colour/alpha pairs for the four draw styles of TOAdpShapeByKind */
extern int g_TOSeqShapeKindGroup0ColorA;
extern int g_TOSeqShapeKindGroup0ColorB;
extern int g_TOSeqShapeKindGroup1ColorA;
extern int g_TOSeqShapeKindGroup1ColorB;
extern int g_TOSeqShapeKindGroup2ColorA;
extern int g_TOSeqShapeKindGroup2ColorB;
extern int g_TOSeqShapeKindGroup3ColorA;
extern int g_TOSeqShapeKindGroup3ColorB;

/* Menu panel work blocks (c_21A660, c_21B9C8). DEBT(NAME): member names are offsets. */
typedef struct S4PanelA { /* g_TOBtlTidusLimitWin */
    s16 state;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
    s16 hC;
    s16 hE;
    s16 h10;
    u8 pad12[2];
    s32 w14;
} S4PanelA;

typedef struct S4PanelB { /* g_TOBtlLuluLimitWin */
    s16 state;
    s16 h2;
    s16 h4;
    s16 h6;
    s32 w8;
    s32 wC;
    s16 h10;
    s16 h12;
    s16 h14;
    u8 b16;
    u8 b17;
    u8 pad18;
    s8 seq[16];
    s8 count;
    u8 pad2A[2];
} S4PanelB;

typedef struct S4PanelC { /* g_TOBtlAuronLimitWin */
    s16 state;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    u8 padA[2];
    s32 wC;
    u16 *w10;
} S4PanelC;

extern S4PanelC g_TOBtlAuronLimitWin;
extern S4PanelA g_TOBtlTidusLimitWin;
extern S4PanelB g_TOBtlLuluLimitWin;

void TOMkpShapeThreePartBar(int a, int b, int c);
void TOMkpBaseMesFont(void *id, int x, int y, int z);
void TOMkpBtlLimitLuluMidareCounter(int a, int b, int c, u32 rgba);
void TODrawBoxXYWHC2FW(int a, int b, int c, int d, int e, int f, int g);

u16 *MsGetSaveWindow(int id, int mode, s32 *count);
void TOMkpPadButtonData(int a, int b, int c);

extern s16 g_TOBtlLibraWinRectX;
extern s16 g_TOBtlLibraWinRectY;
extern char g_TOBtlLibraSeqBlib[]; /* string in rodata */

void TOPlaceMessageWindow(int id, int x, int y, int w, int h);
void TODVDFileStartRead(int group, int id, void *buffer);
void _TOBtlDrawLibraLeft(int a, int b);
void _TOBtlDrawLibraRight(int a, int b);

/* Sound/data load request (c_20B6A8). DEBT(NAME): member names are offsets. */
typedef struct S4Req {
    u8 pad00[4];
    u16 h4;
    u8 pad06[2];
    u16 h8;
    u8 pad0A[6];
    s32 w10;
    u8 pad14[0xC];
    s32 w20;
    s32 w24;
    u16 h28;
    u16 h2A;
    u8 pad2C[4];
    s32 w30;
} S4Req;

extern u8 g_TOFont0PixelBuf[];
extern u8 g_TOFontPixelBuf[];
extern u8 g_TOFont0Widths[];
extern u8 g_TOFont1Widths[];
extern u8 g_TOFont2Widths[];
extern u8 g_TOFont3Widths[];
extern u8 g_TOFont4Widths[];

extern s8 g_TOBtlAuronLimitSuccess;
extern s8 g_TOBtlTidusLimitSuccess;
extern char g_TOBtlAuronLimitSeqBauro[];
extern char g_TOBtlAuronLimitSeqBauro2[];
extern char g_TOBtlTidusLimitSeqBtidu[];
int MsMenuLimitSetRequest(int a, int b, float x, float y);
void SndPlayClick(u32 a);

void TOSeqCtrl(int a);
void TOBtlLoadTargetLists(void);
void TOBtlCtrlStatusWin(void);
void TOBtlCtrlEnemyLimit(void);
void TOBtlCtrlLibraWindow(void);
void TOBtlCtrlLimitTimer(void);
void TOBtlCtrlAuronLimitWindow(void);
void TOBtlCtrlTidusLimitWindow(void);
void TOBtlCtrlLuluLimitWindow(void);
void TOBtlCtrlActiveChrCursor(void);
void TOBtlResetCursorQueue(void);
void TOBtlCtrlHelpWin(void);
void TOBtlCtrlInfoWin(void);
void TOBtlCtrlInfoWinMes(void);
void TOControlMsSetMenuCommand(void);

/* Text panel resource id, origin, and dimensions used by _TOBtlDrawLibraRight. */
extern s16 g_TOBtlLibraChr;
extern s16 g_TOBtlLibraRightRectX, g_TOBtlLibraRightRectY, g_TOBtlLibraRightRectW, g_TOBtlLibraRightRectH;

#endif
