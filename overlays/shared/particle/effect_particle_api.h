#ifndef FFX_P8_OVERLAY_H
#define FFX_P8_OVERLAY_H

/* Package p8: shared Ch/Ms/ppp helpers linked next to ovl_09053_pool in ~215 containers. */

#include "shared/battle/effect_types.h"

extern P8Targets g_targets;
extern P8PppMgr *g_PppCurrentHeapMgr;
extern P8Mtx g_pppWorldMatrix;
extern P8Mtx g_pppCameraMatrix;
extern P8Mtx g_pppWorldViewMatrix;
extern P8Mtx g_pppScreenMatrix;
extern P8Mtx g_pppWorldScreenMatrix;
extern P8Vec g_pppChrScale;
extern void *g_pppPacketPtr;

struct PppMngFull;
void _pppAllFreePObject(struct PppMngFull *o);
struct PppPdt;
void _pppStartPart(P8PObj *o, int a1, struct PppPdt *pdt, int a3);
void _pppInitData(P8PppCfg *cfg, void *data);
void pppInitEnv(P8PppMgr *mgr, P8PppCfg *cfg, void *buf, int size);
int _pppRunPart(struct PppMngFull *slot, int flags);
void sceVu0ApplyMatrix(P8Vec *out, P8Mtx *m, P8Vec *v);
void sceVu0MulMatrix(P8Mtx *dst, P8Mtx *a, P8Mtx *b);
void sceVu0CopyMatrix(P8Mtx *dst, P8Mtx *src);
void sceVu0UnitMatrix(P8Mtx *m);
void sceVu0RotMatrixZ(P8Mtx *dst, P8Mtx *src, float a);
void sceVu0RotMatrixX(P8Mtx *dst, P8Mtx *src, float a);
void sceVu0RotMatrixY(P8Mtx *dst, P8Mtx *src, float a);
void sceVu0RotMatrix(P8Mtx *dst, P8Mtx *src, P8Vec *rot);
void sceVu0CopyVectorXYZ(P8Vec *dst, P8Vec *src);
void sceVu0ScaleVectorXYZ(P8Vec *out, P8Vec *v, float s);

/* effect_list_pool.c */
void effect_list_init(P8List *list);
int effect_list_push_back(P8List *list, void *val);
int effect_list_remove(P8List *list, void *val);
void effect_list_iter_next(P8List *list);
void *effect_list_iter_get(P8List *list);

#endif /* FFX_P8_OVERLAY_H */
