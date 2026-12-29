/* Effect 09316 (Leaping Swing, Shinryudan): scene task of the attack, a state machine that plays the caster's motions
 * one after the other. The caster moves to the target with a particle at the place it leaves, strikes, and 5 frames
 * into the strike the damage is applied and a particle starts at the target; then it moves back to its place. Written
 * with the Ego object classes; the init in effect_init.c starts the task. */
#include "shared/battle/attack/leaping_swing_scene.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/api.h"
#include "shared/ego/math/chr_pos2.h"

extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern int g_caster_id;
extern u8 g_target_ids[];
extern EgoIVec g_root_rot;
extern u8 g_ego_visit_mark;
extern EgoChrs g_battle_chrs;
extern EgoChrDrawLocal g_chr_draw;
extern EgoSe g_scene_se;
extern EgoChrAng g_caster_ang;
extern EgoChrPos2Local g_target_pos;
extern EgoVec g_target_part_scale;
extern EgoVec g_caster_btl_pos;
extern EgoStdMat g_target_part_mat;
extern EgoStdMat g_caster_part_mat;
extern EgoNdPart g_target_part;
extern EgoNdPart g_caster_part;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void ego_build_ground_omd_256(void *, EgoVec *, EgoIVec *);
extern void EgoChrPos2_visit_thunk(void *);

extern void MsSetMove(int, int, int, float, int, int, int, float, float, float, float);

struct Oef2Hdr;
extern struct Oef2Hdr *g_effect_oef2;

static __inline__ void call_chrs_init(EgoChrs *obj, EgoNode *parent, int actor, int flags)
{
    struct { EgoChrs *obj; EgoNode *parent; int actor; int flags; } m;
    m.obj = obj;
    m.parent = parent;
    m.actor = actor;
    m.flags = flags;
    EgoChrs_init(&m);
}

static __inline__ void call_chr_draw_init(EgoChrDrawLocal *obj, EgoNode *parent, EgoChrs *chrs, int alpha)
{
    struct { EgoChrDrawLocal *obj; EgoNode *parent; EgoChrs *chrs; int alpha; } m;
    m.obj = obj;
    m.parent = parent;
    m.chrs = chrs;
    m.alpha = alpha;
    EgoChrDraw_init(&m);
}

static __inline__ void call_chr_pos2_init(EgoChrPos2Local *obj, EgoNode *parent, EgoChr *chr)
{
    struct { EgoChrPos2Local *obj; EgoNode *parent; EgoChr *chr; } m;
    m.obj = obj;
    m.parent = parent;
    m.chr = chr;
    EgoChrPos2_init(&m);
}

static __inline__ void call_chr_pos2_visit(EgoChrPos2Local *obj, u8 mark)
{
    struct { EgoChrPos2Local *obj; u8 pad; u8 mark; } m;
    m.obj = obj;
    m.mark = mark;
    EgoChrPos2_visit_thunk(&m);
}

void leaping_swing_scene_task(EgoTaskCall *arg0)
{
    LeapingSwingScene *st = arg0->context;
    EgoChrs *chrs = &g_battle_chrs;

again:
    switch (st->state) {
    case 0: {
        s32 i;
        EgoChrPos2Local *targetPos = &g_target_pos;
        EgoChrAng *casterAng = &g_caster_ang;
        call_chrs_init(chrs, &g_scene_root, g_caster_id, 0x10);
        for (i = 0; i < chrs->count; i++) {
            if (chrs->chrs[i].id == *g_target_ids) {
                st->node = &chrs->chrs[i];
                break;
            }
        }
        for (i = 0; i < chrs->count; i++) {
            ego_chr_set_draw_situation(&chrs->chrs[i], 255);
        }
        call_chr_draw_init(&g_chr_draw, &g_effect_root, chrs, 0xFF);
        call_chr_pos2_init(targetPos, &g_scene_root, st->node);
        targetPos->mode = 0;
        targetPos->off_y_zero = 0;
        call_chr_pos2_visit(targetPos, (g_ego_visit_mark + 2) & 0xFF);
        ego_chr_ang_init(casterAng, &g_scene_root);
        casterAng->chrId = g_caster_id;
        ego_se_init(&g_scene_se, &g_scene_root, &g_root_mat, &targetPos->base, g_effect_oef2, 0);
        ego_build_ground_omd_256(st->sub40, &targetPos->base, &casterAng->base);
        st->state = 10;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }

    case 10:
        MsEffectSetMotion(g_caster_id, 0xB8);
        ego_se_start(&g_scene_se, 0);
        st->state++;
        break;

    case 11:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            EgoStdMat *casterMat = &g_caster_part_mat;
            EgoVec *casterPos = &g_caster_btl_pos;
            EgoNdPart *casterPart = &g_caster_part;
            EgoVec *casterScale;
            EgoNode *sceneRoot;
            int r = MsEffectSetMotion(g_caster_id, 0xB9);
            float f1 = 1.0f;
            MsSetMove(g_caster_id, 2, st->node->id,
                      0.0f, r, 0, 0, 0.0f, f1, 0.0f, 0.0f);
            casterScale = casterPos - 1;
            sceneRoot = &g_scene_root;
            ego_vec_init(casterPos, sceneRoot);
            MsGetChrBtlPos(g_caster_id, &casterPos->v.x);
            casterPos->v.w = f1;
            ego_vec_init(casterScale, sceneRoot);
            casterScale->v.x = f1;
            casterScale->v.y = f1;
            casterScale->v.z = f1;
            casterScale->v.w = f1;
            ego_std_mat_init(casterMat, sceneRoot, &g_root_mat, casterPos, &g_root_rot, casterScale);
            casterMat->order = 1;
            ego_part_init(casterPart, &g_effect_root, casterMat, g_particle_cfg, &g_particle_heap_mgr, 1);
            st->state++;
        }
        break;

    case 12:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            st->state = 20;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 20:
        MsEffectSetMotion(g_caster_id, 0xBA);
        st->counter2C = 0;
        st->state++;
        break;

    case 21:
        if (st->counter2C >= 5) {
            EgoVec *targetScale = &g_target_part_scale;
            EgoNode *sceneRoot = &g_scene_root;
            EgoStdMat *targetMat = &g_target_part_mat;
            EgoChrPos2Local *targetPos = &g_target_pos;
            EgoNdPart *targetPart = &g_target_part;
            EgoChrAng *casterAng = &g_caster_ang;
            ego_vec_init(targetScale, sceneRoot);
            {
                float f1 = 1.0f;
                targetScale->v.x = f1;
                targetScale->v.y = f1;
                targetScale->v.z = f1;
                targetScale->v.w = 0.08f;
                ego_std_mat_init(targetMat, sceneRoot, &g_root_mat, &targetPos->base, &casterAng->base, targetScale);
            }
            targetMat->order = 1;
            ego_part_init(targetPart, &g_effect_root, targetMat, g_particle_cfg, &g_particle_heap_mgr, 0);
            MsSetDamage(g_caster_id, -5, 0);
            st->state++;
        }
        break;

    case 22:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            st->state = 30;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 30:
        {
            int r = MsEffectSetMotion(g_caster_id, 0xBB);
            MsSetMove(g_caster_id, 1, st->node->id,
                      0.0f, r, 0, 0, 0.0f, 1.0f, 0.0f, 0.0f);
        }
        st->state++;
        break;

    case 31:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            MsEffectSetMotion(g_caster_id, 0xBC);
            st->state++;
        }
        break;

    case 32:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            MsEffectEndMotion(g_caster_id, 0);
            st->state = 10000;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        if (g_target_part.flags & 4) {
            EgoChrDrawLocal *detach = &g_chr_draw;
            EgoChrDraw_mark_done(&detach);
            MsEffectEndMotion(g_caster_id, 0);
            ego_task_unlink(arg0->task);
        }
        break;
    }

    st->counter2C++;
}
