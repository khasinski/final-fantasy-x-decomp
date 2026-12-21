#ifndef FFX_FUNCS_MISC_H
#define FFX_FUNCS_MISC_H

/* ---- functions of the unprefixed (no area header) chunks, 0x11C340-0x2D0F50 ---- */
void func_0011C340(void);
void func_001382E0(const char *s, float *v);
void func_001382E8(const char *s, float *v);
void func_0013ABD0(int v);
void func_00146B38(void);
void func_0014B8B0(void);
void func_0014D7A8(int a, int b); /* DEBT(TYPE): empty stub, callers pass 2 args */
void func_0014D9E8(void);
void func_0014E180(void);
void func_0014E188(void);
void func_0014E190(void);
void func_0014E198(void);
void func_0014E1A0(void);
void func_0014E1A8(void);
void func_0014E6F8(void);
void func_0014F3E0(void);
void func_00157938(void);
void func_00157940(void);
void func_00158500(void);
void func_00165B00(void);
void func_001660B8(void);
void func_00173688(void);
void func_00176360(void);
void func_00287948(void);
void func_00287950(void);
void func_002D0F50(void);
int func_00168B88(void);
void func_00166298(int v);
void func_00165F30(int i, int v);
void func_001921B0(void);
void func_00194530(void);


void func_00162D78(void);

void (*TkRegistBGThreadFunc(void (*fn)(void)))(void);

void func_00188450(void *p);


void func_002DD0B0(void *a, void *b);

void func_0015BFA0(int *p, int a, long b);

void func_0015FCE8(MovieWork *arg, MovieHeader *hdr);

void func_00176778(void *p, int v);

struct Sys597F00;
void func_0018B7A0(struct Sys597F00 *sys, const float *mul, const float *add);

void func_001577A8(void *a, void *b, int line);

void func_00171530(void *a, int b, void (*fn)(), void *arg); /* Assembly trampoline passes arg in a0. */

s32 sceClose(s32 fd);

int sceLseek(int a, int b, int c);

u8 *func_0019A408(W3Img *o, int n);

void func_00159650(void);

void func_0015CB00(void);

int func_00165408(int a, int b, int c);

int func_00172DA0(int a, int b);

void func_202F848(int a, int b, int c, int d, int e, int (*fn)(void *, int, int));

int yiGui_setfogparam_proc(void *win, int msg, int param);

int func_00187EA0(void *p, int a, int b, int c);

void rcbgFini(void);

void func_001946E0(void);

void func_00194780(void);

void func_001947B0(void);

void func_001921A8(void);

void func_00175F58(void *p);

s32 func_0011D718(s32 a, s32 b);

/* allocator taking (size, kind, source-file string, line) */
void *TkMalloc(s32 size);
void TkFree(void *buffer);
void *func_00124DE0(void *buffer, u32 alignment);
void *func_001250E8(int group, int index);
void *TkCdReadWithMallocWithMessage(int group, int index);
void *func_001253A0(int group, int index, int minimum);
void func_002D7738(void *buffer, int size);
void func_00252598(SqsSeBlockHeader *data);
void func_00251EE8(void *buffer, int size, int addr);
void func_00251F60(void *buffer, int size, int addr);
void *user_malloc(int size, int kind, const char *file, int line);

void *_rcAlloc(int size, const char *file, int line);

void func_001596C8(int a, int b);

int sceCdGetError(void);

void func_002E25F8(void);

void func_0015FB30(void);

void func_00171F50(void);

void func_001720A0(void);

void Sg_MapSetPtr(struct GuideSrc *map);

void yiGetLightInfo(void);

struct YiOmdHdr;
u32 yiPacketConvToOMD(u8 *arg0, struct YiOmdHdr *dst, u32 idx);

void func_00195078(void *p);

void func_00195BB0(void *p);

void rcbgPSimCreate(void *p);

void func_001A4480(void *p);

void chr_movie_main(int i);

void func_00171568(void (*fn)(void));

s32 sceGetstat(u8 *a, void *buf);

W3ImgPair *func_0019A4A8(void);

void func_00174A08(int a);

void func_0015DDB8(void);

int func_001663A0(void);

void TkRefreshHDDMode(void);

int yiKeyFrame_attachDObj(void *p, int a, int b, int c);

SgDBuffDc *Sg_GetDBuffDC(s32 *p);

void func_002B3168(int v);

void func_00178648(int a, int b);

void func_00178790(int a);

void func_00158508(int a);

int func_002F0008(char *buf, const char *fmt, ...);

int chr_texanim_set(ChrParamSub *sub, Chr *owner);
void func_00162488(ChrParamSub *sub, int idx);

void func_00160CB8(ChrParamSub *sub, int idx);

void func_00162500(int slot, int channel, int value);

void func_00161968(int slot, int channel, int value);

void chr_texanim_del(int i);
void chr_texanim_main_sub_old(int a);

void chr_texanim_main_sub_new(int a);

int func_2072900(int a);

int yiObjReadNB(int a, int b, int c);

void rcbgModelInit(void *p);

void func_00195B68(void *p);

void func_00199F40(W3Img *o);

struct R2Obj1A44;
void func_001A4420(struct R2Obj1A44 *o);


void func_00194C80(); /* DEBT(TYPE): asm reads a0 */

void func_00198F88(int a);



void rcbgGuideUpdateEx(void);

void func_001A17E8(RcefAnimation *o);

void func_001A1948(RcefAnimation *o);

void pppFpLoop(void);

int yiMapReadMaster(int a, int b, int c, int d, int e);

struct YiMesh1854D8;
int yiPacketConvToOMD_DRAWACC(void *ctx, struct YiMesh1854D8 *mesh, float *min, float *max, void *height, u64 frame, u64 scissor, float scale);

int func_00188020(void *p, int a, int b);

int func_001880A8(void *p, int a, int b);

int sceIoctl(int fd, int cmd, void *arg);

/* text item drawing (c_1F1408), see TextItem / R4CharInfo */
struct R4CharInfo;
void func_001F2140(TextItem *it, struct R4CharInfo *ci);
void func_001F1FD8(TextItem *it, struct R4CharInfo *ci);
void func_001F22B8(TextItem *it, struct R4CharInfo *ci);
void func_001F1F60(TextItem *it, struct R4CharInfo *ci);
void func_001F1408(TextItem *it, struct R4CharInfo *ci);
void func_001F0D58(TextItem *it, struct R4CharInfo *ci);
void func_001F1A48(TextItem *it, struct R4CharInfo *ci);
void func_001F1850(TextItem *it, struct R4CharInfo *ci);
void func_001F1028(TextItem *it, struct R4CharInfo *ci);

/* Shared by actor opcode wrappers and q1 handlers. */
void func_00136440(float v);

void func_0010D818(s32 index, s32 r, s32 g, s32 b);

#endif /* FFX_FUNCS_MISC_H */
