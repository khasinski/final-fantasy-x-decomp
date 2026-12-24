#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
#include "vu0_overlay.h"
typedef struct PPool_09521_main3 {
    u8 data[0x70];
} PPool_09521_main3;

extern void *g_pppPacketPtr;

extern void *g_anim_particle_packet_ptr;
extern u8 g_shape_draw_work[];

extern PPool_09521_main3 g_splash_particle_pools[2];

extern char g_msg_effect_terminate_time[];

int effect_debug_log(char *, ...);
void anim_particle_pool_update(void *);
void *anim_particle_pool_draw(void *, void *, void *, float);
int timed_effect_ring_update(void *);
int timed_effect_ring_end_quiet(void *);

void besaid_splash_busy_wait_delay(void)
{
    int i;

    i = 1000000;
    do { i--; MIPS_NOP(); } while (i != 0);
    i = 1000000;
    do { i--; MIPS_NOP(); } while (i != 0);
    i = 1000000;
    do { i--; MIPS_NOP(); } while (i != 0);
    i = 1000000;
    do { i--; MIPS_NOP(); } while (i != 0);
    i = 1000000;
    do { i--; MIPS_NOP(); } while (i != 0);
}

int besaid_splash_effect_update(void)
{
    int i;

    if (Sg_GetCurExecFrames() == 0 || g_motion_ready == 0) {
        return 0;
    }
    g_pppPacketPtr = g_ppp_packet_buf;
    g_anim_particle_packet_ptr = g_anim_particle_packet_buf;
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_update(g_s1_tt_scene);
    }
    if (AtelGetEffectFlag(2) != 0) {
        timed_effect_ring_update(g_s2_tt_scene);
    }
    if (AtelGetEffectFlag(3) != 0) {
        timed_effect_ring_update(g_s3_tt_scene);
    }
    if (AtelGetEffectFlag(4) != 0) {
        timed_effect_ring_update(g_s4_tt_scene);
    }
    if (AtelGetEffectFlag(5) != 0) {
        if (timed_effect_ring_update(g_s5_tt_scene) == 0) {
            effect_debug_log(g_msg_effect_terminate_time, g_effect_frame);
            MsEffectTerminate(g_effect_id);
            return 1;
        }
    }
    if (AtelGetEffectFlag(6) != 0) {
        timed_effect_ring_end_quiet(g_s5_tt_scene);
        effect_debug_log(g_msg_effect_terminate_time, g_effect_frame);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    for (i = 0; i < 2; i++) {
        anim_particle_pool_update(&g_splash_particle_pools[i]);
        g_anim_particle_packet_ptr = anim_particle_pool_draw(&g_splash_particle_pools[i], g_shape_draw_work, g_anim_particle_packet_ptr, 0.0f);
    }
    g_effect_frame++;
    return 1;
}
