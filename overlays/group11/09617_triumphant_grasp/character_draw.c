/* Effect 09617 (Triumphant Grasp): the task that directs the attack on one target. It starts the motions of the
 * caster and a second task that binds the target to a bone of the caster, then throws it to its battle position. This
 * task adds the particles at the head and at that bone. MsSetDamage is called at the last burst at the bone and again
 * when the target lands. */
#include "grasp_work.h"
#include "shared/battle/resident_api.h"
#include "scene_state.h"

extern EgoVec g_root_pos;               /* no offset */
extern EgoVec g_ego_unit_scale;               /* scale 1 */

extern void EgoChrDraw_init(void *);
extern void EgoChrDraw_mark_done(void *);
extern void EgoOptpos_init(void *);
extern void EgoRtPos2_init(void *);

/* Draws a character among the particles, with `alpha`. */
static __inline__ void ego_chr_draw_init(EgoChrDraw *obj, EgoNode *parent, EgoChr *chr, int alpha) {
    struct { EgoChrDraw *obj; EgoNode *parent; EgoChr *chr; int alpha; } m;
    m.obj = obj;
    m.parent = parent;
    m.chr = chr;
    m.alpha = alpha;
    EgoChrDraw_init(&m);
}

static __inline__ void ego_chr_draw_mark_done(EgoChrDraw *obj) {
    EgoChrDraw *m = obj;
    EgoChrDraw_mark_done(&m);
}

/* Numbers of the marked points of a model (Ch_OptposGet). */
enum ChrOptPoint { CHR_OPT_POINT_BODY = 17 };

/* Position that follows a marked point of a model. */
static __inline__ void ego_optpos_init(EgoVec *position, EgoNode *parent, Chr *chr, enum ChrOptPoint point) {
    struct { EgoVec *position; EgoNode *parent; Chr *chr; enum ChrOptPoint point; } m;
    m.position = position;
    m.parent = parent;
    m.chr = chr;
    m.point = point;
    EgoOptpos_init(&m);
}

static __inline__ void ego_offset_position_init(GraspOffsetPosition *position, EgoNode *parent, EgoStdMat *mat) {
    struct { GraspOffsetPosition *position; EgoNode *parent; EgoStdMat *mat; } m;
    m.position = position;
    m.parent = parent;
    m.mat = mat;
    EgoRtPos2_init(&m);
}

void triumphant_grasp_scene_task(EgoTaskCall *call) {
    EgoFloat4 color;
    GraspScene *o = call->context;

retry:
    switch (o->state) {
        case 0:
            ego_chr_init(&o->caster, &g_scene_root, g_caster_id, 0);
            ego_chr_init(&o->target, &g_scene_root, g_target_ids, 0);
            ego_chr_draw_init(&o->targetDraw, &g_effect_root, &o->target, 255);

            ego_bone_mat_init(&o->hand, &g_scene_root, &g_root_pos, &g_root_rot, &g_ego_unit_scale);
            o->hand.chr = o->caster.chr;
            o->hand.bone = 70;
            ego_optpos_init(&o->soundPosition, &g_scene_root, o->target.chr, CHR_OPT_POINT_BODY);

            triumphant_grasp_caster_motion_start(&o->motion, &o->caster);
            triumphant_grasp_grab_start(&o->grab, &o->target, &o->caster, &o->hand);

            ego_se_init(&o->sound, &g_scene_root, &g_root_mat, &o->soundPosition, g_effect_oef2, 0);
            ego_se_start(&o->sound, 0);
            o->state = 10;
            break;
        case 10:
            ego_chr_set_draw_situation(&o->target, 255);
            o->timer = 50;
            o->state++;
            /* fallthrough */
        case 11:
            if (o->timer <= 0) {
                ego_bone_mat_init(&o->head, &g_scene_root, &g_root_pos, &g_root_rot, &g_ego_unit_scale);
                o->head.chr = o->caster.chr;
                o->head.bone = 12;

                ego_offset_position_init(&o->eyePositions[0], &g_scene_root, &o->head.base);
                o->eyePositions[0].offset.x = 1.65f;
                o->eyePositions[0].offset.y = -0.14f;
                o->eyePositions[0].offset.z = -0.4f;
                ego_offset_position_init(&o->eyePositions[1], &g_scene_root, &o->head.base);
                o->eyePositions[1].offset.x = 1.65f;
                o->eyePositions[1].offset.y = -0.14f;
                o->eyePositions[1].offset.z = 0.4f;

                ego_vec_init(&o->eyeScale, &g_scene_root);
                o->eyeScale.v.x = 1.0f;
                o->eyeScale.v.y = 1.0f;
                o->eyeScale.v.z = 1.0f;
                o->eyeScale.v.w = 0.7f;
                ego_std_mat_init(&o->eyeTransforms[0], &g_scene_root, &g_root_mat, &o->eyePositions[0].position,
                                 &g_root_rot, &o->eyeScale);
                ego_part_init(&o->eyes[0], &g_effect_root, &o->eyeTransforms[0], g_particle_cfg, &g_particle_heap_mgr, 1);
                ego_std_mat_init(&o->eyeTransforms[1], &g_scene_root, &g_root_mat, &o->eyePositions[1].position,
                                 &g_root_rot, &o->eyeScale);
                ego_part_init(&o->eyes[1], &g_effect_root, &o->eyeTransforms[1], g_particle_cfg, &g_particle_heap_mgr, 1);

                o->state = 20;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        case 20:
            o->timer = 10;
            o->state = 21;
            /* fallthrough */
        case 21:
            if (o->timer <= 0) {
                ego_vec_init(&o->palmPosition, &g_scene_root);
                o->palmPosition.v.x = 12.0f;
                o->palmPosition.v.y = -3.0f;
                o->palmPosition.v.z = -3.0f;
                o->palmPosition.v.w = 1.0f;
                ego_vec_init(&o->palmScale, &g_scene_root);
                o->palmScale.v.x = 1.0f;
                o->palmScale.v.y = 1.0f;
                o->palmScale.v.z = 1.0f;
                o->palmScale.v.w = 0.08f;
                ego_std_mat_init(&o->palmTransform, &g_scene_root, &o->hand.base, &o->palmPosition, &g_root_rot,
                                 &o->palmScale);
                ego_part_init(&o->palm, &g_effect_root, &o->palmTransform, g_particle_cfg, &g_particle_heap_mgr, 3);

                o->state = 30;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        case 30:
            o->timer = 14;
            o->state = 31;
            /* fallthrough */
        case 31:
            if (o->timer <= 0) {
                triumphant_grasp_scale_start(&o->grow, &o->hand.base, &o->palmPosition);
                o->state = 50;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        case 50:
            o->timer = 147;
            o->state = 51;
            /* fallthrough */
        case 51:
            if (o->timer <= 0) {
                ego_vec_init(&o->blastScale, &g_scene_root);
                o->blastScale.v.x = 1.0f;
                o->blastScale.v.y = 1.0f;
                o->blastScale.v.z = 1.0f;
                o->blastScale.v.w = 0.17f;
                ego_std_mat_init(&o->blastTransform, &g_scene_root, &o->hand.base, &o->palmPosition, &g_root_rot,
                                 &o->blastScale);
                ego_part_init(&o->blast, &g_effect_root, &o->blastTransform, g_particle_cfg, &g_particle_heap_mgr, 4);

                color.x = 0.0f;
                color.y = 0.0f;
                color.z = 0.0f;
                color.w = 0.0f;
                ego_part_start_color_fade(&o->palm, &color, 20);

                o->timer = 10;
                o->state++;
            }
            break;
        case 52:
            if (o->timer <= 0) {
                MsSetDamage(g_caster_id, g_target_ids, 4);
                o->state++;
            }
            break;
        case 53:
            if ((o->palm.flags & 1) == 0) {
                ego_part_free(&o->palm);
                ego_part_stop(&o->palm);
                o->state = 10000;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        case 10000:
            if (o->grab.state == 20000) {
                ego_chr_draw_mark_done(&o->targetDraw);
                o->state++;
            }
            break;
        case 10001:
            if (o->motion.state == 20000) {
                ego_chr_detach(&o->caster);
                ego_chr_restore(&o->caster);
                ego_task_unlink(call->task);
            }
            break;
    }
    o->timer--;
    o->frame++;
}
