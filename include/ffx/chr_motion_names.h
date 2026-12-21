#ifndef FFX_G0_H
#define FFX_G0_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* Declarations for the Gemini 100-function decompilation batch. */

/* c_104CC0 */
extern char D_00569460[];
extern char D_0057DAB8[];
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
extern MotionNameCacheEntry D_0057E508[50];

/* c_11F190 */
extern s32 D_00307FE4;
extern s32 D_00307FE8;
extern s32 D_00307FEC;
extern s32 D_00307FF0;
extern u8 D_00307FF9[];
extern s8 D_00580B10[];
extern u8 D_02004A1C __asm__("0x2004A1C");
extern u8 D_02004A20 __asm__("0x2004A20");
extern u8 D_02004A24 __asm__("0x2004A24");
extern u8 D_02004A28 __asm__("0x2004A28");
extern u8 D_02004A2C __asm__("0x2004A2C");
void Sg_Assert(int a, int b, int c, int d, char *buf, int f);

/* c_146180 */
extern char D_0056AE28[];

/* c_14B428 */
extern char D_0056AF98[];

/* c_14C478 */
struct AtelRumbleSlot;
struct AtelRumbleChannel;
int Vibrate_StepLevel(struct AtelRumbleSlot *e, struct AtelRumbleChannel *r, int duration);

/* c_157938 */
extern int D_0058FE58;
extern int D_0058FE5C;
extern MovieWork *D_0058FE60;

#endif
