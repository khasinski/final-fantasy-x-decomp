/* Effect 09203: The user of the effect disappears. It starts a motion; after 15 frames a particle effect and a sound
 * begin at its body and it starts to move steadily along its own direction, and 5 frames later it fades to
 * transparent. When the motion is over the character is hidden and the effect ends. No named command uses this
 * effect. */
#include "ego_init.h"
#include "ovl_resident.h"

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
extern void EgoChr_set_hide_thunk(void *);

static __inline__ void call_chr_set_hide(EgoChr *chr, int hide)
{
    struct { EgoChr *chr; int hide; } m;
    m.chr = chr;
    m.hide = hide;
    EgoChr_set_hide_thunk(&m);
}

static __inline__ void call_std_mat_init_n0_first(EgoStdMat *mat, EgoNode *parent, EgoStdMat *parentMat,
                                                  EgoVec *position, EgoIVec *rotation, EgoVec *scale)
{
    struct {
        void *obj;
        void *ringParent;
        void *parent;
        EgoVec *n0;
        EgoIVec *n1;
        void *n2;
    } m;
    m.n0 = position;
    m.obj = mat;
    m.parent = parentMat;
    m.n1 = rotation;
    m.n2 = scale;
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
            EgoVec *pC70 = &g_caster_vecs[2];
            EgoVec *pC10 = &g_caster_vecs[0];
            EgoVec *pC40 = &g_caster_vecs[1];

            ego_chr_init(caster_ego_chr, &g_scene_root, g_caster_id, 0);

            ego_vec_init(pC70, &g_scene_root);
            ego_chr_get_ground_pos(caster_ego_chr, &pC70->v);
            pC70->v.w = 1.0f;

            ego_ivec_init(caster_rot, &g_scene_root);
            ego_chr_get_yaw16(caster_ego_chr, &caster_rot->v);

            call_std_mat_init_n0_first(caster_mat, &g_scene_root, &g_root_mat,
                                       pC70, caster_rot, &g_ego_unit_scale);
            ego_std_mat_visit(caster_mat, g_ego_visit_mark);

            {
                EgoStdMat *pF40 = &g_caster_move_mat;
                ego_vec_init(pC10, &g_scene_root);
                pC10->v.x = 0.0f;
                pC10->v.y = 0.0f;
                pC10->v.z = 0.0f;
                pC10->v.w = 1.0f;

                ego_vec_init(pC40, &g_scene_root);
                pC40->v.x = 1.0f;
                pC40->v.y = 1.0f;
                pC40->v.z = 1.0f;
                pC40->v.w = Ch_GetDataScale(MsGetChrHandle(g_caster_id)) * 0.001f;

                ego_std_mat_init(pF40, &g_scene_root, caster_mat,
                                 pC10, &g_root_rot, pC40);
                ego_chr_set_org_mtx(caster_ego_chr, pF40);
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
            EgoVec *pBB0 = &g_part_vecs[0];
            EgoVec *pBE0 = &g_part_vecs[1];
            EgoNdPart *p1090 = &g_caster_part;

            ego_vec_init(pBB0, &g_scene_root);
            ego_chr_get_bone_pos(caster_ego_chr, 0, &pBB0->v);
            pBB0->v.w = 1.0f;
            pBB0->v.y -= 0.2f;

            ego_vec_init(pBE0, &g_scene_root);
            pBE0->v.x = 1.0f;
            pBE0->v.y = 1.0f;
            pBE0->v.z = 1.0f;
            pBE0->v.w = 1.0f;

            ego_std_mat_init(&g_scene_mats[0], &g_scene_root, &g_root_mat,
                             pBB0, &g_root_rot, pBE0);
            g_scene_mats[0].order = 1;

            ego_part_init(p1090, &g_effect_root, &g_scene_mats[0],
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
        op_et_bindeff_off(caster_ego_chr->chr);
        caster_ego_chr->i70 = 2;
        call_chr_set_hide(caster_ego_chr, 1);
        ego_chr_detach(caster_ego_chr);
        ego_chr_restore(caster_ego_chr);
        ego_task_unlink(task->task);
        break;
    }
    st->stateTimer++;
    st->totalFrames++;
}
