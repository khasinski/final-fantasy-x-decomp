#include "shared/battle/attack/heave_scene.h"
#include "shared/ego/api.h"

extern EgoVec g_root_pos;
extern EgoVec g_ego_unit_scale;
extern EgoStdMat g_root_mat;
extern EgoNode g_effect_root;
extern u8 g_chr_draw[];
extern HeaveTaskTagSlot g_task_tag;
extern EgoIVec g_launch_rots[3];
extern EgoVec g_launch_vecs[3];
extern EgoStdMat g_launch_mats[];

float MsGetChrHeight(s32);
float MsGetChrBtlPosHeight(s32);
void heave_launch_task(EgoTaskCall *);

static __inline__ void ego_chr_play_motion_loop(EgoChr *chr, int motion)
{
    struct { EgoChr *chr; int motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion_loop_thunk(&m);
}

static __inline__ void ego_chr_draw_init(void *draw, EgoNode *parent, EgoChrs *group, int situation)
{
    struct { void *draw; EgoNode *parent; EgoChrs *group; int situation; } m;
    m.draw = draw;
    m.parent = parent;
    m.group = group;
    m.situation = situation;
    EgoChrDraw_init(&m);
}

void heave_launch_start(HeaveLaunchWork *work, EgoChr *target, EgoChrs *targets, EgoChr *caster)
{
    s32 i;

    ego_task_init(&work->task, heave_launch_task, work);
    ego_task_push_back(&g_task_tag.tag, &work->task);

    work->caster = caster;
    work->target = target;
    work->targets = targets;

    ego_chr_play_motion_loop(target, 0x10);

    for (i = 0; i < targets->count; i++) {
        ego_chr_set_draw_situation(&targets->chrs[i], 0xFF);
    }

    ego_chr_draw_init(g_chr_draw, &g_effect_root, targets, 0xFF);
    ego_vec_init(&g_launch_vecs[1], &g_task_tag.sceneRoot);
    ego_chr_get_pos(target, &g_launch_vecs[1].v);
    g_launch_vecs[1].v.w = 1.0f;

    ego_ivec_init(&g_launch_rots[1], &g_task_tag.sceneRoot);
    ego_chr_get_yaw16(target, &g_launch_rots[1].v);
    ego_vec_init(&g_launch_vecs[2], &g_task_tag.sceneRoot);
    ego_chr_get_scale(target, &g_launch_vecs[2].v);
    ego_std_mat_init(&g_launch_mats[2], &g_task_tag.sceneRoot, &g_root_mat,
                     &g_launch_vecs[1], &g_launch_rots[1], &g_launch_vecs[2]);

    ego_ivec_init(&g_launch_rots[2], &g_task_tag.sceneRoot);
    g_launch_rots[2].v.x = 0;
    g_launch_rots[2].v.y = 0;
    g_launch_rots[2].v.z = 0;

    ego_std_mat_init(&g_launch_mats[1], &g_task_tag.sceneRoot, &g_launch_mats[2],
                     &g_root_pos, &g_launch_rots[2], &g_ego_unit_scale);
    g_launch_mats[1].order = 4;

    ego_chr_set_org_mtx(target, &g_launch_mats[1]);

    work->impactY = work->groundY = g_launch_vecs[1].v.y;
    work->impactY -= MsGetChrBtlPosHeight(target->id);
    work->impactY += -MsGetChrHeight(target->id) * 0.2f;
    work->turnLeft = 1.0f;
    work->turnStep = 0.05f;
    work->speed = 25.0f;
    work->state = 0;
    g_launch_vecs[1].v.y -= 25.0f;
}
