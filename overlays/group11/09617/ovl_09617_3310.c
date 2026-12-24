#include "triumphant_grasp.h"
#include "ovl_resident.h"
#include "externs.h"

extern void EgoMovMat_set_target_scale(void *);
extern void EgoMovMat_visit(void *);

extern u8 g_ego_visit_mark;                   /* visit mark of this frame */

/* Moves the matrix over to another parent; at `blend` 1 at once. */
static __inline__ void ego_mov_mat_set_parent(GraspMovingMatrix *mat, EgoStdMat *parent, float blend) {
    struct { GraspMovingMatrix *mat; EgoStdMat *parent; float blend; } m;
    m.mat = mat;
    m.parent = parent;
    m.blend = blend;
    EgoMovMat_set_target_scale(&m);
}

static __inline__ void ego_mov_mat_visit(GraspMovingMatrix *mat, u8 mark) {
    EgoIter m;
    m.cur = &mat->base.node;
    m.mark = mark;
    EgoMovMat_visit(&m);
}

void triumphant_grasp_grab_task(EgoTaskCall *call) {
    EgoFloat4 position;
    GraspGrab *o = call->context;

retry:
    switch (o->state) {
        case 0:
            o->timer = 27;
            o->state++;
            /* fallthrough */
        case 1:
            if (o->timer <= 0) {
                o->state = 10;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        case 10:
            ego_mov_mat_set_parent(&o->matrix, &o->hand->base, 0.25f);
            o->rotation.v.x -= 0x1800;
            o->timer = 282;
            o->state++;
            /* fallthrough */
        case 11:
            if (o->timer <= 0) {
                o->state = 20;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        case 20:
            ego_mov_mat_set_parent(&o->matrix, &g_root_mat, 1.0f);
            ego_mov_mat_visit(&o->matrix, g_ego_visit_mark);
            sceVu0CopyVector(&o->throwStart, &o->matrix.position);
            ego_chr_get_btl_pos(o->target, &position);
            sceVu0SubVector(&o->throwPath, &position, &o->throwStart);
            o->timer = 4;
            o->progress = 0.0f;
            o->state++;
            /* fallthrough */
        case 21:
            o->progress += 0.2f;
            sceVu0ScaleVector(&position, &o->throwPath, o->progress);
            sceVu0AddVector(&o->matrix.position, &o->throwStart, &position);
            o->matrix.position.w = 1.0f;
            if (o->timer == 0) {
                MsEffectSetMotion(o->target->id, 0x49);
            }
            if (o->progress >= 1.0f) {
                sceVu0AddVector(&o->matrix.position, &o->throwStart, &o->throwPath);
                o->matrix.position.w = 1.0f;
                o->state = 30;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        case 30:
            ego_chr_clear_org_mtx(o->target);

            ego_vec_init(&o->hitPosition, &g_scene_root);
            sceVu0CopyVector(&o->hitPosition.v, &o->matrix.position);
            o->hitPosition.v.y -= 0.2f;
            ego_vec_init(&o->hitScale, &g_scene_root);
            o->hitScale.v.x = 1.0f;
            o->hitScale.v.y = 1.0f;
            o->hitScale.v.z = 1.0f;
            o->hitScale.v.w = 0.8f;
            ego_std_mat_init(&o->hitTransform, &g_scene_root, &g_root_mat, &o->hitPosition, &g_root_rot, &o->hitScale);
            ego_part_init(&o->hit, &g_effect_root, &o->hitTransform, g_particle_cfg, &g_particle_heap_mgr, 2);
            ego_se_init(&o->sound, &g_scene_root, &g_root_mat, &o->hitPosition, g_effect_oef2, 1);
            ego_se_start(&o->sound, 0);

            MsSetDamage(g_caster_id, g_target_ids, 2);
            MsEffectEndMotion(o->target->id, 5);
            o->state = 10000;
            break;
        case 10000:
            ego_task_unlink(call->task);
            o->state = 20000;
            break;
    }
    o->timer--;
}
