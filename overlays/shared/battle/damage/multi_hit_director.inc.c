/* Director of an overdrive with several hits. The including file defines
 *   DIRECTOR_TASK, STRIKE_TYPE, START_STRIKE   the function, the type of a slot, the start of one hit
 *   LIGHT_LEVEL, HIT_INTERVAL, END_FRAMES      light of the map, frames between two hits and after the last one
 * and, if needed:
 *   LAST_HIT_MOTION                            starts the motion of the caster after the last hit
 *   WAIT_FOR_MOTION                            the director ends together with this motion
 * Without LIGHT_LEVEL the light stays as it is; then there is no frame counter and no END_FRAMES either. */
#include "multi_hit.h"
#include "shared/battle/resident_api.h"

enum { STRIKE_FREE = 255 };     /* state of a slot */

typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18 */
    float shares[8];            /* 0x1C; part of the remaining hits that belongs to each target */
    int delay;                  /* 0x3C; frames until the next hit */
#ifdef LIGHT_LEVEL
    int frame;
#endif
    int hitsLeft;               /* of all targets */
    int targetHitsLeft[8];
    STRIKE_TYPE slots[6];       /* 0x70 */
} DirectorWork;

extern EgoTgts g_target_group;
extern ModelLight g_bg_light;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern int g_effect_id;
extern int g_caster_id;

extern void START_STRIKE(STRIKE_TYPE *, EgoChr *, float);

void DIRECTOR_TASK(EgoTaskCall *call)
{
    DirectorWork *work = call->context;
    EgoTgts *targets = &g_target_group;
#ifdef LIGHT_LEVEL
    ModelLight *light = &g_bg_light;
#endif
    int i;
    int dummy;                  /* also the number of the chosen target */

    switch (work->state) {
    case 0:
        ego_tgts_init(targets, &g_scene_root, g_effect_id, 0, 1);
#ifdef LIGHT_LEVEL
        ego_bg_val_init(light, &g_effect_root);
        SET_LIGHT_LEVEL(light, LIGHT_LEVEL);
        ego_bg_val_start_fade(light, 0, 0.1f);
#endif
        work->state = 10;
        /* fallthrough */
    case 10:
        work->hitsLeft = 0;
        for (i = 0; i < targets->count; i++) {
            EgoChr *target = &targets->chrs[i];
            int n = MsGetDamageInfo(g_caster_id, target->id, &dummy, &dummy, &dummy);
            work->targetHitsLeft[i] = n;
            work->hitsLeft += n;
        }
        {
            float total = (float)work->hitsLeft;
            for (i = 0; i < targets->count; i++) {
                work->shares[i] = (float)work->targetHitsLeft[i] / total;
            }
        }
        for (i = 0; i < 6; i++) {
            STRIKE_TYPE *slot = &work->slots[i];
            slot->state = STRIKE_FREE;
        }
        work->delay = 0;
        work->state++;
        /* fallthrough */
    case 11:
        if (work->delay-- > 0) {
            break;
        }
        i = work->hitsLeft % 5;
        if (work->slots[i].state != STRIKE_FREE) {
            break;
        }
        {
            float r = frnd() - 0.99f;
            for (dummy = 0; dummy < targets->count - 1; dummy++) {
                if (r < work->shares[dummy]) break; /* braces here change the registers of the loop */
                r -= work->shares[dummy];
            }
            START_STRIKE(&work->slots[i], &targets->chrs[dummy], (frnd() - 0.99f) * 0.4f + 0.8f);
            work->hitsLeft--;
            if (work->hitsLeft == 0) {
#ifdef LAST_HIT_MOTION
                LAST_HIT_MOTION;
#endif
#ifdef LIGHT_LEVEL
                work->frame = 0;
                work->state++;
#else
                work->state = 10000;
#endif
                break;
            }
            work->targetHitsLeft[dummy]--;
            work->delay = HIT_INTERVAL;
            for (i = 0; i < targets->count; i++) {
                work->shares[i] = (float)work->targetHitsLeft[i] / (float)work->hitsLeft;
            }
        }
        break;
#ifdef LIGHT_LEVEL
    case 12:
        if (work->frame < END_FRAMES) {
            break;
        }
        SET_LIGHT_LEVEL(light, 1.0f);
        ego_bg_val_start_fade_with_threshold(light, 0, 0.05f, 1.0f);
        work->state = 10000;
        break;
#endif
    case 10000:
#ifdef WAIT_FOR_MOTION
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            MsEffectEndMotion(g_caster_id, 0);
            ego_task_unlink(call->task);
        }
#else
        ego_task_unlink(call->task);
#endif
        break;
    }
#ifdef LIGHT_LEVEL
    work->frame++;
#endif
}
