#ifndef FFX_OEF_OVERLAY_H
#define FFX_OEF_OVERLAY_H

#include "common.h"
#include "ffx/oef2.h"
#include "ffx/chr_shade.h"

typedef struct OefPartObj {
    u8 pad00[0x1E];
    u16 enabled;       /* 0x1E */
    u8 pad20[0x20];
    float position[4]; /* 0x40 */
    int rotation[3];   /* 0x50 */
    int flag5C;        /* 0x5C */
    float scale[4];    /* 0x60 */
    u8 pad70[0x10];    /* 0x70..0x80 */
} OefPartObj;

extern float eff_sin_t[];
struct HeapMgr;
extern struct HeapMgr *g_PppCurrentHeapMgr;
extern u8 g_pppWorldMatrix[];
extern u8 g_pppCameraMatrix[];
extern u8 g_pppWorldViewMatrix[];
extern u8 g_pppScreenMatrix[];
extern u8 g_pppWorldScreenMatrix[];
extern int g_pppUpdatePaused;
extern u8 *g_pppPacketPtr;

void Ch_ElemGetMatrix(void *chr, int bone, void *dst);
struct Chr;
struct Vec4;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
void Ch_OptposGet(void *chr, int optpos, float *dst);
int Ch_EnBodyHit(void *chr, int enable);
s32 Ch_SetHideEffect(void *chr, s32 on);
void Ch_SetMotionSpeed(void *chr, int speed);
int Sg_GetCurExecFrames(void);
void Ch_ClutDispose(void *chr);
void Ch_ClutCreate(void *chr);
void *AtelGetCharHandleFromBindPC2(int chr_id);
int AtelGetEffectFlag(int bit);
void MsCopyCameraMatrix(void *m);
void MsCopyScreenMatrix(void *m);
struct Chr *MsGetChrHandle(int chr_id);
int MsGetChrMotionSignal(int eff_id);
float MsGetChrHeight(int chr_id);
float MsGetChrWidth(int chr_id);
int MsGetChrPos(int chr_id, float *pos);
int MsSetChrPos(int chr_id, float *pos);
int MsSetDamage(int source_id, int target_selector, int flags);
int MsEffectMotionLevel(int eff_id);
void MsEffectReady(int eff_id, int ready);
void MsEffectTerminate(int eff_id);
int MsGetEff2Chr(int eff_id);
int MsEffectSetMotion(int chr_id, int motion_id);
void MsEffectEndMotion(int chr_id, int end_mode);
u8 *MsGetTargetList(int eff_id, int *count);
void pppEffectInitStub(void);
struct HHead;
void *pppMemAlloc(struct HHead *heap, struct HHead *sub, int size);
struct PppMngFull;
void pppSetMatrix(struct PppMngFull *slot);
int _pppRunPart(struct PppMngFull *slot, int flags);
void pppGetRotMatrixX(void *mtx, int angle);
int op_oef2_sound_cue_multi(Oef2Hdr *res, u16 from, u16 to, int flags);
int op_oef2_se_on(void *se, int pan, int volume_scale);
int op_et_cue_busy_check(int eff_id);
int op_chara_hsv_size_get(void *chr);
struct T6_PackBuf;
void op_chara_hsv_make(struct Chr *chr, struct T6_PackBuf *buf);
void op_chara_hsv(void *chr, void *buf, int a, int b, int c, int d);
u8 *op_flash_ot(u8 *pkt, u32 rgba, unsigned char blend, unsigned char fix);
void op_oef2_set2(void *res);
int op_oef2_tex_clut_cue_multi(void *res, unsigned short from, unsigned short to, int flags);
void sceVu0MulMatrix(void *dst, void *a, void *b);
void sceVu0Normalize(void *dst, void *src);
void sceVu0InterVector(void *dst, void *a, void *b, float t);
void sceVu0SubVector(void *dst, void *a, void *b);
void sceVu0ScaleVector(void *dst, void *src, float scale);

#endif /* FFX_OEF_OVERLAY_H */
