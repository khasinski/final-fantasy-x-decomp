#ifndef FFX_B0_H
#define FFX_B0_H
/* Declarations for functions that use the BREAK() assert trap (see docs/ASM_POLICY.md section 4). */

#include "common.h"
#include "ffx/types.h"

s32 sceOpen(const char *name, s32 flags, ...); /* open */
int sceRead(int fd, void *buf, int size); /* read */
void printf_write(void);
s32 sceFormat(s8 *dev, s8 *a, u8 *b, s32 c);
int func_00180B10(u32 group, int idx); /* size of a map file */
void func_00180A88(u32 group, int idx, char *buf); /* TkReadMapFile */
char *get_hdd_name(int a);
s64 sceLseek64(int fd, s64 offset, int whence);
struct YiMapHeader;
struct Sys597F00;
struct YiMapHeader *func_001725A8(int a, int b);
void func_00172550(int a, int b);
void *func_001723D8(struct YiMapHeader *p, int n);
struct R2Mat40;
/* DEBT(TYPE): the loader tests v0 for failure even though the callee has a void path. */
int func_0017B360(void *a, struct R2Mat40 *b);
struct Oef2Hdr;
void pppSetFpTex(struct Oef2Hdr *h);
void func_0017DC70(void *h);
struct FpPdtTbl;
void pppSetFpPdt(struct FpPdtTbl *pdt);
void func_0019CFD8(void *a);
void yiAnimAttachDefault(struct Sys597F00 *s);
extern int D_00658D20;
extern int D_00658D24;
extern int D_00658D28;
extern int D_00658D2C;
extern char D_0056BEC0[]; /* "hdd0:" */

#endif
