#ifndef FFX_TYPES_CORE_H
#define FFX_TYPES_CORE_H

typedef void (*SifRpcEndFunc)(volatile void *arg); /* volatile: SIF RPC end-callback argument, used from the SIF interrupt */

typedef struct SifClientData {
    struct SifRpcPkt *pkt;      /* 0x00 */
    s32 rpc_id;                 /* 0x04 */
    s32 sema;                   /* 0x08 */
    u32 mode;                   /* 0x0C */
    u32 command;                /* 0x10 */
    void *buff;                 /* 0x14 */
    void *cbuff;                /* 0x18 */
    SifRpcEndFunc end_func;     /* 0x1C */
    volatile void *end_param;   /* 0x20 */ /* volatile: SIF RPC end-callback argument, used from the SIF interrupt */
    void *serve;                /* 0x24 */
} SifClientData;

typedef long s64; /* EE: long is 64 bit */
typedef unsigned long u64;

typedef struct Blk64 {
    u64 d[8];
} Blk64;

typedef struct Pt16 {
    u16 x, y;
} Pt16;

typedef struct W3Whole {
    float m[4][4];
} W3Whole;

/* Saved by ATEL. Stopping playback may retain the decoded movie allocation. */
enum AtelMovieState {
    ATEL_MOVIE_IDLE = 0,
    ATEL_MOVIE_LOAD = 1,
    ATEL_MOVIE_READY = 2,
    ATEL_MOVIE_CHANGE_FLAGS = 3,
    ATEL_MOVIE_STOP_KEEP_BUFFERS = 4,
    ATEL_MOVIE_PLAYING = 5,
    ATEL_MOVIE_RELEASE = 6
};

typedef struct AtelMovieRequest {
    s32 id;
    s32 flags;
    s32 state;
} AtelMovieRequest;

typedef struct MovieHeader {
    u32 ipuControl;
    u8 delay;
    u8 pad05[7];
    u16 width, height;
    u8 pad10[0x10];
} MovieHeader;

typedef struct MovieChunk {
    u32 w00;
    s32 bytes;
    u32 frames;
    u32 w0C;
} MovieChunk;

/* Aligned to 64 bytes by the ATEL loader. The first region holds decoded pixels. */
typedef struct MovieWork {
    u8 pixels[0xD0000];
    u8 displayTags[2][0x13850];
    u8 inputTags[0x80];
    s32 source, bytes;
    s32 tbp0, tbp1;
    s32 output16, dither, group, frame;
    u32 flags;
    s32 frameReady, wF7148, wF714C, wF7150;
    s32 width, height;
    s8 ownsBuffers, stop;
    u8 padF715E[2];
    MovieHeader *buffer;
} MovieWork;

/* The EE trampoline loads a0..a3 from the first quadword of a task.
 * Callers fill only the words consumed by the selected entry point. */
union ChrMovieBuf;
typedef void (*SaTaskEntry)();
/* Shared save area for a suspended task and the scheduler that resumes it.
 * The first activation restores the entry point into s0. */
typedef struct SaTaskContext {
    union { SaTaskEntry entry; u_long128 s0; } first;
    u_long128 s1ToS7[7];
    u_long128 resume, stackPointer, framePointer, globalPointer, k1;
    u_long128 fp[32];
} SaTaskContext;

typedef struct SaTask {
    union {
        s32 words[4];
        MovieWork *movie;
        union ChrMovieBuf *characterMovie;
    } args;
    u_long128 arg; /* Second start parameter, separate from the callback argument words. */
    u_long128 priority; /* Index into the 16 run queues. */
    SaTaskContext context;
    u_long128 delay; /* Decremented before each resume. */
    u8 stack[0x1000];
} SaTask;

/* Each priority queue has a head and tail. Nodes hold the task and next link. */
typedef struct SaTaskLink {
    union { SaTask *task; struct SaTaskLink *head; u_long128 raw; } first;
    union { struct SaTaskLink *next, *tail; u_long128 raw; } second;
} SaTaskLink;

typedef struct SaScheduler {
    SaTaskContext context;
    union { SaTask *task; u_long128 raw; } active;
    u_long128 prioritiesLeft, taskCount;
    union { SaTaskLink *ptr; u_long128 raw; } nextQueue, currentLink;
    u8 pad320[0x50];
} SaScheduler;

typedef SaTask *(*SaTaskStart)(void (*entry)(void), int arg, int priority);
typedef void (*SaTaskHook)(void);
struct SaTaskGroup;
typedef union { SaTaskHook fn; sptr address; } SaHookSlot;
typedef union {
    s32 address;
    SaTaskStart start;
    SaTask *(*movie)(void (*)(MovieWork *), int, int);
    SaTask *(*characterMovie)(void (*)(union ChrMovieBuf *), int, int);
    SaTask *(*streamWithGroup)(void (*)(void), int, int, struct SaTaskGroup *);
} SaStartSlot;
typedef struct SaTaskGroup {
    SaHookSlot enter, leave;
    SaStartSlot call;
    union { SaTask *ptr; sptr address; } tasks;
    union { SaScheduler *ptr; sptr address; } scheduler;
    union { SaTaskLink *ptr; sptr address; } queues;
    s32 capacity, count, group, owned;
} SaTaskGroup;

typedef union { SaTaskGroup *group; sptr address; } SaGroupRef;

typedef struct CdModelArgs {
    sptr is_object;
    void *data;
    sptr level, index;
} CdModelArgs;

/* Only the four caller words at 0x0C..0x1B are copied into the queue. A word can hold a pointer. */
typedef struct CdReadArgs {
    s32 header[3];
    sptr key, value, kind, index;
    s32 sector;
} CdReadArgs;

/* Completion runs on the queued copy, with the caller words interpreted by each handler. */
struct CdReadRequest;
typedef void (*CdCompletion)(struct CdReadRequest *);
typedef struct CdReadRequest {
    s32 size;
    union { u8 *dst; sptr address; } buffer;
    s32 file_id;
    union {
        sptr words[4];
        struct { sptr id, mode; } battle;
        struct { u8 id; } character;
        struct { sptr key; void *data; sptr kind; } cache;
        struct { sptr id, address; } event;
        CdModelArgs model;
    } user;
    s32 lsn;
    union { CdCompletion callback; sptr address; } completion;
    s32 id;
    s32 file_type;
    s32 stored_size;
    s8 kind, active, cancel, compressed;
    s8 b34;
    u8 pad35[3];
} CdReadRequest;

typedef struct CdDecodeWork {
    CdReadRequest *request;
    s32 *sizes;
    s32 w08, w0C;
} CdDecodeWork;

typedef struct SysVt {
    int (*readFile)(int index, void *dst, CdCompletion callback, const CdReadArgs *args);
    int (*f04)(int);
    int (*f8)(int);
    void (*setMode)(int);
    s16 (*f10)(int);
    int (*f14)(int);
    int mode;
    void (*cancel)(int);
    int groupBase;
    int group;
    u32 *fat;
    s16 *groupOffsets;
    s32 *fileNames;
    s32 w34, fatSector, groupSector, groupBytes, fatBytes;
    s32 w48, w4C, w50;
    union {
        void (*dvd)(void);
        void *(*pc)(const char *, s32 *);
    } loadFile;
    union {
        void *(*dvd)(void);
        char *(*pc)(int);
    } fileName;
    int fd5C;
    union {
        void (*dvd)(void);
        void (*pc)(const char *);
    } setFileTable;
    void (*resetQueue)(void);
    void (*f68)(void);
    int (*groupSectorOf)(int, int);
    int reading;
    int request_index;
    int (*readSectors)(int, u8 *, int, CdCompletion, const CdReadArgs *);
    void (*f7C)(int);
    int (*f80)(int, int);
    void (*f84)(int);
    int (*f88)(int, int);
    int (*f8C)(int);
    int (*readRange)(int, u8 *, int, int, CdCompletion, const CdReadArgs *);
} SysVt;

#endif /* FFX_TYPES_CORE_H */
