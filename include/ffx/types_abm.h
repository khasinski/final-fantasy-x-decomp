#ifndef FFX_TYPES_ABM_H
#define FFX_TYPES_ABM_H

#include "ffx/disc_ptr.h"

/* ======== types from the 0x24DCD0-0x276C38 (w8) ======== */

/* The sentinel holds the count and frame in place of the callback context. */
typedef void (*ListCallback)(void *context, int index, int frame);
typedef struct ListNode {
    struct ListNode *prev;
    struct ListNode *next;
    ListCallback callback;
    union {
        void *context;
        struct {
            u16 count;
            u16 frame;
        } head;
    } u;
} ListNode;

/* Macro type 0 stores text. Numeric types carry a value or lookup key. */
typedef union {
    s32 number;
    void *text;
} MenuMacroValue __attribute__((transparent_union));

/* A row draws either a localized label or a battle command. */
typedef union {
    int commandId;
    u8 *text;
} AbmRowLabel __attribute__((transparent_union));

/* Slot 8 uses the low halfword of arg for the item ID. */
typedef struct AbmMenuEntry {
    AbmRowLabel label;
    u8 disabled;
    u8 pad5[3];
    union {
        u32 word;
        u16 itemId;
    } arg;
} AbmMenuEntry;

struct AbmMenuWindow;
typedef void (*AbmMenuDrawFn)(struct AbmMenuWindow *menu, AbmMenuEntry *entry, int index, int x, int y);
typedef void (*AbmMenuHelpFn)(struct AbmMenuWindow *menu, AbmMenuEntry *entry, int index);
typedef void (*AbmMenuReqFn)(struct AbmMenuWindow *menu, AbmMenuEntry *entry, int index, int confirmed);

typedef struct AbmMenuRect {
    s16 x, y;
    s16 width, height;
} AbmMenuRect;

enum {
    ABM_MENU_COUNT = 12,
    ABM_MENU_CAPACITY = 64
};

enum {
    ABM_SCROLL_IDLE,
    ABM_SCROLL_ROW_UP,
    ABM_SCROLL_ROW_DOWN,
    ABM_SCROLL_PAGE_UP,
    ABM_SCROLL_PAGE_DOWN
};

enum {
    ABM_MENU_ALLOW_CANCEL = 2,
    ABM_MENU_CANCEL_SELECT_SECOND = 4,
    ABM_MENU_SILENT_CONFIRM = 8
};

typedef struct AbmMenuWindow {
    AbmMenuRect start;
    AbmMenuRect bounds;
    u16 startColumns;
    u16 startRows;
    u16 columns;
    u16 rows;
    s16 selection;
    s16 topRow;
    s16 previousTopRow;
    s16 entryCount;
    u16 inset;
    u8 itemsPerRow;
    u8 visible;
    u8 inputFlags;
    u8 showCursor;
    u8 scrollMode;
    u8 scrollProgress;
    u8 showScrollbar;
    u8 collapseFrame;
    AbmMenuRect target;
    u8 resizeFrame;
    u8 pad33;
    void (*update)(struct AbmMenuWindow *menu);
    AbmMenuDrawFn drawEntry;
    AbmMenuHelpFn drawHelp;
    AbmMenuEntry entries[ABM_MENU_CAPACITY];
} AbmMenuWindow;

/* The input request follows the twelve windows in the same allocation. */
typedef struct AbmMenuState {
    AbmMenuWindow windows[ABM_MENU_COUNT];
    s16 activeSlot;
    s16 pad2702;
    AbmMenuReqFn onChoice;
} AbmMenuState;

/* DEBT(NAME): guess, object with a state word at 0x28 and a flag byte at 0x45 (pointed to by g_TkMenuItemGearWindow.. globals) */
typedef struct StateObj {
    u8 pad0[0x28];
    int state;
    u8 pad2C[0x45 - 0x2C];
    u8 flag;
} StateObj;

/* DEBT(NAME): guess, big global work area (lpamng), only the touched members are described */
enum {
    ABM_MAX_LINKS = 5,
    ABM_LINK_VISITING = 1,
    ABM_LINK_BLOCKED = 2,
    ABM_LINK_REACHABLE = 4,
    ABM_LINK_PENDING = 8,
    ABM_COST_PER_LEVEL = 4
};

typedef struct AbmMarker {
    s16 x;
    s16 y;
    s16 z;
    u16 sizeIndex;
    u8 pad08[8];
} AbmMarker;

/* Strip builders copy each pair into the XY lanes of a separate VU vector. */
typedef union AbmLinkSample {
    struct {
        float x, y;
        float rightX, rightY;
        float leftX, leftY;
    } point;
    u64 pairs[3];
} AbmLinkSample;

typedef struct WorkEnt2 {
    u16 nodeA;
    u16 nodeB;
    u16 centerNode;           /* 0xFFFF for a straight link */
    u16 pad06;
    u16 cellA;
    u16 cellB;
    u8 traversedMask;         /* one bit per character, persisted in SaveAbmMap */
    u8 sampleCount;
    u8 linkFlags;
    u8 f0F;
    AbmLinkSample *samples;
} WorkEnt2;

typedef struct WorkEnt {
    s16 x;
    s16 y;
    s16 z;
    u16 parameterId;
    u8 pad08[2];
    u16 cell;
    WorkEnt2 *links[ABM_MAX_LINKS];
    u8 pad20;
    u8 flags;
    u8 selectionFlags;
    u8 pad23;
    u16 quarterCost;          /* 0xFFFF until reached by the movement search */
    u16 reversedIndex;
} WorkEnt;

/* Sphere Grid node and sphere records, groups 7 and 13, tables 17 and 18. */
typedef struct AbmNodeParam {
    BattleTextPair name;
    BattleTextPair help;
    u16 flags;
    u16 commandId;
    u8 amount;
    u8 unk15;
    u8 icon;
    u8 unk17;
} AbmNodeParam;

typedef struct AbmSphereParam {
    BattleTextPair name;
    u16 pad08;
    u16 nodeMask;
    u8 range;
    u8 special;
    u8 unk0E[2];
} AbmSphereParam;

typedef struct AbmSphereRequest {
    AbmSphereParam *tbl;
    int ch;
    int bit;
    int result;
    u8 mask;
} AbmSphereRequest;

typedef struct AbmGridPoint {
    float x;
    float y;
    int w8;
    float wC;
    float v10[4];
    s32 w20;
    s32 w24;
    s32 w28;
    u8 *name;
    s16 nameWidth;
    s16 nameHeight;
    s16 halfLabelHeight;
    s16 labelHeight;
    s16 labelPadding;
    s16 h3A;
    float radius;
    float f40;
    u16 nodeIndex;                 /* grid node index */
    s16 labelOffsetX16;
    s16 labelOffsetY16;
    s16 textOffsetX;
    s16 textOffsetY;
    u8 placement;                  /* marker placement attempt, low two bits select a side */
    u8 b4F;
} AbmGridPoint;

typedef struct AbmOffset {
    s16 x, y;
} AbmOffset;

typedef struct AbmNodeIcon {
    OpShapePacket *active;
    OpShapePacket *inactive;
    OpShapePacket *highlight;
    s16 width;
    s16 height;
    float scale;
    AbmOffset offsets[7];
} AbmNodeIcon;

enum {
    ABM_GRID_COLS = 20,
    ABM_GRID_ROWS = 17,
    ABM_GRID_STRIDE = ABM_GRID_COLS + 1
};

typedef struct AbmGridVtx {
    int x, y, z;
    float q;
} AbmGridVtx;

/* Message shown temporarily in place of the selected row's help text. */
typedef struct AbmNotice {
    u8 *text;
    u8 *firstText;
    u8 *secondText;
    s32 amount;
    s16 kind;
    s16 framesLeft;
} AbmNotice;

typedef struct AbmViewTransition {
    float start;
    float target;
} AbmViewTransition;

typedef struct AbmPad {
    u16 held;
    u16 pressed;
    u16 previous;
    u16 repeat;
    u16 slowRepeat;
    u8 heldFrames[16];
    u8 repeatPhase[16];
} AbmPad;

typedef struct AbmCallbacks {
    void (*update)(void);
    void (*draw)(void);
} AbmCallbacks;

typedef struct GlobalWork {
    s16 markerCount;          /* entries starting at offset 8, drawn by AbmapDrawMap */
    s16 count;
    s16 count2;
    s16 backgroundIndex;
    AbmMarker markers[128];
    WorkEnt ents[1024];       /* 0x0808 */
    WorkEnt2 ents2[1024];     /* 0xA808 */
    s16 ptsF808[8][2];
    AbmNodeIcon icons[130];
    u8 pad11088[8];
    AbmGridPoint points[8];         /* seven character positions and the cursor at 0x112C0 */
    float position[4];        /* 0x11310 */
    float previousPosition[4];
    s32 rotation[4];
    float scale[4];
    union {
        u8 matrix[0x40];
        struct {
            u8 pad[0x30];
            float translation[4];
        } parts;
    } transform;
    u8 m11390[0x40];
    u8 m113D0[0x40];
    u8 m11410[0x40];
    u8 m11450[0x40];
    u8 m11490[0x40];
    Vec4 lightPositions[4];
    Vec4 lightColors[4];
    float lightRadius;
    float pulseSine;
    AbmCallbacks active;      /* 0x11558 */
    AbmCallbacks resume;      /* 0x11560 */
    u8 f11568;
    u8 f11569;
    u8 f1156A;                /* display update busy flag (eiAbmDraw) */
    u8 f1156B;
    u8 currentPlayer;
    u8 previousPlayer;
    u8 portraitSlideMode;
    u8 portraitSlideStep;
    u8 windowSide;           /* selected from the camera bounds in eiAbmCalc */
    u8 windowSlideStep;
    u8 windowSliding;
    u8 f11573;
    u8 f11574;
    u8 pulseLevel;
    u8 pulseScale;
    u8 labelLayoutDirty;
    u8 f11578;
    u8 joinedMask;
    u8 f1157A;
    u8 tiltPreset;
    u8 zoomPreset;
    u8 f1157D;
    s16 tiltFrames;
    s16 zoomFrames;
    u8 pad11582[2];
    AbmViewTransition tilt;
    AbmViewTransition zoom;
    float f11594;
    float f11598;
    float f1159C;
    float f115A0;
    float f115A4;
    WorkEnt2 *animatingLink;
    float gridMinX;
    float gridMinY;
    float gridMaxX;
    float gridMaxY;
    float limitMinX;
    float limitMinY;
    float limitMaxX;
    float limitMaxY;
    s32 moveCost;
    float moveProgress;
    float moveStep;
    float startRadius;
    float targetRadius;
    u16 moveOrigin;
    u16 moveNode;
    u16 moveTarget;
    u16 arcCenter;
    u8 movingPlayer;
    u8 pad115E9[0x115F0 - 0x115E9];
    float moveStart[4];
    /* The installed update callback determines which transition is active. */
    union {
        struct { u8 phase, frame; } move;
        struct { u16 parameterId, nodeIndex; u8 frame; } panel;
    } transition;             /* 0x11600 */
    u8 pad11606[2];
    AbmNotice notice;
    AbmLinkSample *nextSample;
    AbmPad input;             /* 0x11620 */
    u8 pad1164A[2];
    s32 frameCounter;
    s32 pulseFrame;
    s32 fadeFrame;
    u8 pad11658[8];
    AbmGridVtx gridVertices[(ABM_GRID_ROWS + 1) * ABM_GRID_STRIDE];
    u8 visibleCells[ABM_GRID_ROWS * ABM_GRID_COLS];
} GlobalWork;

/* DEBT(NAME): guess, system interface table returned by MenuMain_GetTask */
typedef struct SysIf {
    u8 pad[8];
    void (*fn)(void (*cb)(void), int a, int b);
} SysIf;

/* Each class definition ends in n property descriptors. Each live object
 * stores its current event pointers at the byte offset specified by eventTableOffset. */
typedef struct T6_PrCls T6_PrCls;
typedef struct T6_PrDef T6_PrDef;
typedef struct T6_PrEnt T6_PrEnt;
/* Event stride includes this timestamp and a property-specific payload. */
typedef struct PropertyEvent {
    s32 frameTime;
    u8 payload[0];
} PropertyEvent;
typedef void (*PropertyFrameCb)(ScriptWork *object, PropertyEvent *event, T6_PrEnt *property);
typedef void (*PropertyObjectCb)(ScriptWork *object, T6_PrEnt *property);

typedef struct PppMngFull T6_ColMgr;
typedef void (*PropertyManagerCb)(T6_ColMgr *manager);

typedef struct T6_PrOps {
    u8 pad0[4];
    void (*runClass)(T6_PrCls *cls, T6_PrDef *def, T6_PrEnt *property, int index);
    PropertyFrameCb onFrame;
    PropertyFrameCb afterFrame;
    PropertyManagerCb onStart;
    PropertyManagerCb beforeStep;
    PropertyManagerCb afterStep;
    PropertyObjectCb onCreate;
    PropertyObjectCb onLoop;
    PropertyObjectCb onDelete;
} T6_PrOps;

struct T6_PrEnt {
    DISC_WORD(T6_PrOps) ops;   /* an index in the file */
    u16 eventSize;
    u8 pad6[2];
    DISC_WORD(PropertyEvent) initialEvent;
    DISC_WORD(s32) slot;               /* byte offsets into ScriptWork.data */
};

struct T6_PrDef {
    DISC_WORD(T6_PrDef) next;
    u8 pad4[8];
    s32 skipAfterFrame : 1;
    s32 startTime;
    s32 endTime;
    s32 loopStart;
    s32 loopEnd;
    s32 eventTableOffset;
    s16 prio;
    s16 n;
    T6_PrEnt ent[1];
};

/* Objects of a class are contiguous in the manager list. */
struct T6_PrCls {
    T6_PrDef *def;
    ScriptWork *first;
    s32 spawnTime;
    u16 count;
    u8 callbackIndex;
    u8 padF;
};

typedef struct FpPdtEntry {
    ParticlePose pose;
    s32 initialStatus;
    u32 partIndex;
    float bounds[3];
    u16 effectId;
    u16 secondaryId;
    u8 pad48[2];
    u8 kind;
    u8 rotationOrder;
    u8 pad4C[4];
} FpPdtEntry;

/* PDT fixups replace indices and byte offsets in place. The final node
 * is a sentinel and never enters the live definition chain. */
typedef struct PppPdt {
    s32 duration;
    u8 flags;
    u8 pad5[3];
    u32 callbackOffset;
    u32 classOffset;
    T6_PrDef first;
} PppPdt;

/* Shared by the heap and the effect definition. Shape is the last
 * pointer in each 0x20-byte resource, fixed up by the particle loader. */
typedef struct T6_LtRes {
    s32 pointCount;
    u8 pad4[8];
    s32 tex0Lo;
    s32 tex0Hi;
    DISC_WORD(T6_LtPt) pts;
    DISC_WORD(void) data18;
    DISC_WORD(OmdH) shape;
} T6_LtRes;

typedef struct FpPdtTbl {
    HeapCfg header;
    FpPdtEntry ents[1];
} FpPdtTbl;

enum {
    FP_ATTACH_CHARACTER = 1,
    FP_ATTACH_MAP = 2,
    FP_ATTACH_LOCAL = 4,
    FP_ATTACH_DISPLAY = 8,
    FP_ATTACH_MASK = 0xF,
    FP_HIDDEN = 0x10,
    FP_NORMALIZE_BASIS = 0x20,
    FP_EXTRACT_SCALE = 0x40,
    FP_USE_MATRIX = 0x100
};

typedef struct ParticleAttachment {
    u32 flags;
    union {
        Chr *character;
        int objectId;
        int raw; /* Null check and debug output for either target kind. */
    } target;
    int boneIndex;
    u32 padC;
    float mtx[4][4];
} ParticleAttachment;

#endif /* FFX_TYPES_ABM_H */
