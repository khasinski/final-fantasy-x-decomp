#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
typedef struct SpawnParticle_09521 {
    u8 pad00[0x10];
    float pos[3];       /* 0x10 */
    float f1c;          /* 0x1C */
    float vel[3];       /* 0x20 */
    float f2c;          /* 0x2C */
    int w30;            /* 0x30 */
    int w34;            /* 0x34 */
    int w38;            /* 0x38 */
    u8 pad3c[0x34];
    float f70;          /* 0x70 */
    float f74;          /* 0x74 */
    u8 pad78[0xC];
    float f84;          /* 0x84 */
} SpawnParticle_09521;

typedef struct SceneVector_09521_main0 {
    float x, y, z, w;
} __attribute__((aligned(8))) SceneVector_09521_main0;


extern HeapCfg *D_01B0050C;
extern HeapMgr D_01B00510;
extern Slot80 D_01B00540;
extern Slot80 D_01B005C0;
extern Slot80 D_01B00640;
extern Slot80 D_01B006C0;
extern Slot80 D_01B00740;
extern Slot80 D_01B007C0;

extern float D_01B18740[4];
extern float D_01B18750[4];
extern float D_01B18760[4];
extern float D_01B18770[4];
extern float D_01B18780[4];
extern float D_01B18790[4];

extern char D_01B1AF48[];
extern char D_01B1AF58[];
extern char D_01B1AF70[];
extern char D_01B1AF88[];
extern char D_01B1AFA0[];
extern char D_01B1AFB0[];
extern SceneVector_09521_main0 D_01B1AFC0;
extern char D_01B1AFD0[];
extern char D_01B1AFE8[];
extern char D_01B1B000[];
extern char D_01B1B018[];
extern char D_01B1B030[];
extern char D_01B1B048[];

SpawnParticle_09521 *anim_particle_pool_alloc(void *, void *);
int func_01B1A348(char *, ...);
struct Chr;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct SceneVector_09521_main0 *in, struct SceneVector_09521_main0 *out);

int func_01B187B8(void)
{
    return 1;
}

void besaid_splash_spawn_droplet(void *a0, void *a1, float *a2)
{
    SpawnParticle_09521 *p = anim_particle_pool_alloc(a0, a1);

    if (p == 0) {
        return;
    }
    p->w34 = 0x19;
    p->w30 = 0x19;
    p->w38 = 2;
    p->pos[0] = a2[0] + ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 7.0f;
    p->pos[1] = a2[1] + ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 7.0f;
    p->pos[2] = a2[2] + ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 7.0f;
    p->vel[1] = (float)(func_002EFD78() & 0x7FFF) / 32767.0f;
    p->f74 = TkDegtoRad(((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 360.0f);
    p->f70 = (float)((double)((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 0.02);
}

void besaid_splash_spawn_ball_spray(void *a0, void *a1, float *a2)
{
    float v[4];
    SpawnParticle_09521 *p = anim_particle_pool_alloc(a0, a1);
    float r;

    if (p == 0) {
        return;
    }
    p->w34 = 3;
    r = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 0.5f + 2.0f;
    v[0] = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f;
    v[1] = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f;
    v[2] = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f;
    v[3] = 1.0f;
    sceVu0Normalize(v, v);
    p->pos[0] = a2[0] + v[0] * r;
    p->pos[1] = a2[1] + v[1] * r;
    p->pos[2] = a2[2] + v[2] * r;
    p->vel[0] = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 0.01f;
    p->vel[1] = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 0.01f;
    p->vel[2] = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 0.01f;
    p->f74 = TkDegtoRad(((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 360.0f);
    p->f70 = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f + 0.3f) * (1.0f / 150.0f);
    p->f84 = 1.0f / 3.0f;
}

#define SHARED_FN besaid_splash_bubble_init
#define SHARED_S1 func_01B1A348
#define SHARED_S2 D_01B1AF48
#define SHARED_S3 D_01B00510
#define SHARED_S4 D_01B00540
#define SHARED_S5 D_01B0050C
#include "shared/func_01B18BE0_09521.inc.c"
#include "ovl_globals.h"
#include "externs.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5

int besaid_splash_bubble_update(void)
{
    Ch_ElemGetPos(D_01B181E0, 0x66, 0, (struct SceneVector_09521_main0 *)D_01B18740);
    D_01B18740[1] -= 0.2f;
    g_PppCurrentHeapMgr = &D_01B00510;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    D_01B00540.pose.position.x = D_01B18740[0];
    D_01B00540.pose.position.y = D_01B18740[1];
    D_01B00540.pose.position.z = D_01B18740[2];
    pppSetMatrix(&D_01B00540);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00510;
    _pppRunPart(&D_01B00540, PARTICLE_STEP_CALLBACKS);
    return 1;
}

int besaid_splash_bubble_close(void)
{
    g_PppCurrentHeapMgr = &D_01B00510;
    _pppAllFreePObject(&D_01B00540);
    func_01B1A348(D_01B1AF58, D_01B181E8);
    return 1;
}

int besaid_splash_small_init(void)
{
    func_01B1A348(D_01B1AF70, D_01B181E8);
    g_PppCurrentHeapMgr = &D_01B00510;
    _pppStartPart(&D_01B005C0, 0x1000, PARTICLE_PART(D_01B0050C->parts, 6), 1);
    D_01B005C0.pose.position.x = 0.0f;
    D_01B005C0.pose.position.y = 0.0f;
    D_01B005C0.pose.position.z = 0.0f;
    D_01B005C0.pose.position.w = 1.0f;
    D_01B005C0.pose.angles[0] = 0;
    D_01B005C0.pose.angles[1] = 0;
    D_01B005C0.pose.angles[2] = 0;
    D_01B005C0.pose.angles[3] = 1;
    D_01B005C0.pose.scale[2] = D_01B005C0.pose.scale[1] = D_01B005C0.pose.scale[0] = 0.03125f;
    D_01B005C0.pose.scale[3] = 1.0f;
    Ch_OptposGet(D_01B181E0, 6, D_01B18750);
    return 1;
}

int besaid_splash_small_update(void)
{
    g_PppCurrentHeapMgr = &D_01B00510;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    D_01B005C0.pose.position.x = D_01B18750[0];
    D_01B005C0.pose.position.y = D_01B18750[1] - 0.5f + 0.2f;
    D_01B005C0.pose.position.z = D_01B18750[2] + 1.0f;
    pppSetMatrix(&D_01B005C0);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00510;
    if (_pppRunPart(&D_01B005C0, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B00510;
        _pppAllFreePObject(&D_01B005C0);
        func_01B1A348(D_01B1AF88);
        return 0;
    }
    return 1;
}

int besaid_splash_medium_init(void)
{
    func_01B1A348(D_01B1AFA0);
    g_PppCurrentHeapMgr = &D_01B00510;
    _pppStartPart(&D_01B00640, 0x1000, PARTICLE_PART(D_01B0050C->parts, 4), 1);
    D_01B00640.pose.position.x = 0.0f;
    D_01B00640.pose.position.y = 0.0f;
    D_01B00640.pose.position.z = 0.0f;
    D_01B00640.pose.position.w = 1.0f;
    D_01B00640.pose.angles[0] = 0;
    D_01B00640.pose.angles[1] = 0;
    D_01B00640.pose.angles[2] = 0;
    D_01B00640.pose.angles[3] = 1;
    D_01B00640.pose.scale[2] = D_01B00640.pose.scale[1] = D_01B00640.pose.scale[0] = 0.0234375f;
    D_01B00640.pose.scale[3] = 1.0f;
    Ch_OptposGet(D_01B181E0, 6, D_01B18760);
    return 1;
}

int besaid_splash_medium_update(void)
{
    g_PppCurrentHeapMgr = &D_01B00510;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    D_01B00640.pose.position.x = D_01B18760[0];
    D_01B00640.pose.position.y = D_01B18760[1] - 0.2f - 0.1f;
    D_01B00640.pose.position.z = D_01B18760[2] + 1.0f;
    pppSetMatrix(&D_01B00640);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00510;
    if (_pppRunPart(&D_01B00640, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B00510;
        _pppAllFreePObject(&D_01B00640);
        func_01B1A348(D_01B1AFB0);
        return 0;
    }
    return 1;
}

int besaid_splash_small2_init(void)
{
    float v0[4];
    float v1[4];
    SceneVector_09521_main0 v2 = D_01B1AFC0;

    func_01B1A348(D_01B1AFD0);
    g_PppCurrentHeapMgr = &D_01B00510;
    _pppStartPart(&D_01B00740, 0x1000, PARTICLE_PART(D_01B0050C->parts, 7), 1);
    D_01B00740.pose.position.x = 0.0f;
    D_01B00740.pose.position.y = 0.0f;
    D_01B00740.pose.position.z = 0.0f;
    D_01B00740.pose.position.w = 1.0f;
    D_01B00740.pose.angles[0] = 0;
    D_01B00740.pose.angles[1] = 0;
    D_01B00740.pose.angles[2] = 0;
    D_01B00740.pose.angles[3] = 1;
    D_01B00740.pose.scale[2] = D_01B00740.pose.scale[1] = D_01B00740.pose.scale[0] = 0.038000003f;
    D_01B00740.pose.scale[3] = 1.0f;
    Ch_OptposGet(D_01B181E0, 6, v1);
    Ch_OptposGet(D_01B181E0, 4, v0);
    D_01B18770[0] = v2.x;
    D_01B18770[1] = v1[1] - 0.5f;
    D_01B18770[2] = v2.z;
    return 1;
}

int besaid_splash_small2_update(void)
{
    g_PppCurrentHeapMgr = &D_01B00510;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    D_01B00740.pose.position.x = D_01B18770[0];
    D_01B00740.pose.position.y = D_01B18770[1] - 0.5f;
    D_01B00740.pose.position.z = D_01B18770[2];
    pppSetMatrix(&D_01B00740);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00510;
    if (_pppRunPart(&D_01B00740, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B00510;
        _pppAllFreePObject(&D_01B00740);
        func_01B1A348(D_01B1AFE8);
        return 0;
    }
    return 1;
}

int besaid_splash_head_init(void)
{
    func_01B1A348(D_01B1B000);
    g_PppCurrentHeapMgr = &D_01B00510;
    _pppStartPart(&D_01B006C0, 0x1000, PARTICLE_PART(D_01B0050C->parts, 1), 1);
    D_01B006C0.pose.position.x = 0.0f;
    D_01B006C0.pose.position.y = 0.0f;
    D_01B006C0.pose.position.z = 0.0f;
    D_01B006C0.pose.position.w = 1.0f;
    D_01B006C0.pose.angles[0] = 0;
    D_01B006C0.pose.angles[1] = 0;
    D_01B006C0.pose.angles[2] = 0;
    D_01B006C0.pose.angles[3] = 1;
    D_01B006C0.pose.scale[2] = D_01B006C0.pose.scale[1] = D_01B006C0.pose.scale[0] = 0.03125f;
    D_01B006C0.pose.scale[3] = 1.0f;
    Ch_OptposGet(D_01B181E0, 1, D_01B18780);
    D_01B18780[1] += 1.0f;
    return 1;
}

int besaid_splash_head_update(void)
{
    g_PppCurrentHeapMgr = &D_01B00510;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    D_01B006C0.pose.position.x = D_01B18780[0];
    D_01B006C0.pose.position.y = D_01B18780[1];
    D_01B006C0.pose.position.z = D_01B18780[2];
    pppSetMatrix(&D_01B006C0);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00510;
    if (_pppRunPart(&D_01B006C0, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B00510;
        _pppAllFreePObject(&D_01B006C0);
        func_01B1A348(D_01B1B018);
        return 0;
    }
    return 1;
}

int besaid_splash_jump_init(void)
{
    func_01B1A348(D_01B1B030);
    g_PppCurrentHeapMgr = &D_01B00510;
    _pppStartPart(&D_01B007C0, 0x1000, PARTICLE_PART(D_01B0050C->parts, 2), 1);
    D_01B007C0.pose.position.x = 0.0f;
    D_01B007C0.pose.position.y = 0.0f;
    D_01B007C0.pose.position.z = 0.0f;
    D_01B007C0.pose.position.w = 1.0f;
    D_01B007C0.pose.angles[0] = 0;
    D_01B007C0.pose.angles[1] = 0;
    D_01B007C0.pose.angles[2] = 0;
    D_01B007C0.pose.angles[3] = 1;
    D_01B007C0.pose.scale[2] = D_01B007C0.pose.scale[1] = D_01B007C0.pose.scale[0] = 0.03125f;
    D_01B007C0.pose.scale[3] = 1.0f;
    Ch_OptposGet(D_01B181E0, 1, D_01B18790);
    D_01B18790[1] -= 5.0f;
    return 1;
}

int besaid_splash_jump_update(void)
{
    g_PppCurrentHeapMgr = &D_01B00510;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    D_01B007C0.pose.position.x = D_01B18790[0];
    D_01B007C0.pose.position.y = D_01B18790[1];
    D_01B007C0.pose.position.z = D_01B18790[2];
    pppSetMatrix(&D_01B007C0);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00510;
    if (_pppRunPart(&D_01B007C0, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B00510;
        _pppAllFreePObject(&D_01B007C0);
        func_01B1A348(D_01B1B048);
        return 0;
    }
    return 1;
}
