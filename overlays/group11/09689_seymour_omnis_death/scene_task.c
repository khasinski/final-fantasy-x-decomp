/* Effect 09689 (Death): the scene task of a monster's death, run every tick by the Ego task queue. The monster is
 * five characters: the first plays its last motions while particle bursts go off at it; the other four shake, throw
 * out sprites, sink together and fade away. The scene opens with a white flash and a sound, and ends with a blast
 * particle and a fade-out of the screen. */
#include "death_work.h"

#include "shared/battle/resident_api.h"
#include "scene_state.h"

extern s32 Ch_EffectGetEffectLevel(void *);
extern void Ch_EffectSetEffectLevel(void *, s32);
extern void ego_death_boss_motion_start(DeathMotion *, EgoChr *);
extern void ego_death_burst_spawner_start(DeathBurstSpawner *, EgoChr *);
extern void ego_death_cluster_start(DeathCluster *, EgoChr *);
extern void EgoFlash_init(void *);
extern void EgoFlash_start_fade_and_detach(void *);
extern void Sg_FadeOutW(s32);

static __inline__ void ego_flash_init(DeathFlash *flash, EgoNode *parent)
{
    struct { DeathFlash *flash; EgoNode *parent; } m;
    m.flash = flash;
    m.parent = parent;
    EgoFlash_init(&m);
}

static __inline__ void ego_flash_start_fade_and_detach(DeathFlash *flash, float rate, int detach)
{
    struct { DeathFlash *obj; float rate; int detach; } m;
    m.obj = flash;
    m.rate = rate;
    m.detach = detach;
    EgoFlash_start_fade_and_detach(&m);
}

void ego_death_scene_task(EgoTaskCall *call) {
    DeathScene *s = call->context;

retry:
    switch (s->state) {
        case 0: {
            EgoFloat4 matrix[4];
            EgoFloat4 offset;

            ego_chr_init(&s->characters[0], &g_scene_root, 0x14, 0);
            ego_chr_init(&s->characters[1], &g_scene_root, 0x15, 0);
            ego_chr_init(&s->characters[2], &g_scene_root, 0x16, 0);
            ego_chr_init(&s->characters[3], &g_scene_root, 0x17, 0);
            ego_chr_init(&s->characters[4], &g_scene_root, 0x18, 0);

            s->characters[0].endMotion = 1;
            Ch_EffectSetEffectLevel(s->characters[0].chr, Ch_EffectGetEffectLevel(s->characters[0].chr) & ~0x30);
            ego_death_boss_motion_start(&s->motion, &s->characters[0]);
            ego_death_burst_spawner_start(&s->spawner, &s->characters[0]);
            ego_death_cluster_start(&s->cluster, &s->characters[1]);

            ego_flash_init(&s->flash, &g_effect_root);
            s->flash.color.x = s->flash.color.y = s->flash.color.z = 255.0f;
            s->flash.color.w = 128.0f;
            s->flash.targetColor.x = s->flash.targetColor.y = s->flash.targetColor.z = 0.0f;
            s->flash.targetColor.w = 128.0f;
            ego_flash_start_fade_and_detach(&s->flash, 0.025f, 1);

            ego_vec_init(&s->blastPosition, &g_scene_root);
            offset.x = 0.0f;
            offset.y = 0.0f;
            offset.z = -1000.0f;
            offset.w = 1.0f;
            ego_chr_get_root_mtx(&s->characters[0], matrix);
            sceVu0ApplyMatrix(&s->blastPosition.v, matrix, &offset);

            ego_se_init(&s->sound, &g_scene_root, &g_root_mat, &s->blastPosition, g_effect_oef2, 0);
            ego_se_start(&s->sound, 0);

            s->timer = 30;
            s->state = 20;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        case 20:
            if (s->timer <= 0) {
                s->timer = 130;
                s->state = 10;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        case 10:
            if (s->timer <= 0) {
                ego_vec_init(&s->blastScale, &g_scene_root);
                s->blastScale.v.x = 1.0f;
                s->blastScale.v.y = 1.0f;
                s->blastScale.v.z = 1.0f;
                s->blastScale.v.w = 0.3f;
                ego_std_mat_init(&s->blastTransform, &g_scene_root, &g_root_mat, &s->blastPosition, &g_root_rot, &s->blastScale);
                ego_part_init(&s->blast, &g_effect_root, &s->blastTransform, g_particle_cfg, &g_particle_heap_mgr, 0);

                s->spawner.state = 10000;
                s->motion.state = 10000;
                s->timer = 220;
                s->state++;
            }
            break;
        case 11:
            if (s->timer == 0) {
                Sg_FadeOutW(90);
                Ch_EffectSetEffectLevel(s->characters[0].chr, 0);
                s->timer = 60;
                s->state++;
            }
            break;
        case 12:
            if (s->timer == 0) {
                if ((s->blast.flags & 4) == 0) {
                    ego_part_free(&s->blast);
                    ego_part_stop(&s->blast);
                }
                s->state = 10000;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        case 10000:
            ego_chr_set_transparent(&s->characters[0], 1.0f, 0);
            ego_chr_detach(&s->characters[0]);
            ego_chr_restore(&s->characters[0]);
            ego_task_unlink(call->task);
            break;
    }
    s->timer--;
}
