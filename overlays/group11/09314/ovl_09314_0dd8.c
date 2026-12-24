#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "p8_types.h"
#include "externs.h"

typedef struct {
    u8 pad00[0xD0];
    float x, y, z, w;
    float e0, e4, e8, ec;
    u8 padF0[0x14];
    void *fn104;
    u8 pad108[0x8];
    void *p110;
    u8 pad114[0x1C];
} Obj130_09314;

typedef struct {
    u8 pad00[0x80];
    u8 b80, b81, b82, b83;
    u8 b84, b85, b86, b87;
    s32 w88;
    u8 pad8C[0xC];
    u8 b98, b99;
} Obj8490;

extern u8 g_work_mem[];
extern s32 g_effect_id;
extern u8 *g_shape_packet_buf;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern P8PppMgr g_particle_mgr;
extern u8 g_particle_prop_ops[];
extern Obj130_09314 g_caster_particles[];
extern u8 mana_beam_sync_caster_yaw[];
extern u8 g_caster_sound_cmds[];
extern Obj8490 g_screen_flash;
extern u8 g_screen_fades[];
extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_caster_motion_cmds[];
extern void shape_draw_work_reset_packet(P8Task *);
extern void mana_beam_main_task(P8Task *);

extern void effect_targets_sort_list(s32, s32);
extern void particle_mgr_init(void *, void *, void *, s32);
extern void particle_mgr_start(void *, void *, s32, s32, s32, s32, float);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_color_flash_start(void *, s32);
extern void effect_screen_fade_gray_start(void *, s32, s32, float, float);
extern void effect_set_map_color_mod(s32);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void mana_beam_select_script(void);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void simple_particle_pool_init(void *, s32);

s32 mana_beam_scene_init(void)
{
    u8 *s4 = g_work_mem;
    struct Oef2Hdr *s2;
    P8PppMgr *s1;
    Obj130_09314 *s6;
    u8 *s0;
    Obj8490 *v0;
    P8Task *n;

    g_particle_heap_buf = s4;
    g_ppp_packet_buf = s4 + 0x40000;
    g_shape_packet_buf = s4 + 0x140000;
    effect_targets_sort_list(g_effect_id, 0);

    s2 = &g_effect_oef2_data;
    s1 = &g_particle_mgr;
    s1->cfg = P8ParticleConfig(s2, 0);
    particle_mgr_init(s1, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    {
        u8 *s5;
        void *s3;
        s6 = g_caster_particles;
        particle_mgr_start(s1, s6, 0, 16, 0, 0, 0.192f);
        s5 = (u8 *)&s6->x;
        effect_target_get_pos(-1, s5, 0);
        s6->y -= 28.0f;
        s6->e8 -= 32.0f;
        s3 = mana_beam_sync_caster_yaw;
        s6->fn104 = s3;
        effect_sound_seq_init(s4 + 0x16C000, s2, g_caster_sound_cmds);
        s6->p110 = s4 + 0x16C000;
        s6++;

        particle_mgr_start(s1, s6, 1, 122, 0, 0, 0.216f);
        effect_target_get_pos(-1, &s6->x, 0);
        s6->y -= 23.0f;
        s6->e8 -= 30.0f;
        s6->fn104 = s3;

        s6 = (Obj130_09314 *)(s5 + 400);
        particle_mgr_start(s1, s6, 2, 16, 0, 0, 1.08f);
        effect_target_get_pos(-1, s5 + 608, 3);
        s6->y -= 0.1f;
        s6->e8 -= 30.0f;
        s6->fn104 = s3;
    }

    v0 = &g_screen_flash;
    v0->b82 = 255;
    v0->b81 = 255;
    v0->b80 = 255;
    v0->b83 = 128;
    v0->w88 = 121;
    v0->b98 = 72;
    v0->b87 = 0;
    v0->b86 = 0;
    v0->b85 = 0;
    v0->b84 = 0;
    v0->b99 = 0;
    effect_color_flash_start(v0, 16);

    s0 = g_screen_fades;
    effect_screen_fade_gray_start(s0, 32, 32, 1.0f, 0.5f);
    effect_screen_fade_gray_start(s0 + 0x40, 16, 220, 0.5f, 1.0f);
    effect_set_map_color_mod(1);
    effect_caster_face_target(0, 2, 12);
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    mana_beam_select_script();
    n = effect_task_alloc(shape_draw_work_reset_packet);
    n->group = 1;
    effect_task_enqueue(n);
    simple_particle_pool_init(s4 + 0x160000, 512);
    n = effect_task_alloc(mana_beam_main_task);
    n->group = 2;
    effect_task_enqueue(n);
    return 0;
}
