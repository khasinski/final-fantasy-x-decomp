/* Effect 09433: event scene of one actor that the event script has placed. This main task halves the light of the
 * battle map and starts one motion of the actor. 30 frames later a particle effect starts just above the actor's
 * place on the ground, and 150 frames after that sprites begin to appear around one of its bones. Then the light
 * comes back, the sprites stop, and the scene ends with the motion. No command record names this effect. */
#include "shared/ego/objects.h"
#include "attachment.h"
#include "shared/battle/resident_api.h"

/* Scene in which the fiend appears. */
typedef struct SpawnScene {
    EgoTask task;
    u32 phase;                  /* 0x18 */
    u8 pad1C[0x0C];
    int timer;                  /* 0x28 */
} SpawnScene;

extern struct Oef2Hdr *g_effect_oef2;
extern EgoIVec g_root_rot;           /* default rotation */
extern EgoStdMat g_root_mat;         /* world */
extern EgoNode g_scene_root;           /* parent of the transforms */
extern EgoNode g_effect_root;           /* parent of the drawn objects */
extern EgoAncBld g_anchored_billboards;
extern EgoChr g_spherimorph_ego_chr;
extern EgoVec g_spawn_part_pos_scale[2];        /* position and scale */
extern EgoStdMat g_spawn_part_mat;
extern EgoNdPart g_spawn_part;
extern ModelLight g_bg_light;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void EgoChr_play_motion(void *);
extern void EgoAncBld_init_source(void *);
extern void EgoChr_check_motion(void *);

static __inline__ void ego_chr_play_motion(EgoChr *chr, int motion)
{
    struct { EgoChr *chr; int motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion(&m);
}

static __inline__ int ego_chr_check_motion(EgoChr *chr)
{
    struct { EgoChr *chr; int result; } m;
    m.chr = chr;
    EgoChr_check_motion(&m);
    return m.result;
}

static __inline__ void ego_anc_bld_init_source(EgoAncBld *billboards, EgoNode *parent, SpriteParticle *storage,
                                               u16 capacity, u16 stride, EgoChr *source)
{
    EgoAncBldInit m;
    m.object = billboards;
    m.parent = parent;
    m.storage = storage;
    m.capacity = capacity;
    m.stride = stride;
    m.source = source;
    EgoAncBld_init_source(&m);
}

void spherimorph_spawn_scene_task(EgoTaskCall *call)
{
    SpawnScene *scene = call->context;

top:
    switch (scene->phase) {
    case 0:
        {
            EgoChr *chr = &g_spherimorph_ego_chr;
            ego_bg_val_init(&g_bg_light, &g_effect_root);
            ego_chr_init(chr, &g_scene_root, 20, 1);
        }
        scene->phase = 10;
        goto top; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 10:
        {
            EgoChr *chr = &g_spherimorph_ego_chr;
            g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 0.5f;
            g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = 0.5f;
            ego_bg_val_start_fade(&g_bg_light, 0, 0.01f);
            ego_chr_play_motion(chr, 0x10791000);
        }
        scene->phase++;
        scene->timer = 0;
        break;

    case 11:
        if (scene->timer < 30) {
            break;
        }
        {
            EgoVec *position = &g_spawn_part_pos_scale[0];
            EgoVec *scale = &g_spawn_part_pos_scale[1];
            EgoStdMat *transform = &g_spawn_part_mat;
            EgoNdPart *part = &g_spawn_part;
            ego_vec_init(position, &g_scene_root);
            ego_chr_get_ground_pos(&g_spherimorph_ego_chr, &position->v);
            position->v.y -= 5.0f;
            position->v.w = 1.0f;

            ego_vec_init(scale, &g_scene_root);
            scale->v.z = scale->v.y = scale->v.x = 1.0f;
            scale->v.w = 0.5f;
            ego_std_mat_init(transform, &g_scene_root, &g_root_mat, position, &g_root_rot, scale);
            ego_part_init(part, &g_effect_root, transform, g_particle_cfg, &g_particle_heap_mgr, 0);
        }
        scene->phase = 20;
        scene->timer = 0;
        goto top; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 20:
        if (scene->timer < 150) {
            break;
        }
        {
            EgoAncBld *billboards = &g_anchored_billboards;
            EgoChr *chr = &g_spherimorph_ego_chr;
            ego_anc_bld_init_source(billboards, &g_effect_root, 0, 0, 0, chr);
            billboards->anims[0] = op_oef2_a_get(g_effect_oef2, 9, 0);
            billboards->anims[1] = op_oef2_a_get(g_effect_oef2, 9, 0);
        }
        scene->phase++;
        scene->timer = 0;
        break;

    case 21:
        if (scene->timer < 90) {
            break;
        }
        g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 1.0f;
        g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = 1.0f;
        ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.01f, 1.0f);
        g_anchored_billboards.finished = 1;
        scene->phase++;
        break;

    case 22:
        if (ego_chr_check_motion(&g_spherimorph_ego_chr) != 0) {
            scene->phase = 10000;
        }
        break;

    case 10000:
        ego_chr_restore(&g_spherimorph_ego_chr);
        ego_task_unlink(call->task);
        break;
    }

    scene->timer++;
}
