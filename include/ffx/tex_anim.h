#ifndef FFX_G1_H
#define FFX_G1_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* Declarations for Gemini batch slice 1 (#26..#43). */

/* ---- c_160BA8 (TexAnim_StartNew, tex_anim_no_set_new) ---- */
typedef struct TexAnimKey {
    s16 duration;
    u8 imageIndex;
    u8 randomDuration;
} TexAnimKey;

typedef struct TexAnimTexture {
    s16 bufferWidth, h02, w, h; /* the first is the TBW of the upload */
    s32 offset;
} TexAnimTexture;

typedef struct TexAnimSequence {
    s32 offset;
    s16 count;
    s16 pad;
} TexAnimSequence;

/* TexAnimChannel.mode */
enum {
    TEX_ANIM_LOOP = 0,   /* step through the keys, as in every mode without its own case */
    TEX_ANIM_TOGGLE = 1, /* key 0 or 1, chosen by the caller (mouth) */
    TEX_ANIM_BLINK = 2,  /* wait 60 to 149 frames, then play the keys once */
    TEX_ANIM_SCROLL = 3, /* move the image over the texture in memory */
    TEX_ANIM_TOGGLE2 = 4
};
/* TexAnimWorkNew.map: channel types of the file, -1 for an unused channel */
enum {
    TEX_CHANNEL_NONE = -1, TEX_CHANNEL_EYES, TEX_CHANNEL_MOUTH, TEX_CHANNEL_SCROLL,
    TEX_CHANNEL_MOUTH2, TEX_CHANNEL_LOOP
};

/* Shared 0x34-byte channel record for both texture animation formats. */
typedef struct TexAnimChannel {
    u8 *image;
    s32 keyIndex;
    s16 x, y, width, height, bufferWidth, h12;
    s16 elapsed, extraDuration, timer, phase, mode, hidden;
    s16 textureIndex, h22;
    float stepX, stepY, offsetX, offsetY;
} TexAnimChannel;

typedef union { s32 w; char c; } TaWord0;
typedef union { u16 h; char c; } TaOldHalf;
typedef struct { s8 b[16]; } TaBytes16;
typedef struct { s8 b[32]; } TaBytes32;

typedef struct TexAnimWorkOld {
    s32 pad[0x400 / 4];
    TaWord0 count;
    Chr *owner;
    TexAnimChannel ent[8];
    TaBytes16 map;
    TaWord0 images[4]; /* addresses, read them with DISC_PTR */
    TaOldHalf widths[4], heights[4];
} TexAnimWorkOld;

/* TexAnimWorkNew.status */
enum {
    TEX_ANIM_OK, TEX_ANIM_BAD_HEADER, TEX_ANIM_BAD_WORK, TEX_ANIM_BAD_OFFSET,
    TEX_ANIM_BAD_DATA, TEX_ANIM_BAD_CHANNEL
};

typedef struct TexAnimWorkNew {
    s32 count;
    Chr *owner;
    TexAnimChannel ent[64];
    TaBytes32 map;
    u32 images[4]; /* addresses, read them with DISC_PTR */
    u16 widths[4], heights[4];
    s32 status;
} TexAnimWorkNew;

/* ---- c_161DA0 (Cd_AllocHddInstallTable, Cd_ProcessBGRequest) ---- */
extern int g_CdHddInstallCount;
/* Job of the background thread, which clears it: 1 decode, 3 HDD read.
   volatile: Cd_ProcessBGRequest reads it with lbu, sll, sra; gcc loads a signed byte with lb unless it is volatile. */
extern volatile s8 g_CdBGRequest;
void hd_file_read_th_main(void);

/* ---- c_162DE0 (cd_channel_clear, cd_file_size_bytes, cd_size_from_table, cd_CheckDisk) ---- */
extern s32 g_CdReadFuncsMode;
extern char g_CdChannelNames[][0x80];
extern u8 g_CdRetryReadMode[];
int MovieCdGetReadStatus(void);
int sceCdDiskReady(int a);
s32 sceCdBreak(void);
int CdReadDirect(s32 sector, s32 size, void *dst, void *mode);

/* ---- c_16BB88 (HelpMem_Free) ---- */
extern s32 g_HelpMemUsed;
extern char g_AssertErrPrefix[];
extern char g_HelpMemFreeAssertMsg[];
void yiAssert(int cont, char *file, char *fmt, ...);

/* ---- c_171718 (sa_task_run_in_group) ---- */
extern sptr g_SaTaskScheduler;
extern sptr g_SaTaskGroupAddr; /* DEBT(TYPE): active SaTaskGroup address stored as a word alongside the scheduler state. */
extern s32 g_SaTaskCapacity;
extern sptr g_SaTaskTasks;
extern sptr g_SaTaskQueues;
void task_run_asm(void);

#endif
