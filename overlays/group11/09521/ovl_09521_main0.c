#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "externs.h"

typedef struct SceneVector {
    float x, y, z, w;
} __attribute__((aligned(8))) SceneVector;


extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_bubble_part;
extern Slot80 g_smallsplash_part;
extern Slot80 g_splash_part;
extern Slot80 g_headsplash_part;
extern Slot80 g_smallsplash2_part;
extern Slot80 g_jumpsplash_part;

extern float g_bubble_pos[4];
extern float g_smallsplash_base_pos[4];
extern float g_splash_base_pos[4];
extern float g_smallsplash2_base_pos[4];
extern float g_headsplash_pos[4];
extern float g_jumpsplash_pos[4];

extern char g_msg_s1_bubble_init[];
extern char g_msg_s1_bubble_close[];
extern char g_msg_s2_smallsplash_init[];
extern char g_msg_s2_smallsplash_close[];
extern char g_msg_s2_splash_init[];
extern char g_msg_s2_splash_close[];
extern SceneVector g_smallsplash2_fixed_pos;
extern char g_msg_s2_smallsplash2_init[];
extern char g_msg_s2_smallsplash2_close[];
extern char g_msg_s3_headsplash_init[];
extern char g_msg_s3_headsplash_close[];
extern char g_msg_s4_jumpsplash_init[];
extern char g_msg_s4_jumpsplash_close[];


int effect_unused_stub_return_1(void)
{
    return 1;
}

void besaid_splash_spawn_droplet(AnimatedParticlePool *pool, ShapeAnimation *animation, float *center)
{
    AnimatedParticle *p = anim_particle_pool_alloc(pool, animation);

    if (p == 0) {
        return;
    }
    p->remaining = 0x19;
    p->life = 0x19;
    p->flags = 2;
    p->pos[0] = center[0] + ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 7.0f;
    p->pos[1] = center[1] + ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 7.0f;
    p->pos[2] = center[2] + ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 7.0f;
    p->velocity[1] = (float)(rand() & 0x7FFF) / 32767.0f;
    p->anim.rotation = TkDegtoRad(((float)(rand() & 0x7FFF) / 32767.0f) * 360.0f);
    p->anim.scale = (float)((double)((float)(rand() & 0x7FFF) / 32767.0f) * 0.02);
}

void besaid_splash_spawn_ball_spray(AnimatedParticlePool *pool, ShapeAnimation *animation, float *center)
{
    float v[4];
    AnimatedParticle *p = anim_particle_pool_alloc(pool, animation);
    float r;

    if (p == 0) {
        return;
    }
    p->remaining = 3;
    r = ((float)(rand() & 0x7FFF) / 32767.0f) * 0.5f + 2.0f;
    v[0] = ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f;
    v[1] = ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f;
    v[2] = ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f;
    v[3] = 1.0f;
    sceVu0Normalize(v, v);
    p->pos[0] = center[0] + v[0] * r;
    p->pos[1] = center[1] + v[1] * r;
    p->pos[2] = center[2] + v[2] * r;
    p->velocity[0] = ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 0.01f;
    p->velocity[1] = ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 0.01f;
    p->velocity[2] = ((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f * 0.01f;
    p->anim.rotation = TkDegtoRad(((float)(rand() & 0x7FFF) / 32767.0f) * 360.0f);
    p->anim.scale = ((float)(rand() & 0x7FFF) / 32767.0f + 0.3f) * (1.0f / 150.0f);
    p->anim.alpha = 1.0f / 3.0f;
}

#define SHARED_FN besaid_splash_bubble_init
#define SHARED_S1 effect_debug_log
#define SHARED_S2 g_msg_s1_bubble_init
#define SHARED_S3 g_particle_heap_mgr
#define SHARED_S4 g_bubble_part
#define SHARED_S5 g_particle_cfg
#include "shared/func_01B18BE0_09521.inc.c"
#include "ovl_globals.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5

int besaid_splash_bubble_update(void)
{
    Ch_ElemGetPos(g_tidus_chr, 0x66, 0, (struct Vec4 *)g_bubble_pos);
    g_bubble_pos[1] -= 0.2f;
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_bubble_part.pose.position.x = g_bubble_pos[0];
    g_bubble_part.pose.position.y = g_bubble_pos[1];
    g_bubble_part.pose.position.z = g_bubble_pos[2];
    pppSetMatrix(&g_bubble_part);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppRunPart(&g_bubble_part, PARTICLE_STEP_CALLBACKS);
    return 1;
}

int besaid_splash_bubble_close(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(&g_bubble_part);
    effect_debug_log(g_msg_s1_bubble_close, g_effect_frame);
    return 1;
}

int besaid_splash_small_init(void)
{
    effect_debug_log(g_msg_s2_smallsplash_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_smallsplash_part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 6), 1);
    g_smallsplash_part.pose.position.x = 0.0f;
    g_smallsplash_part.pose.position.y = 0.0f;
    g_smallsplash_part.pose.position.z = 0.0f;
    g_smallsplash_part.pose.position.w = 1.0f;
    g_smallsplash_part.pose.angles[0] = 0;
    g_smallsplash_part.pose.angles[1] = 0;
    g_smallsplash_part.pose.angles[2] = 0;
    g_smallsplash_part.pose.angles[3] = 1;
    g_smallsplash_part.pose.scale[2] = g_smallsplash_part.pose.scale[1] = g_smallsplash_part.pose.scale[0] = 0.03125f;
    g_smallsplash_part.pose.scale[3] = 1.0f;
    Ch_OptposGet(g_tidus_chr, 6, g_smallsplash_base_pos);
    return 1;
}

int besaid_splash_small_update(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_smallsplash_part.pose.position.x = g_smallsplash_base_pos[0];
    g_smallsplash_part.pose.position.y = g_smallsplash_base_pos[1] - 0.5f + 0.2f;
    g_smallsplash_part.pose.position.z = g_smallsplash_base_pos[2] + 1.0f;
    pppSetMatrix(&g_smallsplash_part);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(&g_smallsplash_part, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(&g_smallsplash_part);
        effect_debug_log(g_msg_s2_smallsplash_close);
        return 0;
    }
    return 1;
}

int besaid_splash_medium_init(void)
{
    effect_debug_log(g_msg_s2_splash_init);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_splash_part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 4), 1);
    g_splash_part.pose.position.x = 0.0f;
    g_splash_part.pose.position.y = 0.0f;
    g_splash_part.pose.position.z = 0.0f;
    g_splash_part.pose.position.w = 1.0f;
    g_splash_part.pose.angles[0] = 0;
    g_splash_part.pose.angles[1] = 0;
    g_splash_part.pose.angles[2] = 0;
    g_splash_part.pose.angles[3] = 1;
    g_splash_part.pose.scale[2] = g_splash_part.pose.scale[1] = g_splash_part.pose.scale[0] = 0.0234375f;
    g_splash_part.pose.scale[3] = 1.0f;
    Ch_OptposGet(g_tidus_chr, 6, g_splash_base_pos);
    return 1;
}

int besaid_splash_medium_update(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_splash_part.pose.position.x = g_splash_base_pos[0];
    g_splash_part.pose.position.y = g_splash_base_pos[1] - 0.2f - 0.1f;
    g_splash_part.pose.position.z = g_splash_base_pos[2] + 1.0f;
    pppSetMatrix(&g_splash_part);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(&g_splash_part, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(&g_splash_part);
        effect_debug_log(g_msg_s2_splash_close);
        return 0;
    }
    return 1;
}

int besaid_splash_small2_init(void)
{
    float optpos4[4];
    float optpos6[4];
    SceneVector fixed_pos = g_smallsplash2_fixed_pos;

    effect_debug_log(g_msg_s2_smallsplash2_init);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_smallsplash2_part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 7), 1);
    g_smallsplash2_part.pose.position.x = 0.0f;
    g_smallsplash2_part.pose.position.y = 0.0f;
    g_smallsplash2_part.pose.position.z = 0.0f;
    g_smallsplash2_part.pose.position.w = 1.0f;
    g_smallsplash2_part.pose.angles[0] = 0;
    g_smallsplash2_part.pose.angles[1] = 0;
    g_smallsplash2_part.pose.angles[2] = 0;
    g_smallsplash2_part.pose.angles[3] = 1;
    g_smallsplash2_part.pose.scale[2] = g_smallsplash2_part.pose.scale[1] = g_smallsplash2_part.pose.scale[0] = 0.038000003f;
    g_smallsplash2_part.pose.scale[3] = 1.0f;
    Ch_OptposGet(g_tidus_chr, 6, optpos6);
    Ch_OptposGet(g_tidus_chr, 4, optpos4);
    g_smallsplash2_base_pos[0] = fixed_pos.x;
    g_smallsplash2_base_pos[1] = optpos6[1] - 0.5f;
    g_smallsplash2_base_pos[2] = fixed_pos.z;
    return 1;
}

int besaid_splash_small2_update(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_smallsplash2_part.pose.position.x = g_smallsplash2_base_pos[0];
    g_smallsplash2_part.pose.position.y = g_smallsplash2_base_pos[1] - 0.5f;
    g_smallsplash2_part.pose.position.z = g_smallsplash2_base_pos[2];
    pppSetMatrix(&g_smallsplash2_part);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(&g_smallsplash2_part, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(&g_smallsplash2_part);
        effect_debug_log(g_msg_s2_smallsplash2_close);
        return 0;
    }
    return 1;
}

int besaid_splash_head_init(void)
{
    effect_debug_log(g_msg_s3_headsplash_init);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_headsplash_part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    g_headsplash_part.pose.position.x = 0.0f;
    g_headsplash_part.pose.position.y = 0.0f;
    g_headsplash_part.pose.position.z = 0.0f;
    g_headsplash_part.pose.position.w = 1.0f;
    g_headsplash_part.pose.angles[0] = 0;
    g_headsplash_part.pose.angles[1] = 0;
    g_headsplash_part.pose.angles[2] = 0;
    g_headsplash_part.pose.angles[3] = 1;
    g_headsplash_part.pose.scale[2] = g_headsplash_part.pose.scale[1] = g_headsplash_part.pose.scale[0] = 0.03125f;
    g_headsplash_part.pose.scale[3] = 1.0f;
    Ch_OptposGet(g_tidus_chr, 1, g_headsplash_pos);
    g_headsplash_pos[1] += 1.0f;
    return 1;
}

int besaid_splash_head_update(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_headsplash_part.pose.position.x = g_headsplash_pos[0];
    g_headsplash_part.pose.position.y = g_headsplash_pos[1];
    g_headsplash_part.pose.position.z = g_headsplash_pos[2];
    pppSetMatrix(&g_headsplash_part);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(&g_headsplash_part, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(&g_headsplash_part);
        effect_debug_log(g_msg_s3_headsplash_close);
        return 0;
    }
    return 1;
}

int besaid_splash_jump_init(void)
{
    effect_debug_log(g_msg_s4_jumpsplash_init);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_jumpsplash_part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 2), 1);
    g_jumpsplash_part.pose.position.x = 0.0f;
    g_jumpsplash_part.pose.position.y = 0.0f;
    g_jumpsplash_part.pose.position.z = 0.0f;
    g_jumpsplash_part.pose.position.w = 1.0f;
    g_jumpsplash_part.pose.angles[0] = 0;
    g_jumpsplash_part.pose.angles[1] = 0;
    g_jumpsplash_part.pose.angles[2] = 0;
    g_jumpsplash_part.pose.angles[3] = 1;
    g_jumpsplash_part.pose.scale[2] = g_jumpsplash_part.pose.scale[1] = g_jumpsplash_part.pose.scale[0] = 0.03125f;
    g_jumpsplash_part.pose.scale[3] = 1.0f;
    Ch_OptposGet(g_tidus_chr, 1, g_jumpsplash_pos);
    g_jumpsplash_pos[1] -= 5.0f;
    return 1;
}

int besaid_splash_jump_update(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_jumpsplash_part.pose.position.x = g_jumpsplash_pos[0];
    g_jumpsplash_part.pose.position.y = g_jumpsplash_pos[1];
    g_jumpsplash_part.pose.position.z = g_jumpsplash_pos[2];
    pppSetMatrix(&g_jumpsplash_part);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(&g_jumpsplash_part, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(&g_jumpsplash_part);
        effect_debug_log(g_msg_s4_jumpsplash_close);
        return 0;
    }
    return 1;
}
