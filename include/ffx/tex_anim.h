#ifndef FFX_G1_H
#define FFX_G1_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* Declarations for Gemini batch slice 1 (#26..#43). */

/* ---- c_15E858 (TexAnim_LoadImage101, loadImage, GsSetFrameRegs, TexAnim_LoadImageRegs) ---- */
#define G1_HW32_P(addr) ((u32 *volatile)(addr)) /* DEBT(FAKE): volatile pointer so gcc materializes the address and fills the jr delay slot */

/* ---- c_160BA8 (TexAnim_StartNew, tex_anim_no_set_new) ---- */
typedef struct TexAnimKey {
    s16 duration;
    u8 imageIndex;
    u8 randomDuration;
} TexAnimKey;

typedef struct TexAnimTexture {
    s16 h00, h02, w, h;
    s32 offset;
} TexAnimTexture;

typedef struct TexAnimSequence {
    s32 offset;
    s16 count;
    s16 pad;
} TexAnimSequence;

/* Shared 0x34-byte channel record for both texture animation formats. */
typedef struct TexAnimChannel {
    u8 *image;
    s32 keyIndex;
    s16 x, y, width, height, h10, h12;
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
    TaWord0 images[4];
    TaOldHalf widths[4], heights[4];
} TexAnimWorkOld;

/* The rebinding path copies packed image addresses as words. */
typedef struct TexAnimBindings {
    u8 prefix[0xD28];
    TaWord0 images[4];
} TexAnimBindings;

typedef struct TexAnimWorkNew {
    s32 count;
    Chr *owner;
    TexAnimChannel ent[64];
    TaBytes32 map;
    s32 images[4];
    u16 widths[4], heights[4];
    s32 status;
} TexAnimWorkNew;

/* ---- c_161DA0 (Cd_AllocHddInstallTable, Cd_ProcessBGRequest) ---- */
extern int g_CdHddInstallCount;
extern volatile u8 g_CdBGRequest; /* volatile: CD/decode busy-wait completion flag */
void hd_file_read_th_main(void);

/* ---- c_162DE0 (cd_channel_clear, cd_file_size_bytes, cd_size_from_table, cd_CheckDisk) ---- */
extern s32 g_CdReadFuncsMode;
extern u8 g_CdChannelNames[][0x80];
extern u8 g_CdRetryReadMode[];
int MovieCdGetReadStatus(void);
int sceCdDiskReady(int a);
s32 sceCdBreak(void);
int CdReadDirect(s32 a, s32 b, void *buf, void *d);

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
