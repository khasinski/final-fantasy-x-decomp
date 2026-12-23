#ifndef FFX_TYPES_PLATFORM_H
#define FFX_TYPES_PLATFORM_H

/* ======== types from the 0x2A1778-0x2D6260 (w10) ======== */

/* Globals and prototypes for chunks c_2A1778 .. c_2D6260 (worker 10). */

/* bit per character, set by SndSetFootStatus and its siblings; SndPushFootStatus saves it */
typedef struct SndFootStatus {
    u32 cur;
    u32 saved;
} SndFootStatus;

/* play state of a stream: the flags of this frame are collected in pend and become cur in the next one */
typedef struct SndStreamState {
    u32 cur;
    u32 pend;
    u32 w8;     /* only cleared, by SndInitWork */
} SndStreamState;

/* One sample of a controller, see TkGetControlerHist and its siblings. Button words are active high. */
typedef struct TkControlerHist {
    u8 id;          /* high nibble of the libpad mode byte, 0xFF: no controller */
    u8 press;       /* 1: the pressure mode is on */
    u16 buttons;    /* as read; TkClearControlerHist does not clear it, the next sample compares with it */
    u16 held;       /* the same buttons, for TkGetControlerHist */
    u16 trig;       /* newly pressed */
    u16 trigR;      /* released */
    u16 rept;       /* pressed or repeated */
    u8 analog[16];  /* 0-3: sticks, 4-11: pressure, 12-13: direction keys as axes; neutral is 0x80, for the pressure 0 */
    u16 rept2;      /* rept for buttonsStick */
    u16 buttonsStick;
} TkControlerHist;

typedef struct TkControler {
    TkControlerHist ring[4];
    u8 id;
    u8 result;      /* of Pad_ScanPort, 0: not ready, 1: new data, 2: keep the last sample */
    u8 press;
    u8 infoWait;    /* skips the first scan before scePadInfoMode is asked */
    u8 analog[16];
    s16 repDelay;   /* frames before a held button starts repeating */
    s16 repRate;    /* frames between repeats */
    u16 buttons;
    u16 buttonsStick; /* buttons plus direction bits derived from the left stick */
    u8 head;        /* index of newest ring entry */
    u8 actuatorMode; /* 0: the actuators stay off */
    u8 enabled;     /* 0: every sample is reset */
    u8 state;       /* of the libpad set-up in Pad_ScanPort, 5: ready */
    u16 repCnt[2][4]; /* per-button repeat counters, for buttons and buttonsStick */
    u8 actAlign[6];  /* argument of scePadSetActAlign */
    u8 actShift[2];  /* 8: the controller has no such actuator */
    u8 actDirect[6]; /* argument of scePadSetActDirect */
    u8 actuator[2];  /* requested strength */
} TkControler;

/* ---- c_2D5180: event flag sets / command queue (module name unknown) ---- */


/* Delayed stop of a music or a SEP, see SndExecMusicClearQue. */
typedef struct SndClearQueEntry {
    s16 music;      /* for SndMusicClear, -1: stop the SEP */
    s16 frames;     /* counted down once per call, 0 when done */
    s32 sep;        /* for SndSepStop */
} SndClearQueEntry;

/* libcdvd read mode, the last argument of sceCdRead */
typedef struct sceCdRMode {
    u8 trycount;
    u8 spindlctrl;
    u8 datapattern;
} sceCdRMode;

typedef struct ThreadParam {    /* EE kernel ThreadParam (sceThreadParam layout) */
    s32 status;
    void (*entry)(void *);
    void *stack;
    s32 stackSize;
    void *gpReg;
    s32 initPriority;
    s32 currentPriority;
    u32 attr;
    u32 option;
    s32 waitType;
    s32 waitId;
    s32 wakeupCount;
} ThreadParam;

typedef struct SemaParam {      /* EE kernel SemaParam (sceSemaParam layout) */
    s32 currentCount;
    s32 maxCount;
    s32 initCount;
    s32 numWaitThreads;
    s32 attr;
    s32 option;
} SemaParam;

/* ---- c_2B24F8: timed callback queue (4 banks of 0x20 entries) + DMA helpers ---- */
/* Dispatch and removal take a flat bank offset. IDs are local to a bank. */
enum {
    OP_TIMED_BANK_SIZE = 32,
    OP_TIMED_BANK_0 = 0,
    OP_TIMED_BANK_1 = OP_TIMED_BANK_SIZE,
    OP_TIMED_BANK_2 = 2 * OP_TIMED_BANK_SIZE,
    OP_TIMED_BANK_3 = 3 * OP_TIMED_BANK_SIZE,
    OP_TIMED_CAPACITY = 4 * OP_TIMED_BANK_SIZE
};

typedef struct OpTimedCallback {
    OpTimedHandler fn;
    void *arg0;
    void *arg1;
    u16 count;      /* remaining runs, 0 = unlimited */
    u16 pad;
} OpTimedCallback;

/* ======== types from the 0x2D5000-0x2FFFFF sound wrappers, soft float and libc (w11) ======== */

/*
 * Soft-float support (libgcc fp-bit.c, double flavour) linked into the game.
 * Layout matches libgcc 2.95: struct fp_number_type, FLO_union_type.
 */
typedef unsigned long long fractype;

typedef enum {
    CLASS_SNAN,
    CLASS_QNAN,
    CLASS_ZERO,
    CLASS_NUMBER,
    CLASS_INFINITY
} fp_class_type;

typedef struct {
    fp_class_type class;
    unsigned int sign;
    int normal_exp;
    union {
        fractype ll;
        unsigned int l[2];
    } fraction;
} fp_number_type;

typedef union {
    double value;
    fractype value_raw;
    struct {
        fractype fraction : 52;
        unsigned int exp : 11;
        unsigned int sign : 1;
    } bits;
} FLO_union_type;

typedef union {
    float value;
    unsigned int value_raw;
    struct {
        unsigned int fraction : 23 __attribute__((packed));
        unsigned int exp : 8 __attribute__((packed));
        unsigned int sign : 1 __attribute__((packed));
    } bits;
} FLO_union_sf;

/* single precision flavour of the same library */
typedef struct {
    fp_class_type class;
    unsigned int sign;
    int normal_exp;
    union {
        unsigned int ll;
    } fraction;
} fp_number_sf;

/*
 * newlib 1.x pieces (libc area 0x2ED000-0x2F2300): struct _reent and friends.
 * DEBT(PADDING): only the members used by the matched functions are named.
 */
typedef int (*W11ReadFn)(void *cookie, char *buf, int n);
typedef int (*W11WriteFn)(void *cookie, const char *buf, int n);
typedef long (*W11SeekFn)(void *cookie, long off, int whence);
typedef int (*W11CloseFn)(void *cookie);

typedef struct W11File {
    u8 *_p;
    int _r;
    int _w;
    short _flags;
    short _file;
    u8 *_bf_base;
    int _bf_size;
    int _lbfsize;
    void *_cookie;
    W11ReadFn _read;
    W11WriteFn _write;
    W11SeekFn _seek;
    W11CloseFn _close;
    u8 *_ub_base;
    int _ub_size;
    u8 *_up;
    int _ur;
    u8 _ubuf[3];
    u8 _nbuf[1];
    u8 *_lb_base;
    int _lb_size;
    int _blksize;
    int _offset;
    struct W11Reent *_data;
} W11File; /* newlib FILE, 0x58 bytes */

typedef struct W11Bigint {
    struct W11Bigint *_next;
    int _k;
    int _maxwds;
    int _sign;
    int _wds;
    u32 _x[1];
} W11Bigint; /* newlib Bigint (dtoa/strtod) */

struct W11Glue {
    struct W11Glue *_next;
    int _niobs;
    W11File *_iobs;
};

typedef struct W11Reent {
    int _errno;
    W11File *_stdin;
    W11File *_stdout;
    W11File *_stderr;
    u8 pad0[0x30 - 0x10];
    int _current_category;
    const char *_current_locale;
    int __sdidinit;
    void (*__cleanup)(struct W11Reent *);
    struct W11Bigint *_result;
    int _result_k;
    struct W11Bigint *_p5s;
    W11Bigint **_freelist;
    u8 pad0b[0x58 - 0x50];
    u32 _rand_next;
    char *_strtok_last;
    u8 pad1[0x1D8 - 0x60];
    struct W11Glue __sglue;
    W11File __sf[3];
} W11Reent;

/* character ring of the TTY (g_TtyQueue), used by QueueInit, QueuePeekWriteDone and QueuePeekReadDone */
typedef struct W11Ring {
    int size;
    int count;
    char *rd;
    char *wr;
    char data[1];
} W11Ring;

/* Bank header prefix. SQS rounds the word table up to four entries for DMA. */
typedef struct SqsBankHdr {
    int w0;
    int dataBytes;
    int wordCount;
    int recordCount;
} SqsBankHdr;

typedef struct SepHeader {
    int w0;
    int w4;
    int id;
    int size;
} SepHeader;

typedef struct PadFrame {
    u8 data[32];
    u8 pad20[0x10];
    u8 f30[4][4];
    u8 f40[4][4];
    u16 h50[4];
    s32 frame;
    u32 w5C;
    int length;
    u8 b64;
    u8 b65;
    u8 b66;
    u8 b67;
    u8 b68;
    u8 b69;
    u8 b6A;
    u8 b6B;
    u8 pad6C[4];
    u8 state;
    u8 requestState;
    u8 b72;
    u8 pad73[6];
    u8 status[4];
    u8 pad7D[3];
} PadFrame;

typedef struct PadBuffer {
    PadFrame frames[2];
} PadBuffer;

/* 16-byte command record (type 0x70 in b3) */
typedef struct CmdRec {
    s16 w0;
    u8 b2;
    u8 b3;
    s32 w4;
    s32 w8;
    s32 wC;
} CmdRec;

typedef struct Rec0E {
    s16 h0;
    u16 h2;
    s16 h4;
    s16 h6;
    u8 pad8[2];
    s8 b0A;
    u8 pad0B[3];
} Rec0E;
extern Rec0E g_BtlEndListEntries[];

/* cursor queued by TOBtlAddCursorQueue: the arguments of TOMakePktShapeCursor */
typedef struct TOBtlCursor { s16 kind; s16 h2; s16 x; s16 y; } TOBtlCursor;

/* One 16-byte GS/DMA packet quadword. It is a union because the display-list code writes it through the union
 * members, which keeps the stores ordered against the g_TOPktCursor cursor updates (alias set 0 in ee-gcc 2.9). */
typedef union Qword {
    u_long128 ul128;
    u64 ul64[2];
    u32 ui32[4];
    float f32[4];
} Qword;

/* Particle GIF chain. The opening DMA tag is filled when the packet closes. */
typedef struct ParticleGifPacket {
    Qword *base;
    Qword *cursor;
    s32 capacityBytes;
} ParticleGifPacket;

typedef struct OpChain10 {
    u32 tag;
    void *next;
    struct OpChain10 *last;
    u32 padC;
} OpChain10;

typedef struct {
    u64 nloop : 15;
    u64 pad : 49;
} GifTag15;

typedef struct {
    u64 FBP : 9;
    u64 pad09 : 7;
    u64 FBW : 6;
    u64 pad22 : 2;
    u64 PSM : 6;
    u64 pad30 : 2;
    u64 FBMSK : 32;
} GsFrameReg;

typedef struct {
    GsFrameReg f;
    union {
        s64 d;
        s32 w[2];
    } id;
} GsFramePkt;

/* DMA lists use aligned quadwords. */
typedef union {
    Qword data;
    GsAdEntry cmd;
    GifTag15 tag;
    GsFramePkt frame;
} GsDmaPkt;

/* Message window, one per slot of D_00668740 (state machine driven through the
   handlers in fn[]: 0-4 are init, opening, scroll, close and clear of the message type, 5 is the one
   that TOControlMessage calls, 6-9 the last init, scroll, wait and close that ran). */
struct TOMsgWindow;
typedef s32 (*MessageHandler)(struct TOMsgWindow *window);
typedef void (*MessagePadHandler)(int id);
enum { MESSAGE_INPUT_CHOICE = 1, MESSAGE_INPUT_NUMBER = 2 };

typedef struct TOMsgWindow {
    /* 0x00 */ s16 open; /* set by TOOpenMessage */
    /* 0x02 */ s16 hidden; /* 1: the page has only the speaker name, nothing is drawn */
    /* 0x04 */ s16 id;
    /* 0x06 */ u8 pad06[0x08 - 0x06];
    /* 0x08 */ s32 type; /* row of g_TOMessageCallbackTable */
    /* 0x0C */ s16 alwaysDraw; /* 1: drawn in any case, see TODrawMessageWindow */
    /* 0x0E */ s16 centered; /* 1: a new line is centered */
    /* 0x10 */ u16 albhed; /* 0x4000: letters go through TOConvAlbhedWord */
    /* 0x12 */ s16 autoPage; /* 1: the next page comes without input */
    /* 0x14 */ s16 posX; /* position and align as given to TOSetMessageWindowPosition */
    /* 0x16 */ s16 posY;
    /* 0x18 */ s16 align;
    /* 0x1A */ s16 fontMode; /* mode of _TOGetMessageWH and TextItem.f12, 0, 1 or 3 */
    /* 0x1C */ s16 inputMode;
    /* 0x1E */ s16 hasInput; /* 1: the text has a selection or a number to enter */
    /* 0x20 */ s16 macroColumn; /* which of the two offsets of a macro table entry is used, only set to 0 */
    /* 0x22 */ s16 creditName;
    /* 0x24 */ s16 prefixWords;
    /* 0x26 */ s16 h26; /* not used */
    /* 0x28 */ s16 totalWords;
    /* 0x2A */ s16 prefixWidth;
    /* 0x2C */ s16 state;
    /* 0x2E */ s16 status;
    /* 0x30 */ s16 x;
    /* 0x32 */ s16 y;
    /* 0x34 */ s16 x1;
    /* 0x36 */ s16 y1;
    /* 0x38 */ s16 w;
    /* 0x3A */ s16 h;
    /* 0x3C */ s16 textW; /* size of the page */
    /* 0x3E */ s16 textH;
    /* 0x40 */ U3Rect box;
    /* 0x48 */ V4Rgba4 color;
    /* 0x4C */ u8 *primaryText;
    /* 0x50 */ u8 *primaryPage;
    /* 0x54 */ u8 *primaryEnd;
    /* 0x58 */ u8 pad58[0xC];
    /* 0x64 */ u8 *alternateText;
    /* 0x68 */ u8 *alternatePage;
    /* 0x6C */ u8 *alternateEnd;
    /* 0x70 */ u8 pad70[0xC];
    /* 0x7C */ u8 *cursor;
    /* 0x80 */ u8 *messageStart;
    /* 0x84 */ u8 *pageStart;
    /* 0x88 */ u8 *text;
    /* 0x8C */ s32 wordIndex; /* counts while the page is drawn */
    /* 0x90 */ s32 shownWords; /* words revealed so far */
    /* 0x94 */ s32 drawnWords; /* shownWords of the last draw, codes before it are not run again */
    /* 0x98 */ s32 pageWords; /* words on the page */
    /* 0x9C */ s32 speed; /* of the reveal, TOTextScrollTick; 0: the whole page at once */
    /* 0xA0 */ s32 revealTime; /* accumulated message reveal time */
    /* 0xA4 */ s32 wait; /* frames to wait, code 9 */
    /* 0xA8 */ TextItem pageItem;
    /* 0xBC */ TextItem nextItem;
    /* 0xD0 */ struct MessageInput *slot;
    /* 0xD4 */ MessageHandler initText;
    /* 0xD8 */ MessageHandler initWindow;
    /* 0xDC */ MessagePadHandler handlePad;
    /* 0xE0 */ MessageHandler fn[10];
    /* 0x108 */ MessageHandler f108; /* not used */
    /* 0x10C */ MessageHandler draw;
} TOMsgWindow;

typedef struct MessageInputEntry {
    s16 flag;
    s16 width;
    s16 x;
    s16 y;
} MessageInputEntry;

/* TOFuncPadMessageSelect and TOFuncPadMessageInputValue share the cursor.
 * Each bank contains eight 0x138-byte records (TOInitMessage). */
typedef struct MessageInput {
    s8 b0;
    s8 state;
    s8 cursor;
    s8 cancelCursor;
    s8 first;
    s8 limit;
    s8 requiredChoices;
    s8 choiceCount;
    s16 maxWidth;
    u8 pad0A[2];
    s32 value;
    s32 initialValue;
    u8 pad14[4];
    u8 choices[8];
    u8 pad20[0x38 - 0x20];
    MessageInputEntry entries[32];
} MessageInput;

typedef struct R4Ptrs {
    s16 w00;
    u8 pad02[2];
    s16 w04;
    s16 w06;
    s16 h8;
    s16 hA;
    s16 hC;
    u8 pad0E[2];
    MenuSlot *p10;
    TOMsgWindow *p14;
    MessageInput *input;
} R4Ptrs;

typedef void (*CdCallback)(int); /* libcdvd completion handler (sceCdCallback) */

/* Battle command windows in g_TOBtlMenuWindowStack, stride 0xCC. */
typedef struct BattleMenuWindow BattleMenuWindow;
typedef int (*BattleMenuCallback)(BattleMenuWindow *window);
struct BattleMenuWindow {
    u8 b0;
    s8 state;
    s8 isTarget;
    u8 pad03[3];
    s16 kind;
    s16 owner;
    s8 selectionCount;
    s8 selectionIndex;
    u16 commandId;
    u16 selectedRows[4];
    u16 selectedItems[4];
    u16 h1E;
    /* 0x20 */ s16 *items;
    s32 count;
    s16 nfields;
    s16 showZero;
    u16 fields[6]; /* high byte is field kind, low byte is argument */
    s16 cols, rows, h3C;
    u8 pad3E[2];
    s16 top, cursor, h44;
    u8 pad46[0x56 - 0x46];
    s16 posX, posY;
    u8 pad5A[0x62 - 0x5A];
    s16 colWidth, h64, nameWidth;
    s16 frame[4], area[4];
    /* 0x78 */ void (*draw)(BattleMenuWindow *);
    BattleMenuCallback f7C;
    BattleMenuCallback render;
    BattleMenuCallback initialize;
    BattleMenuCallback open;
    BattleMenuCallback update;
    BattleMenuCallback close;
    s16 h94, h96;
    u8 pad98[8];
    s32 nlabels;
    u8 *label[2];
    u8 padAC[0xC4 - 0xAC];
    s16 targetSide, targetMode;
    s32 targetMask;
};

#endif /* FFX_TYPES_PLATFORM_H */
