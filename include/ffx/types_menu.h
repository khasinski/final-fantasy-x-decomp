#ifndef FFX_TYPES_MENU_H
#define FFX_TYPES_MENU_H

/* ======== types from the 0x1F9xxx-0x2237B0 GS packet builders, text and UI (w6) ======== */

/* One GIF A+D entry: GS register data followed by the register address. */
typedef struct {
    u64 data;
    u64 reg;
} GsAdPacket;

typedef struct {
    unsigned long NLOOP : 15;
    unsigned long EOP : 1;
    unsigned long pad16 : 16;
    unsigned long id : 14;
    unsigned long PRE : 1;
    unsigned long PRIM : 11;
    unsigned long FLG : 2;
    unsigned long NREG : 4;
    unsigned long REGS0 : 4;
    unsigned long REGS1 : 4;
    unsigned long REGS2 : 4;
    unsigned long REGS3 : 4;
    unsigned long REGS4 : 4;
    unsigned long REGS5 : 4;
    unsigned long REGS6 : 4;
    unsigned long REGS7 : 4;
    unsigned long REGS8 : 4;
    unsigned long REGS9 : 4;
    unsigned long REGS10 : 4;
    unsigned long REGS11 : 4;
    unsigned long REGS12 : 4;
    unsigned long REGS13 : 4;
    unsigned long REGS14 : 4;
    unsigned long REGS15 : 4;
} SgGifTag;

typedef struct {
    unsigned long FBP : 9;
    unsigned long pad09 : 7;
    unsigned long FBW : 6;
    unsigned long pad22 : 2;
    unsigned long PSM : 6;
    unsigned long pad30 : 2;
    unsigned long FBMSK : 32;
} SgFrameBits;

typedef struct {
    unsigned long ZBP : 9;
    unsigned long pad09 : 15;
    unsigned long PSM : 4;
    unsigned long pad28 : 4;
    unsigned long ZMSK : 1;
    unsigned long pad33 : 31;
} SgZbufBits;

typedef struct {
    unsigned long OFX : 16;
    unsigned long pad16 : 16;
    unsigned long OFY : 16;
    unsigned long pad48 : 16;
} SgXyoffsetBits;

typedef struct {
    unsigned long SCAX0 : 11;
    unsigned long pad11 : 5;
    unsigned long SCAX1 : 11;
    unsigned long pad27 : 5;
    unsigned long SCAY0 : 11;
    unsigned long pad43 : 5;
    unsigned long SCAY1 : 11;
    unsigned long pad59 : 5;
} SgScissorBits;

typedef struct GsVideoMode {
    s16 interlace;
    s16 omode;
    s16 ffmode;
    s16 version;
    s32 vimode;
    s32 vblank_id;
} GsVideoMode;

typedef union GsGParam {
    GsVideoMode fields;
    u64 packed[2];
} GsGParam;

typedef struct SgSmode2 {
    u8 bytes[8];
} SgSmode2;

/* DISPFB and FRAME share the nine-bit base address, but not the width field. */
typedef struct SgDispEnv {
    u64 pmode;
    union { u64 value; SgSmode2 raw; } smode2;
    union {
        u64 value;
        u32 words[2];
        struct {
            u64 FBP : 9;
            u64 FBW : 6;
            u64 PSM : 5;
            u64 pad : 44;
        } bits;
    } dispfb;
    u64 display;
    u64 bgcolor;
} SgDispEnv;

/* Eight GIF A+D writes initialized by sceGsSetDefDrawEnv or sceGsSetDefDrawEnv2. */
typedef struct SgDrawBits {
    SgFrameBits frame;
    u64 frameReg;
    SgZbufBits zbuf;
    u64 zbufReg;
    SgXyoffsetBits xyoffset;
    u64 xyoffsetReg;
    SgScissorBits scissor;
    u64 scissorReg;
    GsAdPacket prmodecont;
    GsAdPacket colclamp;
    GsAdPacket dthe;
    GsAdPacket test;
} SgDrawBits;

typedef struct SgDrawPackets {
    GsAdPacket frame;
    GsAdPacket zbuf;
    GsAdPacket xyoffset;
    GsAdPacket scissor;
    GsAdPacket prmodecont;
    GsAdPacket colclamp;
    GsAdPacket dthe;
    GsAdPacket test;
} SgDrawPackets;

typedef union SgDrawEnv {
    SgDrawBits bits;
    SgDrawPackets ad;
} SgDrawEnv;

/* The game uses both GS contexts. OP and Sphere Grid copy context 1 only. */
typedef struct SgDBuffDc {
    SgDispEnv disp[2];
    struct {
        SgGifTag tag;
        SgDrawEnv draw[2];
        u64 clear[12];
    } page[2];
} SgDBuffDc;

/* Position of the first drawing context relative to the start of the buffer. */
#define SG_DRAW_OFFSET(i) (offsetof(SgDBuffDc, page[0].draw) + (i) * sizeof(((SgDBuffDc *)0)->page[0]))

typedef struct SgDBuff {
    SgDispEnv disp[2];
    struct {
        SgGifTag tag;
        SgDrawEnv draw;
        u64 clear[12];
    } page[2];
} SgDBuff;

/* Four-word GS/GIF-style quad (vertex coordinates etc.). */
typedef struct {
    s32 w[4];
} Quad32;

typedef struct V4Rgba4 {
    u8 c[4];
} V4Rgba4;

struct MenuSlot;
typedef s32 (*WindowHandler)(struct MenuSlot *window);

/* g_TOWindowCallbacks has eleven window styles followed by two empty rows. */
typedef struct WindowCallbacks {
    WindowHandler init;
    WindowHandler opening;
    WindowHandler onOpen;
    WindowHandler closing;
    WindowHandler onClose;
    WindowHandler draw;
} WindowCallbacks;

/* TOSetExeWindowArea selects one of two banks of eight windows.
 * Rectangles store left, top, right and bottom in screen coordinates. */
typedef struct MenuSlot {
    s16 active;
    s16 id;
    s16 style;
    s16 progress; /* 0..4096 for the horizontal reveal */
    s16 state;
    u8 pad0A[2];
    s16 timer;
    s16 duration;
    s16 width;
    u8 pad12[2];
    s16 height;
    s16 start[4];
    s16 target[4];
    s16 stepX;
    s16 stepY;
    u8 pad2A[4];
    s16 cur[4];
    V4Rgba4 color;
    u8 pad3A[6];
    WindowHandler init;
    WindowHandler opening;
    WindowHandler onOpen;
    WindowHandler closing;
    WindowHandler onClose;
    WindowHandler update;
    WindowHandler draw;
} MenuSlot;

/* Each shape consists of a count and consecutive texture regions.
 * The three banks contain 85, 110 and 25 shapes respectively. */
typedef struct MenuShapePart {
    u8 u, v;
    s8 dx, dy;
    u16 w, h;
    u16 flipX, flipY;
} MenuShapePart;

typedef struct MenuShape {
    u32 count;
    MenuShapePart parts[0];
} MenuShape;

/* Byte offsets relative to the beginning of this bank. */
typedef struct MenuShapeBank {
    u32 count;
    u32 offset[0];
} MenuShapeBank;

/* Handles in a menu bank are byte offsets from the start of the bank. */
typedef struct MenuSceneBank {
    s32 parameterBuckets[16];
    s32 sceneBuckets[16];
    s32 commandTable;
    u8 pad84[0xC];
    s32 layers[16];
} MenuSceneBank;

typedef struct MenuScene {
    u32 nameOffset;
    u32 groupAndFlags; /* Low 30 bits locate the track group, bit 31 enables playback, bit 30 marks it unfinished. */
    s16 x;
    s16 y;
} MenuScene;

typedef struct MenuParameter {
    u32 nameAndCount; /* Low 24 bits locate the name, high byte counts the values. */
    u32 values[0];
} MenuParameter;

#define MENU_SCENE(base, off) ((MenuScene *)((u8 *)(base) + (off)))

typedef struct U3Rect {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
} U3Rect;

/* Font packet state also saved in the current and previous page slots. */
typedef struct TextItem {
    V4Rgba4 col;
    U3Rect box;
    u8 pad0C[6];
    u8 fontMode; /* 0, 1 or 3, see TOMsgWindow */
    u8 clut;     /* low half: edge, high half: fill (guess) */
} TextItem;

/* CTB window rows move horizontally and vertically in four-frame steps. */
typedef struct CtbWindowEntry {
    s8 active, id;
#if !defined(FFX_MSG_US) && !defined(FFX_MSG_EARLY)
    u8 pad2[2];
    s32 displayedCtb, targetCtb;
#else
    u16 displayedCtb, targetCtb;
#endif
    s8 targetRow, previousRow;
    u8 flags;
    s8 frame;
    s16 x, y;
    int (*step)(struct CtbWindowEntry *entry);
} CtbWindowEntry;

typedef struct CtbSlideSteps {
    s8 dx[4];
} CtbSlideSteps;


/* ======== types from the 0x2237B0-0x24CC70 UI/menu state handlers (w7) ======== */

/* Area 0x2237B0-0x24CC70: UI/menu state-handler callbacks (Task/FlagRec objects), pad-flag toggles,
   party-slot accessors (PartySlot) and GS packet helpers. No source-file name string found. */

/* Vertical bounds used by the animated menu scissor. */
typedef struct MenuClipBounds {
    u8 pad00[0x14];
    s32 y;
    u8 pad18[4];
    s32 height;
} MenuClipBounds;

struct Task;
typedef int (*MenuSelectionCheck)(struct Task *window, int index, int action);
typedef void (*MenuWindowCallback)(struct Task *window);
typedef int (*MenuWindowCloseCheck)(struct Task *window);

typedef struct MenuChoice {
    u8 *label;
    u8 *help;
    s32 width;
} MenuChoice;

typedef union MenuChoiceWord {
    u8 *text;
    s32 width;
} MenuChoiceWord;

enum {
    MENU_CHOICE_STRIDE = sizeof(MenuChoice) / sizeof(MenuChoiceWord),
    MENU_CHOICE_HELP = offsetof(MenuChoice, help) / sizeof(MenuChoiceWord),
    MENU_CHOICE_WIDTH = offsetof(MenuChoice, width) / sizeof(MenuChoiceWord)
};

/* Window-specific storage is cleared as sixteen words on allocation. */
typedef union MenuWindowData {
    struct { s32 words[16]; } raw;
    struct { struct Task *source; } child; /* window that opened this one */
    struct {
        s32 kind; /* TK_TARGET_PLAYER or TK_TARGET_SUMMON, also indexes the saved cursor */
        s32 effect; /* TK_EFFECT_* */
        s32 side; /* TK_TARGET_LEFT or TK_TARGET_RIGHT */
        s32 unk0c;
        s32 nameWidth; /* maximum of 119 and the measured widths, stored when opened */
    } target;
    struct {
        s32 mode;
        s32 color;
        struct Task *background;
        struct Task *panel;
    } status;
    struct {
        s32 player;
        s32 active;
    } learn;
    struct {
        s32 kind;
        s32 sub;
        s32 page;
        s32 mode;
        s32 width;
    } page;
    struct {
        s32 positions[15]; /* columns followed by the scroll row for each selection */
        s32 count;
    } grid;
    struct {
        u8 *first;
        u8 *second;
        s32 offsetY;
        s32 reserved[11];
        s32 waitForInput;
        s32 style;
    } prompt;
    struct {
        union {
            MenuChoice records[4];
            MenuChoiceWord words[4 * MENU_CHOICE_STRIDE];
        } choices;
        s32 reserved[2];
        s32 cursorOffset;
        s32 hidePlate;
    } list;
    struct {
        struct Task *source;
        sptr item; /* item ID, or address of the SaveEquipment in the gear shop */
        s32 price;
        s32 owned;
        s32 gil;
        s32 inventoryIndex;
    } shop;
    struct {
        s32 color[3];
        s32 alpha;
        s32 alphaStep;
    } map;
} MenuWindowData;

/* Event/task (UI element) record handled by the 0x22xxxx-0x24xxxx state-handler callbacks.
   x00, x04 and x50 are only cleared, by MenuMain_ResetWindow. */
typedef struct Task {
    /* 0x00 */ s32 x00;
    /* 0x04 */ s32 x04;
    /* 0x08 */ MenuWindowCallback onRegister;
    /* 0x0C */ MenuWindowCallback update;
    /* 0x10 */ MenuWindowCallback draw;
    /* 0x14 */ MenuWindowCloseCheck canClose;
    /* 0x18 */ MenuWindowCallback close;
    /* 0x1C */ union {
        s32 step; /* controller state for a full menu */
        MenuSelectionCheck check; /* selection filter for a list window */
    } control;
    /* 0x20 */ s32 startArg; /* argument of MenuStatus_Start, 0: the main menu comes back at the end */
    /* 0x24 */ u8 *message;
    /* 0x28 */ s32 state;
    /* 0x2C */ s16 results[2];
    /* 0x30 */ s16 itemCount;
    /* 0x32 */ s16 firstRow;
    /* 0x34 */ s16 targetRow;
    /* 0x36 */ u8 group;
    /* 0x37 */ u8 playSound;
    /* 0x38 */ s16 transitionStep;
    /* 0x3A */ u16 extent; /* visible rows or total label width for horizontal choices */
    /* 0x3C */ u16 choiceSpacing;
    /* 0x3E */ u8 layer;
    /* 0x3F */ u8 owner;
    /* 0x40 */ u8 active;
    /* 0x41 */ u8 closeRequested;
    /* 0x42 */ u8 requiredSelections;
    /* 0x43 */ u8 listMode; /* argument of MenuItem_OpenListWindow, 0: items, 1: important items, 2: abilities */
    /* 0x44 */ u8 switchMode; /* what L1 and R1 change in a command window, 0: the player, 1: the summon */
    /* 0x45 */ s8 selectionStep; /* negative on cancellation */
    /* 0x46 */ s16 transition;
    /* 0x48 */ s16 selection;
    /* 0x4A */ s16 x;
    /* 0x4C */ s16 y;
    /* 0x4E */ s16 width;
    /* 0x50 */ s16 x50;
    /* 0x52 */ s16 openRatio;
    /* 0x54 */ s16 openStep;
    /* 0x56 */ u16 statMask;
    /* 0x58 */ MenuWindowData data;
} Task;

#define MENU_PAGE(window) (&(window)->data.page)
#define MENU_GRID(window) (&(window)->data.grid)
#define MENU_TARGET(window) (&(window)->data.target)
#define MENU_SHOP(window) (&(window)->data.shop)
#define MENU_MAP(window) (&(window)->data.map)
#define MENU_RAW(window) (&(window)->data.raw)
#define MENU_CHILD(window) (&(window)->data.child)

/* Eleven configuration records at 0x325D60, spaced 0x30 bytes apart. */
typedef struct MenuConfigItem {
    s32 x00;
    s32 count;
    s32 selection;
    s32 enabled;
    void (*initialize)(struct MenuConfigItem *);
    void (*apply)(struct MenuConfigItem *);
    u16 title;
    u16 pad1A;
    struct {
        u16 msg;
        u16 pad;
    } options[2];
    u8 unknown24[0xC];
} MenuConfigItem;

typedef struct FlagRec {
    s16 rect[4]; /* x, y, width, height */
    s32 color0;
    s32 color1;
    s32 shapeLeft;  /* guess, see TkMn2DrawCommonPlateL */
    s32 shapeRight;
} FlagRec;

/* Position read by TkMn2SeqGetPos. */
typedef struct MenuPos {
    s16 x;
    s16 y;
} MenuPos;

/* One row of the list that TkMn2BuildItemList and the menus fill at 0x1D57300, g_TkMn2ListMax rows are in use. */
typedef struct MenuListRow {
    u16 id; /* item, command, equipment or ability */
    u8 b2;  /* DEBT(NAME): state of the row, but the number of items in the item list */
    u8 b3;  /* DEBT(NAME): 1 if the row can be chosen, but the index in the upgrade table (0xFF none) in the upgrade lists */
} MenuListRow;

/* The live and saved timer records each span 0x38 bytes. */
typedef struct SgTimer {
    s32 counters[14];
} SgTimer;


typedef struct MenuCommandEntry {
    u8 group;  /* character or Sphere Grid category, 0xFF terminates the table */
    u8 subgroup;
    u16 id;
} MenuCommandEntry;

/* PAL group 13, tables 19 and 20. Player commands and items extend this record. */
typedef struct BattleActionData {
    /* 0x00 */ BattleTextPair name;
    /* 0x08 */ BattleTextPair help;
    /* 0x10 */ u16 magicEffect[2];
    /* 0x14 */ u8 icon;
    /* 0x15 */ u8 motionType;
    /* 0x16 */ u8 menuFlags;
    /* 0x17 */ u8 submenu;
    /* 0x18 */ u8 commandGroup;
    /* 0x19 */ u8 commandOwner;
    /* 0x1A */ u16 targeting;
    /* 0x1C */ u32 flags;
    /* 0x20 */ u16 attackFlags; /* 0-1 physical/magical, 2 can crit, 3 weapon crit, 4 heals, 5 cures status, 6 9999 limit, 7 99999 limit, 8 steals gil */
    /* 0x22 */ u8 menuTargetFlags;
    /* 0x23 */ u8 damageFlags;
    /* 0x24 */ u8 ctbRank; /* turn delay class (MsGetNextCTB), 3 by default */
    /* 0x25 */ u8 mpCost;
    /* 0x26 */ u8 overdriveCost;
    /* 0x27 */ u8 critBonus;
    /* 0x28 */ u8 damageFormula;
    /* 0x29 */ u8 accuracy;
    /* 0x2A */ u8 power;
    /* 0x2B */ u8 hitCount;
    /* 0x2C */ u8 shatterChance; /* percent, petrified target */
    /* 0x2D */ u8 elements;
    /* 0x2E */ BattleStatusRates status;
    /* 0x54 */ u16 statusMask;
    /* 0x56 */ u16 statMask;
    /* 0x58 */ u8 overdriveKind;
    /* 0x59 */ u8 statIncrement;
    /* 0x5A */ u8 specialBuffs;
    /* 0x5B */ u8 pad5B;
} BattleActionData;

typedef struct PlayerCommandData {
    BattleActionData action;
    u8 commandOrder;
    u8 pad5D[3];
} PlayerCommandData;

typedef struct BattleItemData {
    BattleActionData action;
    u8 pad5C;
    u8 sphereIndex;
    u8 pad5E[2];
} BattleItemData;

typedef struct KeyItemData {
    BattleTextPair name;
    BattleTextPair help;
    u8 category;
    u8 pad11;
    u8 icon;
    u8 menuOrder;
} KeyItemData;

#endif /* FFX_TYPES_MENU_H */
