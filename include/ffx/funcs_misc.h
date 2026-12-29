#ifndef FFX_FUNCS_MISC_H
#define FFX_FUNCS_MISC_H

#include "ffx/mem_owners.h"

/* ---- functions of the unprefixed (no area header) chunks, 0x11C340-0x2D0F50 ---- */
void AtelDebugPrintLightColor(const char *s, float *v);
void AtelDebugPrintLightDir(const char *s, float *v);
void Atel_TkCtrlHookStub(int v);
void Atel_TraceClearBattleSep(void);
void AtelOperationEmpty(void);
void AtelPs2DebugStringStub(const char *text, int b);
void AtelEventSetUpHookStub(void);
void func_0014E180(void);
void func_0014E188(void);
void func_0014E190(void);
void func_0014E198(void);
void func_0014E1A0(void);
void Atel_EventFrameHookStub(void);
void func_0014E6F8(void);
void func_0014F3E0(void);
void func_00157938(void);
void func_00157940(void);
void func_00158500(void);
void printf_cut_nop(void);
void hdd_IopInitHookStub(void);
void func_00173688(void);
void func_00176360(void);
void pppKeMdlBmpCon(void);
void pppKeMdlBmpCon2(void);
void func_002D0F50(void);
int hdd_ReadModuleFiles(void);
void hdd_ModeToString(int v);
void hdd_rmode_set(int i, int v);
void rcbgDebugFiniStub_Inner(void);
void rcbgInit(void);


void Cd_ProcessBGRequest(void);

void (*TkRegistBGThreadFunc(void (*fn)(void)))(void);

void yiAnim_UpdateAll(void *p);


void sceVu0CopyVector(void *a, void *b);

void TexAnim_SetQword(int *packet, int reg, long value);

void MovieMemDecodeLoop(MovieWork *arg, MovieHeader *hdr);

void yiRender_draw(void *p, int v);

struct YiRenderWork;
void yiPalette_ApplyMulAddAll(struct YiRenderWork *sys, const float *mul, const float *add);

void movie_err(void *a, void *b, int line);

void SaCallOnStack(void *a, int b, void (*fn)(), void *arg); /* Assembly trampoline passes arg in a0. */

s32 sceClose(s32 fd);

int sceLseek(int a, int b, int c);

u8 *rcbgTrxGetEntryData(RcbgTrx *o, int n);

void MovieClearFlagBit16(void);

void MovieViewer_PlayLoop(void);

int CdQueueSectorRead(int sector, int group, int index);

int yiTexReadNB(int group, int map);

void func_202F848(int a, int b, int c, int d, int e, int (*fn)(void *, int, int));

int yiGui_setfogparam_proc(void *win, int msg, int param);

int yiKeyFrame_attachChrDObj(void *p, int id, sptr chr, int c);

void rcbgFini(void);

void rcbgProc(void);

void rcbgDraw(void);

void rcbgDrawLayerChadist(void);

void rcbgDebugInitStub_Inner(void);

void yiRender_term(void *p);

sptr Sg_MemReallocTmp(sptr a, s32 b);

/* allocator taking (size, kind, source-file string, line) */
void *TkMalloc(s32 size);
void TkFree(void *buffer);
void *Math_RoundUp(void *buffer, u32 alignment);
void *TkCdReadWithMalloc(int group, int index);
void *TkCdReadWithMallocWithMessage(int group, int index);
void *TkCdReadWithMalloc2(int group, int index, int minimum);
void SndStandbyShoutStream(void *buffer, int size);
void SqsSeBlockDataSend(SqsSeBlockHeader *data);
void SqsInitWaveInfo(void *buffer, int size, int addr);
void SqsInitMusicInfo(void *buffer, int size, int addr);
void *user_malloc(int size, int owner, const char *file, int line);

void *_rcAlloc(int size, const char *file, int line);

void MovieStartById(int a, int b);

int sceCdGetError(void);

void sceIpuInit(void);

void movieHardWareInit(void);

void yiResetObj(void);

void yiResetTex(void);

void Sg_MapSetPtr(struct GuideSrc *map);

void yiGetLightInfo(void);

struct YiRenderWork;
u32 yiPacketConvToOMD(struct YiRenderWork *work, void *buf, u32 idx);

void rcbgModelFini(void *p);

void rcbgGuideFini(void *p);

void rcbgPSimFini(void *p);

void rcfxParticleFini(void *p);

void chr_movie_main(int i);

void printf_hook_set(void (*fn)(void));

s32 sceGetstat(u8 *a, void *buf);

RcbgTrxTex *rcbgTrxTexNew(void);

void yiClearLoadedObjTexIds(int which);

void MovieViewer_FrameOutWithMessage(void);

int hdd_mount_dev(void);

void TkRefreshHDDMode(void);

int yiKeyFrame_attachDObj(void *p, int a, int b, int c);

SgDBuffDc *Sg_GetDBuffDC(s32 *frameCount);

void op_frame_draw_acc_path3(int otherBuffer);

void yiSendGifDma(const void *packet, int qwc);

void yiSendTexFlush(sptr a);

void MovieSetFlags(int a);

int sprintf(char *buf, const char *fmt, ...);

int chr_texanim_set(ChrParamSub *sub, Chr *owner);
void chr_texanim_memory_move_old(ChrParamSub *sub, int idx);

void chr_texanim_memory_move_new(ChrParamSub *sub, int idx);

void tex_anim_pos_set_old(int slot, int channel, int value);

void TexAnim_ResetPos(int slot, int channel, int value);

void chr_texanim_del(int i);
void chr_texanim_main_sub_old(int a);

void chr_texanim_main_sub_new(int a);

int func_2072900(int a);

int yiObjReadNB(int group, int map, int jumpMapId);

void rcbgModelInit(void *p);

void rcbgGuideInit(void *p);

void rcbgTrxInit(RcbgTrx *o);

struct R2Obj1A44;
void rcfxParticleInit(struct R2Obj1A44 *o);


struct YnChunk;
void rcbgLoadBin(struct YnChunk *c);

void rcbgPreSetSceneNo(int a);



void Guide_FadeOff(void);

void rcefAnimeDraw(RcefAnimation *o);

void rcefAnimeStep(RcefAnimation *o);

void pppFpLoop(void);

int yiMapReadMaster(int texGroup, int texFile, int objGroup, int objFile, int unused);

struct YiMesh1854D8;
int yiPacketConvToOMD_DRAWACC(struct YiRenderWork *ctx, struct YiMesh1854D8 *mesh, float *min, float *max, int height, u64 frame, u64 scissor, float scale);

void yiAnimDetachAll(void *p, int a, int b);

void yiAnimDetach(void *p, int a, int b);

int sceIoctl(int fd, int cmd, void *arg);

/* text item drawing (c_1F1408), see TextItem / TOGlyphInfo */
struct TOGlyphInfo;
void TOAdpGlyphFill(TextItem *it, struct TOGlyphInfo *ci);
void TOAdpGlyphEdge(TextItem *it, struct TOGlyphInfo *ci);
void TOAdpGlyphDraw(TextItem *it, struct TOGlyphInfo *ci);
void TOGlyphAdvance(TextItem *it, struct TOGlyphInfo *ci);
void TOMakePktFont1612Edge(TextItem *it, struct TOGlyphInfo *ci);
void TOMakePktFont1612Font(TextItem *it, struct TOGlyphInfo *ci);
void TOMakePktFontLItalicEdge(TextItem *it, struct TOGlyphInfo *ci);
void TOMakePktFontLItalicFont(TextItem *it, struct TOGlyphInfo *ci);
void TOMakePktFont1612Shadow(TextItem *it, struct TOGlyphInfo *ci);

/* Shared by actor opcode wrappers and q1 handlers. */
void AtelSetSnd3dVolumeDiffRatio(float v);

void Sg_PLightSetColor(s32 index, s32 r, s32 g, s32 b);

#endif /* FFX_FUNCS_MISC_H */
