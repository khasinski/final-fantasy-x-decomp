#include "triumphant_grasp.h"
#include "ovl_resident.h"
#include "externs.h"

extern EgoVec D_01B00860;               /* no offset */
extern EgoVec D_01B00890;               /* scale 1 */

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
            ego_chr_init(&o->caster, &D_01B00B18, D_01B0073C, 0);
            ego_chr_init(&o->target, &D_01B00B18, D_01B00748, 0);
            ego_chr_draw_init(&o->targetDraw, &D_01B00B38, &o->target, 255);

            ego_bone_mat_init(&o->hand, &D_01B00B18, &D_01B00860, &D_01B008C0, &D_01B00890);
            o->hand.chr = o->caster.chr;
            o->hand.bone = 70;
            ego_optpos_init(&o->soundPosition, &D_01B00B18, o->target.chr, CHR_OPT_POINT_BODY);

            triumphant_grasp_caster_motion_start(&o->motion, &o->caster);
            triumphant_grasp_grab_start(&o->grab, &o->target, &o->caster, &o->hand);

            ego_se_init(&o->sound, &D_01B00B18, &D_01B008F0, &o->soundPosition, D_01B00708, 0);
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
                ego_bone_mat_init(&o->head, &D_01B00B18, &D_01B00860, &D_01B008C0, &D_01B00890);
                o->head.chr = o->caster.chr;
                o->head.bone = 12;

                ego_offset_position_init(&o->eyePositions[0], &D_01B00B18, &o->head.base);
                o->eyePositions[0].offset.x = 1.65f;
                o->eyePositions[0].offset.y = -0.14f;
                o->eyePositions[0].offset.z = -0.4f;
                ego_offset_position_init(&o->eyePositions[1], &D_01B00B18, &o->head.base);
                o->eyePositions[1].offset.x = 1.65f;
                o->eyePositions[1].offset.y = -0.14f;
                o->eyePositions[1].offset.z = 0.4f;

                ego_vec_init(&o->eyeScale, &D_01B00B18);
                o->eyeScale.v.x = 1.0f;
                o->eyeScale.v.y = 1.0f;
                o->eyeScale.v.z = 1.0f;
                o->eyeScale.v.w = 0.7f;
                ego_std_mat_init(&o->eyeTransforms[0], &D_01B00B18, &D_01B008F0, &o->eyePositions[0].position,
                                 &D_01B008C0, &o->eyeScale);
                ego_part_init(&o->eyes[0], &D_01B00B38, &o->eyeTransforms[0], D_01B0FDFC, &D_01B0FDD0, 1);
                ego_std_mat_init(&o->eyeTransforms[1], &D_01B00B18, &D_01B008F0, &o->eyePositions[1].position,
                                 &D_01B008C0, &o->eyeScale);
                ego_part_init(&o->eyes[1], &D_01B00B38, &o->eyeTransforms[1], D_01B0FDFC, &D_01B0FDD0, 1);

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
                ego_vec_init(&o->palmPosition, &D_01B00B18);
                o->palmPosition.v.x = 12.0f;
                o->palmPosition.v.y = -3.0f;
                o->palmPosition.v.z = -3.0f;
                o->palmPosition.v.w = 1.0f;
                ego_vec_init(&o->palmScale, &D_01B00B18);
                o->palmScale.v.x = 1.0f;
                o->palmScale.v.y = 1.0f;
                o->palmScale.v.z = 1.0f;
                o->palmScale.v.w = 0.08f;
                ego_std_mat_init(&o->palmTransform, &D_01B00B18, &o->hand.base, &o->palmPosition, &D_01B008C0,
                                 &o->palmScale);
                ego_part_init(&o->palm, &D_01B00B38, &o->palmTransform, D_01B0FDFC, &D_01B0FDD0, 3);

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
                ego_vec_init(&o->blastScale, &D_01B00B18);
                o->blastScale.v.x = 1.0f;
                o->blastScale.v.y = 1.0f;
                o->blastScale.v.z = 1.0f;
                o->blastScale.v.w = 0.17f;
                ego_std_mat_init(&o->blastTransform, &D_01B00B18, &o->hand.base, &o->palmPosition, &D_01B008C0,
                                 &o->blastScale);
                ego_part_init(&o->blast, &D_01B00B38, &o->blastTransform, D_01B0FDFC, &D_01B0FDD0, 4);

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
                MsSetDamage(D_01B0073C, D_01B00748, 4);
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
