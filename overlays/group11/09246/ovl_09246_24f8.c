/* Effect 09246 (Tail): a sweeping attack all around the caster. The scene task plays the attack motion and its
 * particles, then turns a direction around the caster by 22.5 degrees per frame. Each target gets its impact
 * particles and its damage when this direction passes it, so the order of the hits depends on where the targets
 * stand. When all are hit and the motion is over, the task ends itself. */
#include "ffx/oef2.h"
#include "ego_tgts.h"
#include "ovl_resident.h"

typedef float Vector[4];
typedef struct {
    EgoTask task;
    u32 state;
    u8 pad1C[0x0C];
    int frame, timer;
    int pending[8];
} Effect;

extern struct Oef2Hdr *g_effect_oef2;
extern int g_effect_id, g_caster_id;
extern EgoVec g_root_pos, g_ego_unit_scale;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root, g_effect_root;
extern EgoSe D_01B009E8;
extern EgoTgts D_01B00A20;
extern EgoIVec D_01B00F60, g_caster_rot, g_target_part_rots[];
extern EgoChr g_caster_ego_chr;
extern EgoVec g_caster_ground_pos[3], D_01B01180[], g_target_part_scales[];
extern EgoStdMat D_01B012A0[2], g_caster_mat, D_01B01540, g_target_part_mats[];
extern EgoNdPart g_caster_part, g_target_parts[];
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern float sceVu0InnerProduct(Vector, Vector);
extern void EgoChr_check_motion_thunk(void *);
extern void EgoChr_play_motion_thunk(void *);
extern void EgoChr_get_yaw16_to_pos_thunk(void *);

static __inline__ void call_chr_play_motion_thunk(EgoChr *chr, int motion)
{
    struct { EgoChr *chr; int motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion_thunk(&m);
}

static __inline__ int call_chr_check_motion_thunk(EgoChr *chr)
{
    struct { EgoChr *chr; int done; } m;
    m.chr = chr;
    EgoChr_check_motion_thunk(&m);
    return m.done;
}

static __inline__ void call_chr_get_yaw16_to_pos(EgoChr *target, EgoInt4 *angles, float *origin)
{
    struct { EgoChr *target; EgoInt4 *angles; float *origin; } m;
    m.target = target;
    m.angles = angles;
    m.origin = origin;
    EgoChr_get_yaw16_to_pos_thunk(&m);
}

void tail_scene_task(EgoTaskCall *ctx)
{
    /* DEBT(REG): Keep effect in $s6 across the state machine. */
    register Effect *effect __asm__("$22") = ctx->context;
    EgoTgts *tgts = &D_01B00A20;
    EgoIVec *rots = g_target_part_rots;
    EgoVec *poss = D_01B01180;
    EgoVec *scls = g_target_part_scales;
    EgoStdMat *mats = g_target_part_mats;
    EgoNdPart *parts = g_target_parts;
    EgoNdPart *casterPart = &g_caster_part;
    EgoIVec *spinRot = &g_caster_rot - 1; /* D_01B00F60 (adjacent before g_caster_rot) */
    float *mA0 = &D_01B012A0[0].mA0[0].x;
    Vector direction;
    Vector reference;
    int i;

retry:
    switch (effect->state) {
    case 0: {
        EgoChr *chr = &g_caster_ego_chr;
        ego_tgts_init(&D_01B00A20, &g_scene_root, g_effect_id, 0, 1);
        ego_chr_init(chr, &g_scene_root, g_caster_id, 0);
        ego_vec_init(&g_caster_ground_pos[0], &g_scene_root);
        ego_chr_get_ground_pos(chr, &g_caster_ground_pos[0].v);
        g_caster_ground_pos[0].v.w = 1.0f;
        ego_se_init(&D_01B009E8, &g_scene_root, &g_root_mat, &g_caster_ground_pos[0], g_effect_oef2, 0);
        ego_se_start(&D_01B009E8, 0);
        effect->state = 10;
        break;
    }

    case 10:
        call_chr_play_motion_thunk(&g_caster_ego_chr, 0xC2);
        effect->timer = 0;
        effect->state++;
        break;

    case 11:
        if (effect->timer >= 26) {
            EgoStdMat *mat1540 = &D_01B012A0[2];
            EgoVec *vec = &g_caster_ground_pos[1];
            EgoChr *chr = &g_caster_ego_chr;
            EgoVec *scl;
            ego_ivec_init(&g_caster_rot, &g_scene_root);
            ego_chr_get_yaw16(chr, &g_caster_rot.v);
            scl = &vec[1];
            ego_std_mat_init(&D_01B012A0[1], &g_scene_root, &g_root_mat, &g_caster_ground_pos[0], &g_caster_rot, &g_ego_unit_scale);
            ego_vec_init(&vec[0], &g_scene_root);
            vec[0].v.x = 0.0f;
            vec[0].v.y = 10.0f;
            vec[0].v.z = -32.0f;
            vec[0].v.w = 1.0f;
            ego_vec_init(scl, &g_scene_root);
            scl->v.x = 1.0f;
            scl->v.y = 1.0f;
            scl->v.z = -1.0f;
            scl->v.w = 2.2f;
            ego_std_mat_init(mat1540, &g_scene_root, &D_01B012A0[1], &vec[0], &g_root_rot, scl);
            mat1540->order = 1;
            ego_part_init(casterPart, &g_effect_root, mat1540, g_particle_cfg, &g_particle_heap_mgr, 0);
            for (i = 0; i < tgts->count; i++) {
                effect->pending[i] = 1;
            }
            ego_ivec_init(&D_01B00F60, &g_scene_root);
            D_01B00F60.v.x = 0;
            D_01B00F60.v.y = 0;
            D_01B00F60.v.z = 0;
            ego_std_mat_init(&D_01B012A0[0], &g_scene_root, &D_01B012A0[1], &g_root_pos, &D_01B00F60, &g_ego_unit_scale);
            D_01B012A0[0].order = 1;
            effect->timer = 0;
            effect->state++;
        }
        break;

    case 12:
        effect->timer = 3;
        effect->state = 13;
        effect->frame = 0;

    case 13: {
        int any_pending = 0;
        {
            /* DEBT(REG): Load target count into $v1 for the branch in case 13. */
            register int cnt __asm__("$3") = tgts->count;
            i = 0;
            if (cnt > 0) {
                do {
                    ego_chr_get_ground_pos(&tgts->chrs[i], (EgoFloat4 *)direction);
                    sceVu0SubVector(direction, direction, &g_caster_ground_pos[0].v.x);
                    sceVu0Normalize(direction, direction);
                    sceVu0Normalize(reference, mA0);
                    if (effect->pending[i] != 0) {
                        if (sceVu0InnerProduct(direction, reference) <= -0.9f) {
                            ego_ivec_init(&rots[i], &g_scene_root);
                            call_chr_get_yaw16_to_pos(&tgts->chrs[i], &rots[i].v, &g_caster_ground_pos[0].v.x);
                            rots[i].v.y -= 0x2000;
                            ego_vec_init(&poss[i], &g_scene_root);
                            ego_chr_get_ground_pos(&tgts->chrs[i], &poss[i].v);
                            poss[i].v.y -= 0.1f;
                            poss[i].v.w = 1.0f;
                            ego_vec_init(&scls[i], &g_scene_root);
                            scls[i].v.x = 1.0f;
                            scls[i].v.y = 1.0f;
                            scls[i].v.z = 1.0f;
                            scls[i].v.w = 0.7f;
                            ego_std_mat_init(&mats[i], &g_scene_root, &g_root_mat, &poss[i], &rots[i], &scls[i]);
                            mats[i].order = 1;
                            ego_part_init(&parts[i], &g_effect_root, &mats[i], g_particle_cfg, &g_particle_heap_mgr, 1);
                            MsSetDamage(g_caster_id, tgts->chrs[i].id, 0);
                            effect->pending[i] = 0;
                        }
                    }
                    any_pending |= effect->pending[i];
                    i++;
                } while (i < tgts->count);
            }
        }
        if (any_pending == 0) {
            effect->state++;
        }
        spinRot->v.y -= 0x1000;
        break;
    }

    case 14:
        if (call_chr_check_motion_thunk(&g_caster_ego_chr) != 0) {
            effect->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        ego_chr_detach(&g_caster_ego_chr);
        ego_chr_restore(&g_caster_ego_chr);
        ego_task_unlink(ctx->task);
        break;
    }

    effect->timer++;
}
