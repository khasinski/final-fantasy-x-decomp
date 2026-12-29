#ifndef FFX_G0_H
#define FFX_G0_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* Declarations for the Gemini 100-function decompilation batch. */

/* c_104CC0 */
extern char g_ChrPathFmtDataTypeId[];
extern char g_ChrPathBuf[];
typedef struct {
    u16 id;
    u8 pad02[0x1E];
    char name[0x20];
} MotionNameRecord;

typedef struct {
    u8 header[0x10];
    MotionNameRecord records[0];
} MotionNameFile;

typedef struct {
    MotionNameFile *file;
    s32 occupied; /* Also set for a missing file to cache the failed lookup. */
    s32 count;
    s32 characterId;
} MotionNameCacheEntry;
extern MotionNameCacheEntry g_ChrMotionNameCache[50];

/* c_11F190 */
extern s32 g_SgCaptureDelay;
extern s32 g_SgCaptureId;
extern s32 g_SgCaptureContinuous;
extern s32 g_SgCaptureCounter;
extern u8 g_SgSjisCharClass[];
extern s8 g_SgCaptureTimestamp[];
/* Numbered in filename order. The host clock writer is outside the ELF. */
extern u8 g_SgCaptureTimePart0 __asm__("0x2004A28");
extern u8 g_SgCaptureTimePart1 __asm__("0x2004A2C");
extern u8 g_SgCaptureTimePart2 __asm__("0x2004A1C");
extern u8 g_SgCaptureTimePart3 __asm__("0x2004A20");
extern u8 g_SgCaptureTimePart4 __asm__("0x2004A24");
void Sg_Assert(int a, const char *b, const char *c, int d, char *buf, int f);

/* c_146180 */
extern char g_AtelStrBattleEndMapReg[];

/* c_14B428 */
extern char g_AtelStrSetupChar2[];

/* c_14C478 */
struct AtelRumbleSlot;
struct AtelRumbleChannel;
int Vibrate_StepLevel(struct AtelRumbleSlot *e, struct AtelRumbleChannel *r, int duration);

/* c_157938 */
extern sptr g_MovieMemWorkAlloc;
extern sptr g_MovieMemDataAlloc;
extern sptr g_MovieMemWork;

#endif
