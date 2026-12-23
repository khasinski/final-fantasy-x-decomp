#include "vu0.h"
#include "ovl_resident.h"
#include "ovl_globals.h"

typedef unsigned long u64;

typedef struct {
    s32 f00;
    s32 f04;
    u16 f08;
    u8 f0A;
    u8 pad0B;
    s32 f0C;
    u64 f10;
    u8 pad18[3];
    u8 f1B;
    s32 f1C;
    void *f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 pad30[2];
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 pad48[10];
} DrawParam7190;

typedef struct {
    char pad00[0x16];
    u16 h16;
} Model7190;

typedef struct {
    char pad00[0x8FC];
    Model7190 *mdl;
} Sub7190;

typedef struct {
    char pad00[0x20];
    Sub7190 *sub;
} Env7190;

extern Env7190 *g_PppCurrentHeapMgr;
extern float g_scene_center[3];
extern s32 g_SgPacketPtr;
struct OpMdDrawReq;
extern int op1_md_draw(void *a, struct OpMdDrawReq *req);

void scene_draw_formation_ground_model(void)
{
    DrawParam7190 param;
    float mtx[4][4];
    Model7190 *mdl;

    mdl = g_PppCurrentHeapMgr->sub->mdl;
    MMI_ZERO_MAT4(mtx);
    mtx[3][0] = g_scene_center[0];
    mtx[3][1] = g_scene_center[1] + 0.2f;
    mtx[3][2] = g_scene_center[2];
    mtx[2][2] = 1.0f;
    mtx[1][1] = 1.0f;
    mtx[0][0] = 1.0f;
    mtx[3][3] = 1.0f;
    sceVu0MulMatrix(&mtx[0][0], g_pppCameraMatrix, &mtx[0][0]);
    sceVu0MulMatrix(&mtx[0][0], g_pppScreenMatrix, &mtx[0][0]);

    param.f1B = 0;
    param.f00 = 12;
    param.f08 = mdl->h16;
    param.f04 = g_SgPacketPtr;
    param.f0A = 0;
    param.f1C = 0;
    param.f20 = mtx;
    param.f3C = 0;
    param.f38 = 0;
    param.f0C = 0;
    param.f10 = 0;
    param.f40 = 0;
    param.f44 = 0;
    param.f2C = 0;
    param.f28 = 0;
    param.f24 = 0;
    op1_md_draw(mdl, (struct OpMdDrawReq *)&param);
}
