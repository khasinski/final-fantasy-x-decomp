/* Effect 09314 (Mana Beam): an attack on up to three targets. The init darkens the screen, turns the caster to the
 * first target and starts three particles in front of it. One of four effect scripts, chosen by the number of targets
 * and, for two, the angle between them, starts charge sparks around the caster and then hits the targets one by one
 * with damage and sparks. With two or three targets the caster turns to the last one after the first hit. */
#include "shared/particle/particle_config.h"
#include "shared/motion/motion_sequence.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/color/color_track.h"
#include "resources.h"
#include "shared/battle/effect_api.h"

extern u8 g_work_mem[];
extern s32 g_effect_id;
extern u8 *g_shape_packet_buf;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern P8PppMgr g_particle_mgr;
extern u8 g_particle_prop_ops[];
extern P8PObj g_caster_particles[];
extern void mana_beam_sync_caster_yaw(P8PObj *);
extern u8 g_caster_sound_cmds[];
extern ColorTrack g_screen_flash;
extern P8Fade g_screen_fades[];
extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_caster_motion_cmds[];
extern void mana_beam_main_task(P8Task *);

extern void mana_beam_select_script(void);

/* Partition Mana Beam work memory, spawn caster beam particles, screen flash/fades, and enqueue tasks. */
s32 mana_beam_scene_init(void)
{
    u8 *workMem = g_work_mem;
    struct Oef2Hdr *res;
    P8PppMgr *mgr;
    P8PObj *part;
    P8Fade *fades;
    ColorTrack *flash;
    P8Task *task;

    g_particle_heap_buf = workMem;
    g_ppp_packet_buf = workMem + 0x40000;
    g_shape_packet_buf = workMem + 0x140000;
    effect_targets_sort_list(g_effect_id, 0);

    res = &g_effect_oef2_data;
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    {
        u8 *firstTrans;
        void (*syncYaw)(P8PObj *);
        part = g_caster_particles;
        particle_mgr_start(mgr, part, 0, 0.192f, 16, 0, 0);
        firstTrans = (u8 *)part->trans.f;
        effect_target_get_pos(-1, firstTrans, 0);
        part->trans.v.y -= 28.0f;
        part->offset.v.z -= 32.0f;
        syncYaw = mana_beam_sync_caster_yaw;
        part->on_tick = syncYaw;
        effect_sound_seq_init(workMem + 0x16C000, res, g_caster_sound_cmds);
        part->attachment = workMem + 0x16C000;
        part++;

        particle_mgr_start(mgr, part, 1, 0.216f, 122, 0, 0);
        effect_target_get_pos(-1, part->trans.f, 0);
        part->trans.v.y -= 23.0f;
        part->offset.v.z -= 30.0f;
        part->on_tick = syncYaw;

        part = (P8PObj *)(firstTrans + 400);
        particle_mgr_start(mgr, part, 2, 1.08f, 16, 0, 0);
        effect_target_get_pos(-1, firstTrans + 608, 3);
        part->trans.v.y -= 0.1f;
        part->offset.v.z -= 30.0f;
        part->on_tick = syncYaw;
    }

    flash = &g_screen_flash;
    flash->start[2] = 255;
    flash->start[1] = 255;
    flash->start[0] = 255;
    flash->start[3] = 128;
    flash->delay = 121;
    flash->blend = 72;
    flash->end[3] = 0;
    flash->end[2] = 0;
    flash->end[1] = 0;
    flash->end[0] = 0;
    flash->fix = 0;
    effect_color_flash_start(flash, 16);

    fades = g_screen_fades;
    effect_screen_fade_gray_start(&fades[0], 1.0f, 0.5f, 32, 32);
    effect_screen_fade_gray_start(&fades[1], 0.5f, 1.0f, 16, 220);
    effect_set_map_color_mod(1);
    effect_caster_face_target(0, 2, 12);
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    mana_beam_select_script();
    task = effect_task_alloc(shape_draw_work_reset_packet);
    task->group = 1;
    effect_task_enqueue(task);
    simple_particle_pool_init(workMem + 0x160000, 512);
    task = effect_task_alloc(mana_beam_main_task);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}
