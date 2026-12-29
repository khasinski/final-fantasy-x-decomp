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

/* MovieWork.flags; the last two are only start flags. */
#define MOVIE_MEM_KEEP        0x80   /* goes on until it is stopped */
#define MOVIE_MEM_FULL_SCREEN 0x400  /* sent to the display buffers instead of a texture */
#define MOVIE_MEM_PLAYED      0x2000 /* the last picture was shown once */
#define MOVIE_MEM_16BIT       0x800
#define MOVIE_MEM_DITHER      0x1000

/* Aligned to 64 bytes by the ATEL loader. The first region holds decoded pixels. */
typedef struct MovieWork {
    u8 pixels[0xD0000];
    u8 displayTags[2][0x13850];
    u8 inputTags[0x80];
    s32 source, bytes;
    s32 tbp0, tbp1;
    s32 output16, dither, group, frame;
    u32 flags;
    s32 frameReady;
    s32 drawSprite, x, y;       /* MovieDrawMemFrame draws the picture as a sprite; only cleared here */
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
    s8 unused34;
    u8 pad35[3];
} CdReadRequest;

typedef struct CdDecodeWork {
    CdReadRequest *request;
    s32 *sizes;
    s32 w08, w0C;
} CdDecodeWork;

/* Functions and state of the file reader. GetCD returns it and CdEnvInit fills it: files are named by a group (module)
 * and an index in the group. The function pointers differ between the game disc and the files of a development PC. */
typedef struct SysVt {
    int (*readFile)(int index, void *dst, CdCompletion callback, const CdReadArgs *args);
    int (*fileSector)(int index);
    int (*sync)(int mode);              /* 0: wait until the queue is empty, 1: return whether something is queued */
    void (*setMode)(int mode);
    s16 (*selectGroup)(int group);      /* the group for the functions that take only an index */
    int (*fileSize)(int index);
    int mode;                           /* CD_MODE_PC or CD_MODE_DISC */
    void (*cancel)(int id);
    int groupBase;                      /* index in fat of the first file of the group */
    int group;
    u32 *fat;                           /* one CD_FAT_* word per file */
    s16 *groupOffsets;
    s32 *fileNames;
    s32 idSector, fatSector, fidSector, idBytes, fatBytes;
    s32 fidBytes, fatDataSize, w50;
    union {
        void (*dvd)(void);
        void *(*pc)(const char *, s32 *);
    } loadFile;
    union {
        void *(*dvd)(void);
        char *(*pc)(int);
    } fileName;
    int hddFile;                        /* open file of the hard disk or the PC, or -1 */
    union {
        void (*dvd)(void);
        void (*pc)(const char *);
    } setFileTable;
    void (*resetQueue)(void);
    void (*runQueue)(void);
    int (*groupSectorOf)(int group, int index);
    int reading;
    int request_index;
    int (*readSectors)(int sector, u8 *dst, int size, CdCompletion callback, const CdReadArgs *args);
    void (*setSpindle)(int constantSpeed);
    int (*requestState)(int group, int index); /* 0 not queued, 1 waiting, 2 being read */
    void (*setStreamSpindle)(int constantSpeed);
    int (*seekFile)(int group, int index);
    int (*seekSector)(int sector);
    int (*readRange)(int index, u8 *dst, int offset, int size, CdCompletion callback, const CdReadArgs *args);
} SysVt;

enum { CD_MODE_PC, CD_MODE_DISC };

/* A word of SysVt.fat: the first sector of a file, two flags and the unused space of its last sector in units of 8 bytes.
 * The size of a file follows from the sector of the next one. */
#define CD_FAT_SECTOR(word) ((word) & 0x3FFFFF)
#define CD_FAT_COMPRESSED 0x400000  /* the size after unpacking is in g_CdPackedSizes */
#define CD_FAT_EMPTY      0x800000
#define CD_FAT_BYTES(word) (((((&(word))[1]) & 0x3FFFFF) - ((word) & 0x3FFFFF)) * CD_SECTOR_BYTES - (((word) >> 24) * 8))

/* CdReadRequest.kind */
enum { CD_REQUEST_READ, CD_REQUEST_SEEK };
/* CdReadRequest.file_type and file_id of a read by sector number. */
#define CD_NO_FILE -1

#define CD_SECTOR_BYTES 0x800
#define CD_QUEUE_LENGTH 0x40

/* Settings of the program, TkGetFFXCofingAdrs. TkInit sets them; the preview of 28 September also reads them from a
 * file and prints them with the labels used here as names. */
typedef struct FfxConfig {
    u8 unused00[8];
    s8 print;               /* 8: passed to printf_init_over */
    s8 menu;
    s8 cd;                  /* A: argument of SysVt.setSpindle */
    s8 dvd;                 /* B: print on a console too */
    s8 assertOn;
    s8 mute;                /* D: no music */
    s8 boot;                /* E: start value of g_HddMode */
    s8 movie;               /* F: argument of SysVt.setStreamSpindle */
    s8 thread;              /* 10: unpack files in the background thread */
    u8 discOnlyGroups[8];   /* 11: one bit per file group that is not read from the hard disk */
    u8 unused19[0x27];
} FfxConfig;

/* The bit of a file group in FfxConfig.discOnlyGroups. */
#define DISC_ONLY_BYTE(group) ((group) / 8)
#define DISC_ONLY_BIT(group) (1 << ((group) % 8))

/* File groups of the disc, SysVt.selectGroup. */
enum {
    FILE_GROUP_SYSTEM = 0x18,
    FILE_GROUP_STREAM_TABLE = 0x19,     /* disc positions of the voice streams */
    FILE_GROUP_BATTLE_MUSIC = 0x26,
    FILE_GROUP_WAVE = 0x2C,
    FILE_GROUP_MUSIC = 0x2D
};

/* Files of FILE_GROUP_SYSTEM. */
enum {
    SYSTEM_FILE_SOUND_BLOCK = 0,
    SYSTEM_FILE_FONT = 1,
    SYSTEM_FILE_MAP_INFO = 4,
    SYSTEM_FILE_SHOUT = 5,
    SYSTEM_FILE_VIBRATION = 8
};

#endif /* FFX_TYPES_CORE_H */
