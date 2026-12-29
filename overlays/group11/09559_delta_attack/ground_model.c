#include "ffx/types.h"
#include "vu0.h"
#include "ffx/model_draw_types.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"

extern HeapMgr *g_PppCurrentHeapMgr;
extern float g_scene_center[3];
extern void *g_SgPacketPtr;
extern u8 *op1_md_draw(OmdH *model, OpMdDrawReq *req);

void scene_draw_formation_ground_model(void)
{
    OpMdDrawReq request;
    float mtx[4][4];
    OmdH *model;

    model = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[71].shape);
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

    request.color.channel[3] = 0;
    request.alphaBlend = model->blend.alphaBlend;
    request.flags = 12;
    request.workBuffer = g_SgPacketPtr;
    request.unused0A = 0;
    request.specular = 0;
    request.matrix = mtx;
    request.geometry.normals = 0;
    request.geometry.points = 0;
    request.textureOffsets.packed = 0;
    request.uv.packed = 0;
    request.drawParams = 0;
    request.secondMatrix = 0;
    request.localMatrix = 0;
    request.lightPositions = 0;
    request.lightColors = 0;
    op1_md_draw(model, &request);
}
