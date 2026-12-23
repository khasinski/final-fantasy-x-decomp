#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
typedef struct SceneVector_09521_main1 {
    float x, y, z, w;
} __attribute__((aligned(8))) SceneVector_09521_main1;


extern HeapCfg *D_01B0050C;
extern HeapMgr D_01B00510;
extern Slot80 D_01B00840;
extern Slot80 D_01B00940;

extern u8 D_01B18100[];
extern float D_01B187A0[4];

extern char D_01B1B060[];
extern char D_01B1B078[];
extern char D_01B1B090[];
extern SceneVector_09521_main1 D_01B1B0B0;
extern char D_01B1B0C0[];

void besaid_splash_spawn_droplet(void *, void *, float *);
int func_01B1A348(char *, ...);
struct Chr;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct SceneVector_09521_main1 *in, struct SceneVector_09521_main1 *out);

int besaid_splash_emit_tidus_droplets(void)
{
    float v[4];
    int i;

    Ch_OptposGet(D_01B181E0, 6, v);
    for (i = 0; i < 5; i++) {
        besaid_splash_spawn_droplet(D_01B18100, D_01B009C0, v);
    }
    return 1;
}

int besaid_splash_kick_init(void)
{
    func_01B1A348(D_01B1B060);
    g_PppCurrentHeapMgr = &D_01B00510;
    _pppStartPart(&D_01B00840, 0x1000, PARTICLE_PART(D_01B0050C->parts, 3), 1);
    D_01B00840.pose.position.x = 0.0f;
    D_01B00840.pose.position.y = 0.0f;
    D_01B00840.pose.position.z = 0.0f;
    D_01B00840.pose.position.w = 1.0f;
    D_01B00840.pose.angles[0] = 0;
    D_01B00840.pose.angles[1] = 0;
    D_01B00840.pose.angles[2] = 0;
    D_01B00840.pose.angles[3] = 1;
    D_01B00840.pose.scale[2] = D_01B00840.pose.scale[1] = D_01B00840.pose.scale[0] = 0.0625f;
    D_01B00840.pose.scale[3] = 1.0f;
    Ch_ElemGetPos(D_01B181E0, 0x55, 0, (struct SceneVector_09521_main1 *)D_01B187A0);
    return 1;
}

int besaid_splash_kick_update(void)
{
    g_PppCurrentHeapMgr = &D_01B00510;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    D_01B00840.pose.position.x = D_01B187A0[0];
    D_01B00840.pose.position.y = D_01B187A0[1];
    D_01B00840.pose.position.z = D_01B187A0[2];
    pppSetMatrix(&D_01B00840);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00510;
    _pppRunPart(&D_01B00840, PARTICLE_STEP_CALLBACKS);
    return 1;
}

int besaid_splash_kick_close(void)
{
    g_PppCurrentHeapMgr = &D_01B00510;
    _pppAllFreePObject(&D_01B00840);
    func_01B1A348(D_01B1B078);
    return 1;
}

int besaid_splash_land_init(void)
{
    func_01B1A348(D_01B1B090);
    g_PppCurrentHeapMgr = &D_01B00510;
    _pppStartPart(&D_01B00940, 0x1000, PARTICLE_PART(D_01B0050C->parts, 2), 1);
    D_01B00940.pose.position.x = 0.0f;
    D_01B00940.pose.position.y = 0.0f;
    D_01B00940.pose.position.z = 0.0f;
    D_01B00940.pose.position.w = 1.0f;
    D_01B00940.pose.angles[0] = 0;
    D_01B00940.pose.angles[1] = 0;
    D_01B00940.pose.angles[2] = 0;
    D_01B00940.pose.angles[3] = 1;
    D_01B00940.pose.scale[2] = D_01B00940.pose.scale[1] = D_01B00940.pose.scale[0] = 0.05f;
    D_01B00940.pose.scale[3] = 1.0f;
    return 1;
}

int besaid_splash_land_update(void)
{
    SceneVector_09521_main1 v = D_01B1B0B0;

    g_PppCurrentHeapMgr = &D_01B00510;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    D_01B00940.pose.position.x = v.x;
    D_01B00940.pose.position.y = v.y + 5.0f;
    D_01B00940.pose.position.z = v.z;
    pppSetMatrix(&D_01B00940);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00510;
    _pppRunPart(&D_01B00940, PARTICLE_STEP_CALLBACKS);
    return 1;
}

int besaid_splash_land_close(void)
{
    g_PppCurrentHeapMgr = &D_01B00510;
    _pppAllFreePObject(&D_01B00940);
    func_01B1A348(D_01B1B0C0);
    return 1;
}
