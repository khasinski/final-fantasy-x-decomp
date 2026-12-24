#ifndef FFX_S4_H
#define FFX_S4_H


/* single-byte flags in the system block next to btl (set/read by script opcodes in c_1EE1C8) */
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

/* Work of the overdrive windows (src/game/menu/to/to_218A78.c). */
typedef struct TidusLimitWindow { /* g_TOBtlTidusLimitWin */
    s16 state;
    s16 x;
    s16 y;
    s16 width;
    s16 targetLeft; /* the cursor must stop between these */
    s16 targetRight;
    s16 targetWidth;
    s16 cursorX;
    s16 cursorSpeed;
    u8 pad12[2];
    s32 targetColor;
} TidusLimitWindow;

typedef struct LuluLimitWindow { /* g_TOBtlLuluLimitWin */
    s16 state;
    s16 x;
    s16 y;
    s16 width;
    s32 color0;
    s32 color1;
    s16 countX;
    s16 countY;
    s16 fill;
    u8 turns; /* full stick turns towards the next spell */
    u8 casts; /* number of spells */
    u8 pad18;
    s8 seq[16]; /* last stick directions */
    s8 seqCount;
    u8 pad2A[2];
} LuluLimitWindow;

typedef struct AuronLimitWindow { /* g_TOBtlAuronLimitWin */
    s16 state;
    s16 x;
    s16 y;
    s16 h6;
    s16 position; /* next button to press */
    u8 padA[2];
    s32 buttonCount;
    u16 *buttons; /* ends with 0xFFFF */
} AuronLimitWindow;

extern AuronLimitWindow g_TOBtlAuronLimitWin;
extern TidusLimitWindow g_TOBtlTidusLimitWin;
extern LuluLimitWindow g_TOBtlLuluLimitWin;

void TOMkpShapeThreePartBar(int x, int y, int w);
void TOMkpBaseMesFont(void *text, int x, int y, int clut);
void TOMkpBtlLimitLuluMidareCounter(int value, int x, int y, u32 rgba);
void TODrawBoxXYWHC2FW(int x, int y, int w, int h, int leftColor, int fullColor, int maxw);

u16 *MsGetSaveWindow(int id, int mode, s32 *count);
void TOMkpPadButtonData(int buttons, int x, int y);

extern s16 g_TOBtlLibraWinRectX;
extern s16 g_TOBtlLibraWinRectY;
extern char g_TOBtlLibraSeqBlib[]; /* string in rodata */

void TOPlaceMessageWindow(int id, int x, int y, int w, int h);
void TODVDFileStartRead(int group, int id, void *buffer);
void _TOBtlDrawLibraLeft(int x, int y);
void _TOBtlDrawLibraRight(int x, int y);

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

void TOSeqCtrl(int bank);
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
