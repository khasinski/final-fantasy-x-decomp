/* Effect 09203: The user of the effect disappears. It starts a motion; after 15 frames a particle effect and a sound
 * begin at its body and it starts to move steadily along its own direction, and 5 frames later it fades to
 * transparent. When the motion is over the character is hidden and the effect ends. No named command uses this
 * effect. */
#include "shared/ego/task_and_control_init.h"
#include "shared/battle/resident_api.h"

typedef struct {
    EgoTask task;
    unsigned int state;
    u8 pad1C[0x0C];
    int totalFrames;
    int stateTimer;
} SceneState09203;

extern struct Oef2Hdr *g_effect_oef2;
extern int g_caster_id;
extern EgoVec g_root_pos;
extern EgoVec g_ego_unit_scale;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern u8 g_ego_visit_mark;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoChr g_caster_ego_chr;
extern EgoIVec g_caster_rot;
extern EgoVec g_part_vecs[2];
extern EgoVec g_caster_vecs[3];
extern EgoStdMat g_scene_mats[2];
extern EgoStdMat g_caster_move_mat;
extern EgoNdPart g_caster_part;
extern EgoSe g_caster_se;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern float Ch_GetDataScale(Chr *chr);
extern void op_et_bindeff_off(Chr *chr);

static __inline__ void call_std_mat_init_n0_first(EgoStdMat *mat, EgoNode *parent, EgoStdMat *parentMat,
                                                  EgoVec *position, EgoIVec *rotation, EgoVec *scale)
{
    struct {
        void *obj;
        void *ringParent;
        void *parent;
        EgoVec *positionNode;
        EgoIVec *rotationNode;
        void *scaleNode;
    } m;
    m.positionNode = position;
    m.obj = mat;
    m.parent = parentMat;
    m.rotationNode = rotation;
    m.scaleNode = scale;
    m.ringParent = parent;
    EgoStdMat_init(&m);
}

void ego_effect_scene_task(EgoTaskCall *task)
{
    SceneState09203 *st;
    EgoChr *caster_ego_chr;
    EgoIVec *caster_rot;
    EgoStdMat *caster_mat;

    caster_ego_chr = &g_caster_ego_chr;
    caster_rot = &g_caster_rot;
    caster_mat = &g_scene_mats[1];
    st = (SceneState09203 *)task->context;

    switch (st->state) {
    case 0:
        st->state = 10;
        /* fallthrough */
    case 10:
        {
            EgoVec *groundPos = &g_caster_vecs[2];
            EgoVec *movePos = &g_caster_vecs[0];
            EgoVec *moveScale = &g_caster_vecs[1];

            ego_chr_init(caster_ego_chr, &g_scene_root, g_caster_id, 0);

            ego_vec_init(groundPos, &g_scene_root);
            ego_chr_get_ground_pos(caster_ego_chr, &groundPos->v);
            groundPos->v.w = 1.0f;

            ego_ivec_init(caster_rot, &g_scene_root);
            ego_chr_get_yaw16(caster_ego_chr, &caster_rot->v);

            call_std_mat_init_n0_first(caster_mat, &g_scene_root, &g_root_mat,
                                       groundPos, caster_rot, &g_ego_unit_scale);
            ego_std_mat_visit(caster_mat, g_ego_visit_mark);

            {
                EgoStdMat *moveMat = &g_caster_move_mat;
                ego_vec_init(movePos, &g_scene_root);
                movePos->v.x = 0.0f;
                movePos->v.y = 0.0f;
                movePos->v.z = 0.0f;
                movePos->v.w = 1.0f;

                ego_vec_init(moveScale, &g_scene_root);
                moveScale->v.x = 1.0f;
                moveScale->v.y = 1.0f;
                moveScale->v.z = 1.0f;
                moveScale->v.w = Ch_GetDataScale(MsGetChrHandle(g_caster_id)) * 0.001f;

                ego_std_mat_init(moveMat, &g_scene_root, caster_mat,
                                 movePos, &g_root_rot, moveScale);
                ego_chr_set_org_mtx(caster_ego_chr, moveMat);
            }

            MsEffectSetMotion(g_caster_id, 0x98);
            st->stateTimer = 0;
            st->state++;
        }
        break;
    case 11:
        if (st->stateTimer < 15) {
            break;
        }
        {
            EgoVec *partPos = &g_part_vecs[0];
            EgoVec *partScale = &g_part_vecs[1];
            EgoNdPart *casterPart = &g_caster_part;

            ego_vec_init(partPos, &g_scene_root);
            ego_chr_get_bone_pos(caster_ego_chr, 0, &partPos->v);
            partPos->v.w = 1.0f;
            partPos->v.y -= 0.2f;

            ego_vec_init(partScale, &g_scene_root);
            partScale->v.x = 1.0f;
            partScale->v.y = 1.0f;
            partScale->v.z = 1.0f;
            partScale->v.w = 1.0f;

            ego_std_mat_init(&g_scene_mats[0], &g_scene_root, &g_root_mat,
                             partPos, &g_root_rot, partScale);
            g_scene_mats[0].order = 1;

            ego_part_init(casterPart, &g_effect_root, &g_scene_mats[0],
                          g_particle_cfg, &g_particle_heap_mgr, 0);
            ego_se_init(&g_caster_se, &g_scene_root, &g_scene_mats[0],
                        &g_root_pos, g_effect_oef2, 0);
            ego_se_start(&g_caster_se, 0);

            st->stateTimer = 0;
            st->state++;
        }
        break;
    case 12:
        if (st->stateTimer >= 5) {
            ego_chr_set_transparent(caster_ego_chr, 0.0f, 8);
            st->state++;
        }
        /* fallthrough */
    case 13:
        g_caster_vecs[0].v.z += 5.0f;
        if (MsEffectCheckMotion(g_caster_id)) {
            st->state = 10000;
        }
        break;
    case 10000:
        op_et_bindeff_off((Chr *)caster_ego_chr->chr);
        caster_ego_chr->endMotion = 2;
        ego_chr_set_hide(caster_ego_chr, 1);
        ego_chr_detach(caster_ego_chr);
        ego_chr_restore(caster_ego_chr);
        ego_task_unlink(task->task);
        break;
    }
    st->stateTimer++;
    st->totalFrames++;
}
