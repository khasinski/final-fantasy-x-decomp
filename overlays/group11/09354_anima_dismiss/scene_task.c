/* Effect 09354 (Seymour dismisses Anima!): makes the caster of the command disappear. The task starts one particle
 * part and one sound at bone 0 of the caster and fades the caster out over 30 frames. When the particle part is
 * finished it switches off the effect bound to the character and ends. */
#include "shared/ego/anima_dismissal_state.h"

extern EgoVec g_root_pos;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoChr g_caster_ego_chr;
extern EgoVec g_part_vecs[2];
extern EgoStdMat g_part_mat;
extern EgoNdPart g_caster_part;
extern EgoSe g_caster_se;
extern struct Oef2Hdr *g_effect_oef2;
extern int g_caster_id;
extern int g_caster_part_flags;
extern struct HeapMgr g_ovl_mgr;
extern EgoPartRes *g_ovl_res;

extern void op_et_bindeff_off(Chr *);
extern void EgoChr_get_bone_pos_thunk(void *);

static __inline__ void get_chr_pos(EgoChr *obj, int bone, EgoFloat4 *out) {
    struct { EgoChr *obj; int bone; EgoFloat4 *out; } m;
    m.obj = obj; m.bone = bone; m.out = out;
    EgoChr_get_bone_pos_thunk(&m);
}

void dismiss_anima_scene_task(EgoTaskCall *ctx) {
    DismissAnimaState *st = (DismissAnimaState *)ctx->context;

    switch (st->state) {
    case 0:
        ego_chr_init(&g_caster_ego_chr, &g_scene_root, g_caster_id, 0);
        st->state = 10;
        /* fallthrough */
    case 10: {
        EgoVec *p950 = &g_part_vecs[0];
        EgoStdMat *pa70 = &g_part_mat;
        EgoNdPart *pe60 = &g_caster_part;
        EgoChr *p8b0 = &g_caster_ego_chr;
        EgoVec *p980;
        EgoSe *p1160;

        ego_vec_init(p950, &g_scene_root);
        get_chr_pos(p8b0, 0, &p950->v);
        p950->v.w = 1.0f;

        p980 = &g_part_vecs[1];
        ego_vec_init(p980, &g_scene_root);
        p980->v.x = 1.0f;
        p980->v.y = 1.0f;
        p980->v.z = 1.0f;
        p980->v.w = 0.09900001f;

        ego_std_mat_init(pa70, &g_scene_root, &g_root_mat, p950, &g_root_rot, p980);

        pa70->order = 1;
        ego_part_init(pe60, &g_effect_root, pa70, g_ovl_res, &g_ovl_mgr, 0);

        p1160 = &g_caster_se;
        ego_se_init(p1160, &g_scene_root, pa70, &g_root_pos, g_effect_oef2, 0);
        ego_se_start(p1160, 0);

        ego_chr_set_transparent(p8b0, 0.0f, 30);

        st->stateFrames = 0;
        st->state = 10000;
        break;
    }
    case 10000:
        if ((g_caster_part_flags & 4) != 0) {
            op_et_bindeff_off((Chr *)g_caster_ego_chr.chr);
            g_caster_ego_chr.endMotion = 2;
            ego_chr_detach(&g_caster_ego_chr);
            ego_chr_restore(&g_caster_ego_chr);
            ego_task_unlink(ctx->task);
        }
        break;
    }

    st->totalFrames++;
    st->stateFrames++;
}
