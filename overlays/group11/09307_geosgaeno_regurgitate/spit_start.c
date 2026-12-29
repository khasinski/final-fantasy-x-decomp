#include "common.h"
#include "shared/ego/character/tgts.h"

typedef struct {
    EgoTask task;
    s32 state;
} RegurgitateSpitState;

extern EgoChr *g_swallowed_ego_chr;
extern s32 g_effect_id;
extern s32 g_caster_id;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoTgts g_target_group;

unsigned char MsGetChrEffectVariable(s32);
void ego_regurgitate_spit_task(EgoTaskCall *);

void ego_regurgitate_spit_start(RegurgitateSpitState *st)
{
    EgoTgts *tbl = &g_target_group;
    s32 key;
    s32 n;
    s32 i;

    ego_task_init(&st->task, ego_regurgitate_spit_task, st);
    ego_task_push_back(&g_task_tag, &st->task);
    ego_tgts_init(tbl, &g_scene_root, g_effect_id, 0, 1);

    key = MsGetChrEffectVariable(g_caster_id);
    n = tbl->count;
    for (i = 0; i < n; i++) {
        if (tbl->chrs[i].id == key) {
            g_swallowed_ego_chr = &tbl->chrs[i];
            break;
        }
    }
    st->state = 0;
}
