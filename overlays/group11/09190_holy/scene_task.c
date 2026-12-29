/* Effect 09190 (Holy, Blessed Gem): task that drives the scene. It dims the map, fades out all characters who are not
 * targets and plays three particle parts; with the third the map turns black. Then it starts eight bolts one by one,
 * which come down from high above the target (bolt.c, the eighth hit applies the damage). At the end the
 * hidden characters and the map light return. */
#include "shared/battle/resident_api.h"
#include "bolt_resources.h"
#include "scene.h"

typedef struct {
    EgoTask task;
    unsigned int state;
    u8 pad1C[0xC];
    int boltDelay;
    int frame;
    int boltIndex;
    u16 hidden[32];
    u16 hiddenCount;
} HolyScene;

extern struct Oef2Hdr *g_effect_oef2;
extern HolyTargets g_target_group;
extern ModelLight g_bg_light;
extern EgoVec g_intro_part_scale;
extern EgoVec g_blackout_part_scale;
extern EgoStdMat g_intro_part_mat;
extern EgoStdMat g_blackout_part_mat;
extern EgoNdPart g_blackout_part;
extern EgoNdPart g_intro_part;
extern EgoNdPart g_intro_world_part;
extern EgoSe g_intro_sound;
extern EgoSe g_bolts_sound;
extern HolyBolt g_bolt_tasks[8];

extern int MsGetChrModelID(int);
extern int MsSetChrTransparent(int, float, int);
extern int MsSetChrShadow(int, int);
extern void ego_effect_start_task(void *);
extern void EgoOfsVec_init(void *);

static __inline__ void call_tgts_init_link_list(HolyTargets *group, EgoNode *parent, int sourceId, int context, u8 flags)
{
    HolyTargetsInit m;
    m.group = group;
    m.parent = parent;
    m.sourceId = sourceId;
    m.context = context;
    m.flags = flags;
    EgoTgts_init_link_list(&m);
}

static __inline__ void call_ofs_vec_init(EgoOfsVec *vec, EgoNode *parent, EgoVec *source)
{
    struct { EgoOfsVec *vec; EgoNode *parent; EgoVec *source; } m;
    m.vec = vec;
    m.parent = parent;
    m.source = source;
    EgoOfsVec_init(&m);
}

static inline void hide_bystander(HolyScene *st, HolyTargets *node, u8 *p)
{
    int j;

    for (j = 0; j < node->count; j++) {
        if (node->slots[j].character.id == *p) {
            return;
        }
    }
    MsSetChrTransparent(*p, 0.0f, 10);
    st->hidden[st->hiddenCount] = *p;
    st->hiddenCount++;
}

void holy_scene_task(EgoTaskCall *task)
{
    HolyScene *st = task->context;

retry:
    switch (st->state) {
    case 0:
        call_tgts_init_link_list(&g_target_group, &g_scene_root, g_effect_id, 0, 1);

        ego_vec_init(&g_target_pos, &g_scene_root);
        ego_chr_get_optpos17(&g_target_group.slots[0].character, &g_target_pos.v);
        g_target_pos.v.w = 1.0f;

        ego_se_init(&g_intro_sound, &g_scene_root, &g_root_mat, &g_target_pos, g_effect_oef2, 0);
        ego_se_start(&g_intro_sound, 0);

        ego_bg_val_init(&g_bg_light, &g_effect_root);

        st->state = 10;
        /* fallthrough */
    case 10:
        {
            HolyTargets *node = &g_target_group;
            int count;
            u8 *p;
            int i;

            g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] =
                g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 0.5f;
            ego_bg_val_start_fade(&g_bg_light, 0, 0.05f);

            st->hiddenCount = 0;
            p = MsGetBattleList(16, &count);
            for (i = 0; i < count; i++, p++) {
                hide_bystander(st, node, p);
            }
            st->state = 20;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
    case 20:
        st->frame = 0;
        st->state = 21;
        break;
    case 21:
        if (st->frame >= 15) {
            EgoVec *introScale = &g_intro_part_scale;
            EgoNode *sceneRoot = &g_scene_root;
            EgoStdMat *introMat = &g_intro_part_mat;
            EgoNdPart *introPart = &g_intro_part;

            ego_vec_init(introScale, sceneRoot);
            introScale->v.x = 1.0f;
            introScale->v.y = 1.0f;
            introScale->v.z = 1.0f;
            introScale->v.w = 0.7f;

            ego_std_mat_init(introMat, sceneRoot, &g_root_mat, introScale + 2, &g_root_rot, introScale);
            ego_part_init(introPart, &g_effect_root, introMat, g_particle_cfg, &g_particle_heap_mgr, 1);

            st->state = 40;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 40:
        st->frame = 0;
        st->state = 41;
        break;
    case 41:
        if (st->frame >= 30) {
            ego_part_init(&g_intro_world_part, &g_effect_root, &g_root_mat, g_particle_cfg, &g_particle_heap_mgr, 3);

            st->frame = 0;
            st->state++;
        }
        break;
    case 42:
        if (st->frame >= 5) {
            int m;

            g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] =
                g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 0.0f;
            ego_bg_val_start_fade(&g_bg_light, 0, 1.0f);

            {
                EgoVec *blackoutScale = &g_blackout_part_scale;
                EgoStdMat *blackoutMat = &g_blackout_part_mat;
                EgoNdPart *blackoutPart = &g_blackout_part;
                int c;

                ego_vec_init(blackoutScale, &g_scene_root);

                c = g_target_ids;
                blackoutScale->v.x = 1.0f;
                blackoutScale->v.y = 1.0f;
                blackoutScale->v.z = 1.0f;
                m = MsGetChrModelID(c);
                switch (m) {
                case 4232:
                case 4233:
                case 4236:
                    blackoutScale->v.w = 4.0f;
                    break;
                default:
                    {
                        float one = 1.0f;
                        blackoutScale->v.w = one;
                    }
                    break;
                }

                ego_std_mat_init(blackoutMat, &g_scene_root, &g_root_mat, &g_target_pos, &g_root_rot, blackoutScale);
                ego_part_init(blackoutPart, &g_effect_root, blackoutMat, g_particle_cfg, &g_particle_heap_mgr, 0);
            }

            MsSetChrShadow(g_target_ids, 0);
            st->frame = 0;
            st->state++;
        }
        break;
    case 43:
        if (st->frame >= 50) {
            st->state = 30;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 30:
        call_ofs_vec_init(&g_bolt_origin_pos, &g_scene_root, &g_target_pos);
        g_bolt_origin_pos.offset[1] = -300.0f;

        ego_se_init(&g_bolts_sound, &g_scene_root, &g_root_mat, &g_target_pos, g_effect_oef2, 1);
        ego_se_start(&g_bolts_sound, 0);

        st->boltDelay = 0;
        st->boltIndex = 0;
        st->state++;
        break;
    case 31:
        {
            int t = st->boltDelay;
            int prev = t;
            t = t - 1;
            st->boltDelay = t;
            if (prev != 0) {
                break;
            }
        }
        ego_effect_start_task(&g_bolt_tasks[st->boltIndex]);
        if (++st->boltIndex >= 8) {
            st->state = 50;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        st->boltDelay = (MsRnd() & 3) + 2;
        break;
    case 50:
        st->frame = 0;
        st->state = 51;
        break;
    case 51:
        if (st->frame >= 25) {
            int i;
            for (i = 0; i < st->hiddenCount; i++) {
                MsSetChrVisible(st->hidden[i], 1);
                MsSetChrTransparent(st->hidden[i], 1.0f, 15);
            }
            st->state++;
            st->frame = 0;
        }
        break;
    case 52:
        if (st->frame >= 15) {
            g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] =
                g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 1.0f;
            ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.05f, 1.0f);

            st->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        ego_task_unlink(task->task);
        break;
    }

    st->frame++;
}
