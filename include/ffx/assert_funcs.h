#ifndef FFX_B0_H
#define FFX_B0_H
/* Declarations for functions that use the BREAK() assert trap (see docs/ASM_POLICY.md section 4). */

#include "common.h"
#include "ffx/types.h"

s32 sceOpen(const char *name, s32 flags, ...); /* open */
int sceRead(int fd, void *buf, int size); /* read */
void printf_write(void);
s32 sceFormat(s8 *dev, s8 *a, u8 *b, s32 c);
int Yi_GetPackedFileSize(u32 group, int idx); /* size of a map file */
void Yi_LoadPackedFile(u32 group, int idx, char *buf); /* TkReadMapFile */
char *get_hdd_name(int a);
s64 sceLseek64(int fd, s64 offset, int whence);
struct YiMapHeader;
struct Sys597F00;
struct YiMapHeader *yiCdReadFileAlloc(int a, int b);
void func_00172550(int a, int b);
void *yiMapGetSection(struct YiMapHeader *p, int n);
struct R2Mat40;
/* DEBT(TYPE): the loader tests v0 for failure even though the callee has a void path. */
int yiArc_readmem(void *a, struct R2Mat40 *b);
struct Oef2Hdr;
void pppSetFpTex(struct Oef2Hdr *h);
void yiFree(void *h);
struct FpPdtTbl;
void pppSetFpPdt(struct FpPdtTbl *pdt);
void Yn_FpSetData(void *a);
void yiAnimAttachDefault(struct Sys597F00 *s);
extern int D_00658D20;
extern int D_00658D24;
extern int D_00658D28;
extern int D_00658D2C;
extern char g_HddDeviceName[]; /* "hdd0:" */

#endif
