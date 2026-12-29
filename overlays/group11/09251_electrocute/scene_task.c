/* Effect 09251 (Electrocute): the caster moves up to the target and shocks it. The scene task attaches particles to
 * two bones of the caster, darkens the scene, plays the particles at the target and deals the damage to all targets.
 * After that it restores the light, moves the caster back to its battle position and ends itself. */
#include "scene.h"
#include "shared/ego/math/transform_copy.h"
#include "shared/battle/resident_api.h"

extern void EgoTgts_init(void *);

extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_effect_id;
extern s32 g_caster_id;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern ModelLight g_bg_light;
extern EgoSe g_scene_ses[2];
extern EgoTgts g_target_group;
extern EgoIVec g_caster_bone_rots[3];
extern EgoChrAng g_caster_ang;
extern EgoChrPos2 g_target_pos;
extern EgoChr g_caster_ego_chr;
extern EgoVec g_hit_part_scale;
extern EgoVec g_caster_bone_vecs[3];
extern EgoVec g_caster_bone_offset_vecs[3];
extern EgoStdMat g_hit_part_mat;
extern EgoStdMat g_caster_bone_offset_mats[2];
extern EgoStdMat g_caster_bone_fixed_mats[2];
extern EgoBoneMat g_caster_bone_mats[2];
extern EgoNdPart g_hit_part;
extern EgoNdPart g_caster_bone_parts[4];
extern EgoNdPart g_caster_bone_offset_parts[2];
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern Chr *MsGetChrHandle(int);
extern int MsEffectCheckMotion(int);
extern void MsEffectEndMotion(int, int);
extern void MsSetMove(int id, int mode, int target, float speed, int frames, int d0, int d1,
                      float offset, float scale, float z, float accel);

static __inline__ void ego_tgts_init(EgoTgts *targets, EgoNode *parent, int sourceId, int context, u8 flags)
{
    EgoTgtsInit m;
    m.group = targets;
    m.parent = parent;
    m.sourceId = sourceId;
    m.context = context;
    m.flags = flags;
    EgoTgts_init(&m);
}

static __inline__ void ego_chr_pos2_init(EgoChrPos2 *position, EgoNode *parent, EgoChr *chr)
{
    EgoChrPos2Init m;
    m.obj = position;
    m.parent = parent;
    m.chr = chr;
    EgoChrPos2_init(&m);
}

/* Matrix that keeps the present state of `source`. */
static __inline__ void ego_fix_mat_init(EgoStdMat *mat, EgoNode *parent, EgoStdMat *source)
{
    TransformCopy m;
    m.target = mat;
    m.parent = parent;
    m.source = source;
    EgoFixMat_init(&m);
}

void electrocute_scene_task(EgoTaskCall *call)
{
    ElectrocuteTask *task = call->context;
    /* The second of the two offset particles of state 22 */
    EgoBoneMat *offsetJoint = &g_caster_bone_mats[1];
    EgoNdPart *offsetPart = &g_caster_bone_offset_parts[1];
    EgoIVec *offsetRotation = &g_caster_bone_rots[2];
    EgoVec *offsetPosition = &g_caster_bone_offset_vecs[1];
    EgoStdMat *offsetTransform = &g_caster_bone_offset_mats[1];

retry:
    switch (task->state) {
    case 0: {
        EgoTgts *targets = &g_target_group;
        EgoChrPos2 *position = &g_target_pos;

        ego_tgts_init(targets, &g_scene_root, g_effect_id, 0, 1);
        ego_chr_init(&g_caster_ego_chr, &g_scene_root, g_caster_id, 0);
        ego_chr_pos2_init(position, &g_scene_root, &targets->slots[0].character);
        position->mode = 3;
        position->offY = 0.0f;
        ego_bg_val_init(&g_bg_light, &g_effect_root);
        ego_se_init(&g_scene_ses[0], &g_scene_root, &g_root_mat, &position->base, g_effect_oef2, 0);
        ego_se_init(&g_scene_ses[1], &g_scene_root, &g_root_mat, &position->base, g_effect_oef2, 1);
        ego_se_start(&g_scene_ses[1], 0);
        task->state = 10;
        break;
    }

    case 10: {
        EgoTgts *targets = &g_target_group;
        s32 frames = MsEffectSetMotion(g_caster_id, 0xB2);

        MsSetMove(g_caster_id, 2, targets->slots[0].character.id, 0.0f, frames, 0, 0, 10.0f, 1.0f, 0.0f, 0.0f);
        task->state++;
        break;
    }

    case 11:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            task->state = 20;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 20: {
        EgoBoneMat *firstJoint = &g_caster_bone_mats[0];
        EgoBoneMat *secondJoint = &g_caster_bone_mats[1];
        EgoVec *scale = &g_caster_bone_vecs[0];
        EgoIVec *rotation = &g_caster_bone_rots[0];
        EgoVec *firstOffset = &g_caster_bone_vecs[1];
        EgoVec *secondOffset = &g_caster_bone_vecs[2];

        ego_se_start(&g_scene_ses[0], 0);
        ego_ivec_init(rotation, &g_scene_root);
        rotation->v.x = 0;
        rotation->v.y = -0x4000;
        rotation->v.z = 0;
        ego_vec_init(scale, &g_scene_root);
        scale->v.x = 1.0f;
        scale->v.y = 0.6f;
        scale->v.z = 1.0f;
        scale->v.w = 0.1f;

        ego_vec_init(firstOffset, &g_scene_root);
        firstOffset->v.x = -2000.0f;
        firstOffset->v.y = 0.0f;
        firstOffset->v.z = 1200.0f;
        firstOffset->v.w = 1.0f;
        ego_bone_mat_init(firstJoint, &g_scene_root, firstOffset, rotation, scale);
        firstJoint->base.order = 1;
        firstJoint->chr = MsGetChrHandle(g_caster_id);
        firstJoint->bone = 22;

        ego_vec_init(secondOffset, &g_scene_root);
        secondOffset->v.x = -2000.0f;
        secondOffset->v.y = 0.0f;
        secondOffset->v.z = -1200.0f;
        secondOffset->v.w = 1.0f;
        ego_bone_mat_init(secondJoint, &g_scene_root, secondOffset, rotation, scale);
        secondJoint->base.order = 1;
        secondJoint->chr = MsGetChrHandle(g_caster_id);
        secondJoint->bone = 54;

        MsEffectSetMotion(g_caster_id, 0xB3);
        task->state++;
        task->timer = 0;
        break;
    }

    case 21:
        if (task->timer >= 3) {
            EgoBoneMat *firstJoint = &g_caster_bone_mats[0];
            EgoBoneMat *secondJoint = &g_caster_bone_mats[1];
            EgoStdMat *firstCopy = &g_caster_bone_fixed_mats[0];
            EgoStdMat *secondCopy = &g_caster_bone_fixed_mats[1];
            EgoNdPart *firstPart = &g_caster_bone_parts[0];
            EgoNdPart *secondPart = &g_caster_bone_parts[1];
            EgoNdPart *firstCopyPart = &g_caster_bone_parts[2];
            EgoNdPart *secondCopyPart = &g_caster_bone_parts[3];

            ego_part_init(firstPart, &g_effect_root, &firstJoint->base, g_particle_cfg, &g_particle_heap_mgr, 0);
            ego_fix_mat_init(firstCopy, &g_scene_root, &firstJoint->base);
            ego_part_init(firstCopyPart, &g_effect_root, firstCopy, g_particle_cfg, &g_particle_heap_mgr, 3);
            ego_part_init(secondPart, &g_effect_root, &secondJoint->base, g_particle_cfg, &g_particle_heap_mgr, 0);
            ego_fix_mat_init(secondCopy, &g_scene_root, &secondJoint->base);
            ego_part_init(secondCopyPart, &g_effect_root, secondCopy, g_particle_cfg, &g_particle_heap_mgr, 3);
            task->state++;
        }
        break;

    case 22:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            EgoBoneMat *joint = &g_caster_bone_mats[0];
            EgoIVec *rotation = &g_caster_bone_rots[1];
            EgoVec *position = &g_caster_bone_offset_vecs[0];
            EgoStdMat *transform = &g_caster_bone_offset_mats[0];
            EgoVec *scale = &g_caster_bone_offset_vecs[2];
            EgoNdPart *part = &g_caster_bone_offset_parts[0];

            g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 0.5f;
            g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = 0.5f;
            ego_bg_val_start_fade(&g_bg_light, 0, 0.3f);

            ego_vec_init(scale, &g_scene_root);
            scale->v.x = 1.0f;
            scale->v.y = 1.0f;
            scale->v.z = 1.0f;
            scale->v.w = 0.3f;

            ego_ivec_init(rotation, &g_scene_root);
            rotation->v.x = 0;
            rotation->v.y = 0;
            rotation->v.z = 0x8BB8;
            ego_vec_init(position, &g_scene_root);
            position->v.x = -1.5f;
            position->v.y = 1.0f;
            position->v.z = 0.0f;
            position->v.w = 1.0f;
            ego_std_mat_init(transform, &g_scene_root, &joint->base, position, rotation, scale);
            ego_part_init(part, &g_effect_root, transform, g_particle_cfg, &g_particle_heap_mgr, 1);

            ego_ivec_init(offsetRotation, &g_scene_root);
            offsetRotation->v.x = 0;
            offsetRotation->v.y = 0;
            offsetRotation->v.z = -3000;
            ego_vec_init(offsetPosition, &g_scene_root);
            offsetPosition->v.x = 1.5f;
            offsetPosition->v.y = -1.0f;
            offsetPosition->v.z = 0.0f;
            offsetPosition->v.w = 1.0f;
            ego_std_mat_init(offsetTransform, &g_scene_root, &offsetJoint->base, offsetPosition, offsetRotation, scale);
            ego_part_init(offsetPart, &g_effect_root, offsetTransform, g_particle_cfg, &g_particle_heap_mgr, 1);

            MsEffectSetMotion(g_caster_id, 0xB4);
            task->state++;
            task->timer = 0;
        }
        break;

    case 23:
        if (task->timer >= 4) {
            EgoChrAng *facing = &g_caster_ang;
            EgoStdMat *transform = &g_hit_part_mat;
            EgoChrPos2 *position = &g_target_pos;
            EgoVec *scale = &g_hit_part_scale;
            EgoNdPart *part = &g_hit_part;

            ego_chr_ang_init(facing, &g_scene_root);
            facing->chrId = g_caster_id;
            ego_vec_init(scale, &g_scene_root);
            scale->v.x = 1.0f;
            scale->v.y = 1.0f;
            scale->v.z = 1.0f;
            scale->v.w = 0.6f;
            ego_std_mat_init(transform, &g_scene_root, &g_root_mat, &position->base, &facing->base, scale);
            transform->order = 1;
            ego_part_init(part, &g_effect_root, transform, g_particle_cfg, &g_particle_heap_mgr, 2);
            MsSetDamage(g_caster_id, -5, 0);
            task->state++;
            task->timer = 0;
        }
        break;

    case 24:
        if (task->timer >= 16) {
            g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 1.0f;
            g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = 1.0f;
            ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.05f, 1.0f);
            MsEffectSetMotion(g_caster_id, 0xB5);
            task->state++;
        }
        break;

    case 25:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            task->state = 30;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 30: {
        EgoTgts *targets = &g_target_group;
        s32 frames = MsEffectSetMotion(g_caster_id, 0xB6);
        MsSetMove(g_caster_id, 1, targets->slots[0].character.id, 0.0f, frames, 0, 0, 0.0f, 1.0f, 0.0f, 0.0f);
        task->state++;
    } break;

    case 31:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            MsEffectSetMotion(g_caster_id, 0xB7);
            task->state++;
        }
        break;

    case 32:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            task->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        MsEffectEndMotion(g_caster_id, 0);
        ego_task_unlink(call->task);
        break;
    }

    task->timer++;
}
