/* Effect 09245 (Heave, Pop Fly): the caster runs to the target, strikes it and throws it into the air. This scene
 * task drives the caster and starts the launch task, which turns the target upside down, spins it, lets it crash to
 * the ground with a screen shake and then deals the damage. A target that must not jump stays on the ground and only
 * takes the damage. */
struct Oef2Hdr;
#include "shared/battle/attack/heave_scene.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/api.h"

extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_caster_id;
extern u8 g_target_ids;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoChrs g_battle_chrs;
extern EgoShake g_screen_shake;
extern EgoIVec g_launch_part_rot;
extern EgoIVec g_hit_part_rot;
extern EgoChr g_caster_ego_chr;
extern EgoVec g_launch_part_vecs[2];
extern EgoVec g_hit_part_vecs[2];
extern EgoVec g_approach_target_pos;
extern EgoVec g_landing_part_vecs[2];
extern EgoStdMat g_launch_part_mat;
extern EgoStdMat g_hit_part_mat;
extern EgoStdMat g_landing_part_mat;
extern EgoNdPart g_launch_part;
extern EgoNdPart g_hit_part;
extern EgoSe g_hit_se;
extern HeaveLaunchWork g_launch_task;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

void MsSetChrShadow(s32, s32);
int MsCheckChrDisableJump(s32);

void heave_build_ground_omd(void *, EgoVec *, EgoIVec *);
void heave_launch_start(HeaveLaunchWork *, EgoChr *, EgoChrs *, EgoChr *);
void EgoShake_init(void *);
void EgoChr_start_motion_move_delayed_thunk(void *);

static __inline__ void call_clear_screen_offset(EgoShake *shake)
{
    EgoShake *m = shake;
    effect_clear_screen_offset(&m);
}

static __inline__ void call_chrs_init(EgoChrs *chrs, EgoNode *parent, s32 id, s32 flags)
{
    struct { EgoChrs *chrs; EgoNode *parent; s32 id; s32 flags; } m;
    m.parent = parent;
    m.id = id;
    m.flags = flags;
    m.chrs = chrs;
    EgoChrs_init(&m);
}

static __inline__ void call_shake_init(EgoShake *shake, EgoNode *parent)
{
    struct { EgoShake *shake; EgoNode *parent; } m;
    m.shake = shake;
    m.parent = parent;
    EgoShake_init(&m);
}

static __inline__ void call_chr_play_motion(EgoChr *chr, s32 motion)
{
    struct { EgoChr *chr; s32 motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion_thunk(&m);
}

typedef struct {
    EgoChr *chr;
    s32 done;
} EgoChrMotionCheck;

static __inline__ void call_chr_get_center_pos(EgoChr *chr, EgoFloat4 *out)
{
    EgoChrQuery m;
    m.chr = chr;
    m.out = out;
    EgoChr_get_center_pos_thunk(&m);
}

static __inline__ void call_chr_start_motion_move(EgoChr *chr, s32 motion, EgoFloat4 *pos, s32 flags)
{
    struct { EgoChr *chr; s32 motion; EgoFloat4 *pos; s32 flags; } m;
    m.chr = chr;
    m.motion = motion;
    m.pos = pos;
    m.flags = flags;
    EgoChr_start_motion_move_thunk(&m);
}

static __inline__ void call_chr_start_motion_move_delayed(EgoChr *chr, s32 motion, EgoFloat4 *pos, float dist, s32 frames)
{
    struct { EgoChr *chr; s32 motion; EgoFloat4 *pos; float dist; s32 frames; } m;
    m.motion = motion;
    m.chr = chr;
    m.pos = pos;
    m.dist = dist;
    m.frames = frames;
    EgoChr_start_motion_move_delayed_thunk(&m);
}

static __inline__ void call_chr_face_pos(EgoChr *chr, EgoFloat4 *pos)
{
    struct { EgoChr *chr; EgoFloat4 *pos; } m;
    m.chr = chr;
    m.pos = pos;
    EgoChr_face_pos_thunk(&m);
}

void heave_scene_task(EgoTaskCall *arg)
{
    HeaveScene *ctx = arg->context;
    EgoChrs *chrs = &g_battle_chrs;
    s32 i;

retry:
    switch (ctx->state) {
    case 0: {
        s32 count;

        call_chrs_init(chrs, &g_scene_root, g_caster_id, 0x10);
        count = chrs->count;
        for (i = 0; i < count; i++) {
            if (chrs->chrs[i].id == g_target_ids) {
                ctx->target = &chrs->chrs[i];
                break;
            }
        }
        {
            EgoStdMat *landingMat;
            EgoVec *landingPos;
            EgoVec *landingScale;

            ego_chr_init(&g_caster_ego_chr, &g_scene_root, g_caster_id, 0);
            landingMat = &g_landing_part_mat;
            landingPos = &g_landing_part_vecs[0];
            landingScale = &g_landing_part_vecs[1];

            ego_vec_init(landingPos, &g_scene_root);
            ego_chr_get_ground_pos(ctx->target, &landingPos->v);
            landingPos->v.w = 1.0f;

            ego_ivec_init(&ctx->rot, &g_scene_root);
            ego_chr_get_yaw16(&g_caster_ego_chr, &ctx->rot.v);

            ego_vec_init(landingScale, &g_scene_root);
            landingScale->v.x = 1.0f;
            landingScale->v.y = 1.0f;
            landingScale->v.z = 1.0f;
            landingScale->v.w = 1.4f;

            ego_std_mat_init(landingMat, &g_scene_root, &g_root_mat, landingPos, &ctx->rot, landingScale);
            landingMat->order = 1;
            heave_build_ground_omd(ctx->sub70, landingPos, &ctx->rot);

            call_shake_init(&g_screen_shake, &g_effect_root);
            ctx->state = 10;
        }
        break;
    }

    case 10: {
        EgoChr *caster = &g_caster_ego_chr;
        EgoVec *approachPos = &g_approach_target_pos;
        ego_vec_init(approachPos, &g_scene_root);
        ego_chr_get_btl_pos(ctx->target, &approachPos->v);
        approachPos->v.y -= 0.1f;
        call_chr_face_pos(caster, &approachPos->v);
        ctx->state++;
        break;
    }

    case 11: {
        EgoVec *approachPos = &g_approach_target_pos;
        call_chr_start_motion_move_delayed(&g_caster_ego_chr, 186, &approachPos->v, 44.0f, 11);
        ctx->state = 50;
        break;
    }

    case 50: {
        EgoChrMotionCheck check;
        check.chr = &g_caster_ego_chr;
        EgoChr_check_motion_thunk(&check);
        if (check.done == 0) {
            break;
        }
        call_chr_play_motion(&g_caster_ego_chr, 187);
        ctx->timer = 0;
        ctx->state++;
    }
        /* fallthrough */

    case 51:
        if (ctx->timer < 2) {
            break;
        }
        {
            EgoIVec *hitRot = &g_hit_part_rot;
            EgoStdMat *hitMat = &g_hit_part_mat;
            EgoVec *hitPos = &g_hit_part_vecs[1];
            EgoNdPart *hitPart = &g_hit_part;
            EgoChr *caster = &g_caster_ego_chr;
            EgoVec *hitScale;
            EgoSe *hitSe;

            ego_ivec_init(hitRot, &g_scene_root);
            ego_chr_get_yaw16(caster, &hitRot->v);

            hitScale = &g_hit_part_vecs[0];
            ego_vec_init(hitPos, &g_scene_root);
            call_chr_get_center_pos(ctx->target, &hitPos->v);
            hitPos->v.w = 1.0f;

            ego_vec_init(hitScale, &g_scene_root);
            hitScale->v.x = 1.0f;
            hitScale->v.y = 1.0f;
            hitScale->v.z = 1.0f;
            hitScale->v.w = 2.2f;

            ego_std_mat_init(hitMat, &g_scene_root, &g_root_mat, hitPos, hitRot, hitScale);
            hitMat->order = 1;
            ego_part_init(hitPart, &g_effect_root, hitMat, g_particle_cfg, &g_particle_heap_mgr, 1);

            hitSe = &g_hit_se;
            ego_se_init(hitSe, &g_scene_root, &g_root_mat, hitPos, g_effect_oef2, 0);
            ego_se_start(hitSe, 0);

            call_chr_play_motion(ctx->target, 56);
            ctx->state = 20;
        }
        break;

    case 20:
        ctx->state = 21;
        break;

    case 21:
        if (ctx->timer < 17) {
            break;
        }
        {
            EgoVec *launchPos = &g_launch_part_vecs[0];
            EgoVec *launchScale = &g_launch_part_vecs[1];
            EgoStdMat *launchMat = &g_launch_part_mat;
            EgoNdPart *launchPart = &g_launch_part;
            EgoIVec *launchRot = &g_launch_part_rot;
            EgoChr *caster = &g_caster_ego_chr;

            if (MsCheckChrDisableJump(ctx->target->id) == 0) {
                ego_vec_init(launchPos, &g_scene_root);
                ego_chr_get_ground_pos(ctx->target, &launchPos->v);
                launchPos->v.w = 1.0f;
                launchPos->v.y -= 0.1f;

                ego_ivec_init(launchRot, &g_scene_root);
                ego_chr_get_yaw16(caster, &launchRot->v);

                ego_vec_init(launchScale, &g_scene_root);
                launchScale->v.x = 1.0f;
                launchScale->v.y = 1.0f;
                launchScale->v.z = 1.0f;
                launchScale->v.w = 3.0f;

                ego_std_mat_init(launchMat, &g_scene_root, &g_root_mat, launchPos, launchRot, launchScale);
                launchMat->order = 1;
                ego_part_init(launchPart, &g_effect_root, launchMat, g_particle_cfg, &g_particle_heap_mgr, 2);
                ego_shake_start(&g_screen_shake, 0.0f, 1.0f, 0.3f, 10.0f, 10.0f, 0);
                heave_launch_start(&g_launch_task, ctx->target, chrs, caster);
                MsSetChrShadow(g_target_ids, 0);
            } else {
                MsSetDamage(g_caster_id, -5, 0);
                ego_node_detach(&g_screen_shake.node);
                call_clear_screen_offset(&g_screen_shake);
            }
            ctx->state++;
        }
        break;

    case 22: {
        EgoChrMotionCheck check;
        check.chr = &g_caster_ego_chr;
        EgoChr_check_motion_thunk(&check);
        if (check.done != 0) {
            ctx->state = 30;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 30: {
        EgoFloat4 vec;
        ego_chr_get_btl_pos(&g_caster_ego_chr, &vec);
        call_chr_start_motion_move(&g_caster_ego_chr, 188, &vec, 0);
        ctx->state++;
        break;
    }

    case 31: {
        EgoChrMotionCheck check;
        check.chr = &g_caster_ego_chr;
        EgoChr_check_motion_thunk(&check);
        if (check.done != 0) {
            call_chr_play_motion(&g_caster_ego_chr, 189);
            ctx->state++;
        }
        break;
    }

    case 32: {
        EgoChrMotionCheck check;
        check.chr = &g_caster_ego_chr;
        EgoChr_check_motion_thunk(&check);
        if (check.done != 0) {
            ctx->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 10000:
        ego_chr_detach(&g_caster_ego_chr);
        ego_chr_restore(&g_caster_ego_chr);
        ego_task_unlink(arg->task);
        break;
    }

    ctx->timer++;
}
