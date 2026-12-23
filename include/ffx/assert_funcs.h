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
void TkReadMapFile(u32 group, int idx, char *buf);
char *get_hdd_name(int a);
s64 sceLseek64(int fd, s64 offset, int whence);
struct YiMapHeader;
struct YiRenderWork;
struct YiMapHeader *yiCdReadFileAlloc(int a, int b);
void yiCdQueryFileSize(int a, int b);
void *yiMapGetSection(struct YiMapHeader *p, int n);
struct YiArcHeader;
/* DEBT(TYPE): the loader tests v0 for failure even though the callee has a void path. */
int yiArc_readmem(void *a, struct YiArcHeader *b);
struct Oef2Hdr;
void pppSetFpTex(struct Oef2Hdr *h);
void yiFree(void *h);
struct FpPdtTbl;
void pppSetFpPdt(struct FpPdtTbl *pdt);
void Yn_FpSetData(void *a);
void yiAnimAttachDefault(struct YiRenderWork *s);
extern int g_YiLoadedObjGroup;
extern int g_YiLoadedObjFile;
extern int g_YiLoadedTexGroup;
extern int g_YiLoadedTexFile;
extern char g_HddDeviceName[]; /* "hdd0:" */

#endif
