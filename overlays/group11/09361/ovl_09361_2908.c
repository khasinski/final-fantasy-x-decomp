/* Effect 09361 (Cross Cleave): the scene task, a state machine run once per frame. It dims the map and plays the
 * attack motion of the caster, then starts two crossed slash particles with sounds. A direction then turns around the
 * caster; each target it reaches gets a hit particle and its damage. When all are hit, or after 30 frames, the map
 * becomes bright again and the scene waits for the motion to end. */
/* EE Battle-Effect Overlay: group 0x11, file 09361
 * .text: 0x01B02908..0x01B03378 (1 function, 2668B).
 */
#include "ffx/oef2.h"
#include "ego_tgts.h"
#include "model_light_fade.h"
#include "ovl_resident.h"
#include "ego_api.h"
#include "ego_objects.h"

typedef struct {
    EgoTask task;           /* 0x00 */
    unsigned int state;     /* 0x18 */
    u8 pad1C[0x0C];
    int w28;                /* 0x28 */
    int frame;              /* 0x2C */
    int flags[8];           /* 0x30 */
} CrossCleaveScene;

extern struct Oef2Hdr *g_effect_oef2;
extern int g_effect_id;
extern int g_caster_id;
extern EgoVec g_root_pos;
extern EgoVec g_ego_unit_scale;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoTgts g_target_group;
extern EgoIVec g_hit_sweep_rot;
extern EgoIVec g_caster_rot;
extern EgoIVec g_slash_rots[2];
extern EgoIVec g_target_hit_rots[3];
extern EgoChr g_caster_ego_chr;
extern EgoVec g_caster_pos_vecs[2];
extern EgoVec g_slash_vecs[2][2];
extern EgoVec g_target_hit_pos_vecs[3];
extern EgoVec g_target_hit_scales[3];
extern EgoStdMat g_scene_mats[4];
extern EgoStdMat g_target_hit_mats[3];
extern EgoNdPart g_slash_parts[2];
extern EgoNdPart g_target_hit_parts[3];
extern ModelLight g_bg_light;
extern EgoSe g_motion_start_se;
extern EgoSe g_pre_slash_se;
extern EgoSe g_slash_ses[2];
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern float sceVu0InnerProduct(float *, float *);

static __inline__ void call_bg_val_init(ModelLight *light, EgoNode *parent)
{
    ModelLightInit m;
    m.object = light;
    m.parent = parent;
    EgoBgVal_init(&m);
}

static __inline__ void call_bg_val_start_fade(ModelLight *light, int mode, float rate)
{
    LightFadeSetup m;
    m.object = light;
    m.mode = mode;
    m.rate = rate;
    EgoBgVal_start_fade(&m);
}

static __inline__ void call_bg_val_start_fade_threshold(ModelLight *light, int mode, float rate, float threshold)
{
    LightFadeWithThreshold m;
    m.fade.object = light;
    m.fade.mode = mode;
    m.fade.rate = rate;
    m.endThreshold = threshold;
    EgoBgVal_start_fade_with_threshold(&m);
}

static __inline__ void call_chr_play_motion(EgoChr *chr, int motion)
{
    struct { EgoChr *chr; int motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion_thunk(&m);
}

static __inline__ int call_chr_check_motion(EgoChr *chr)
{
    struct { EgoChr *chr; int done; } m;
    m.chr = chr;
    EgoChr_check_motion_thunk(&m);
    return m.done;
}

static __inline__ void call_chr_get_yaw16_to_pos(EgoChr *chr, EgoInt4 *angles, EgoFloat4 *origin)
{
    struct { EgoChr *chr; EgoInt4 *angles; EgoFloat4 *origin; } m;
    m.chr = chr;
    m.angles = angles;
    m.origin = origin;
    EgoChr_get_yaw16_to_pos_thunk(&m);
}

static __inline__ void call_chr_get_center_pos(EgoChr *chr, EgoFloat4 *out)
{
    EgoChrQuery m;
    m.chr = chr;
    m.out = out;
    EgoChr_get_center_pos_thunk(&m);
}

void cross_cleave_scene_task(EgoTaskCall *arg)
{
    CrossCleaveScene *ctx = (CrossCleaveScene *)arg->context;
    EgoTgts *tgts = &g_target_group;
    EgoIVec *hitRots = g_target_hit_rots;
    EgoVec *hitPos = g_target_hit_pos_vecs;
    EgoVec *hitScale = g_target_hit_scales;
    EgoStdMat *hitMats = g_target_hit_mats;
    EgoNdPart *hitParts = g_target_hit_parts;
    EgoIVec *spinRot = &g_caster_rot - 1;
    float *mA0 = &g_scene_mats[0].mA0[0].x;
    float v0[4];
    float v1[4];
    int i;

top:
    switch (ctx->state) {
    case 0: {
        float one = 1.0f;
        ego_tgts_init(&g_target_group, &g_scene_root, g_effect_id, 0, 1);
        ego_chr_init(&g_caster_ego_chr, &g_scene_root, g_caster_id, 0);
        call_bg_val_init(&g_bg_light, &g_effect_root);
        ego_vec_init(&g_caster_pos_vecs[1], &g_scene_root);
        ego_chr_get_ground_pos(&g_caster_ego_chr, &g_caster_pos_vecs[1].v);
        g_caster_pos_vecs[1].v.y -= 0.2f;
        g_caster_pos_vecs[1].v.w = one;
        ego_ivec_init(&g_caster_rot, &g_scene_root);
        ego_chr_get_yaw16(&g_caster_ego_chr, &g_caster_rot.v);
        ego_std_mat_init(&g_scene_mats[1], &g_scene_root, &g_root_mat, &g_caster_pos_vecs[1], &g_caster_rot, &g_ego_unit_scale);
        g_bg_light.factors[0] = g_bg_light.color[1] = g_bg_light.color[2] = g_bg_light.factors[1] = g_bg_light.factors[2] = 0.5f;
        g_bg_light.color[0] = 0.5f;
        g_bg_light.color[3] = g_bg_light.factors[3] = one;
        call_bg_val_start_fade(&g_bg_light, 0, 0.03f);
        ctx->state = 10;
        break;
    }

    case 10: {
        EgoSe *se;
        call_chr_play_motion(&g_caster_ego_chr, 0xB2);
        se = &g_motion_start_se;
        ego_vec_init(&g_caster_pos_vecs[0], &g_scene_root);
        ego_chr_get_pos(&g_caster_ego_chr, &g_caster_pos_vecs[0].v);
        g_caster_pos_vecs[0].v.w = 1.0f;
        ego_se_init(se, &g_scene_root, &g_root_mat, &g_caster_pos_vecs[0], g_effect_oef2, 0);
        ego_se_start(se, 0);
        ctx->frame = 0;
        ctx->state++;
        break;
    }

    case 11:
        if (ctx->frame < 190) {
            break;
        }
        ego_se_init(&g_pre_slash_se, &g_scene_root, &g_root_mat, &g_root_pos, g_effect_oef2, 1);
        ego_se_start(&g_pre_slash_se, 0);
        ctx->state++;
        break;

    case 12:
        if (ctx->frame < 200) {
            break;
        }
        {
            EgoNdPart *slashParts = g_slash_parts;
            EgoStdMat *slashMats = &g_scene_mats[2];
            EgoVec (*slashVecs)[2] = g_slash_vecs;
            EgoIVec *r = g_slash_rots;
            for (i = 0; i < 2; i++) {
                EgoSe *se;
                ego_vec_init(&slashVecs[0][i], &g_scene_root);
                slashVecs[0][i].v.x = 50.0f - (float)i * 100.0f;
                slashVecs[0][i].v.y = -5.0f;
                slashVecs[0][i].v.z = -50.0f;
                slashVecs[0][i].v.w = 1.0f;
                ego_vec_init(&slashVecs[1][i], &g_scene_root);
                slashVecs[1][i].v.x = 1.0f;
                slashVecs[1][i].v.y = 1.0f;
                slashVecs[1][i].v.z = -1.0f;
                slashVecs[1][i].v.w = 0.15f;
                ego_ivec_init(&r[i], &g_scene_root);
                r[i].v.x = 0;
                r[i].v.y = 0x4000;
                r[i].v.z = 0;
                ego_std_mat_init(&slashMats[i], &g_scene_root, &g_scene_mats[1], &slashVecs[0][i], &r[i], &slashVecs[1][i]);
                slashMats[i].order = 1;
                ego_part_init(&slashParts[i], &g_effect_root, &slashMats[i], g_particle_cfg, &g_particle_heap_mgr, 1);
                se = &g_slash_ses[i];
                ego_se_init(se, &g_scene_root, &slashMats[i], &g_root_pos, g_effect_oef2, 2);
                ego_se_start(se, 0);
            }
            r[0].v.y += 0x2000;
            r[1].v.y -= 0x2000;
            for (i = 0; i < tgts->count; i++) {
                ctx->flags[i] = 1;
            }
        }
        ego_ivec_init(&g_hit_sweep_rot, &g_scene_root);
        g_hit_sweep_rot.v.x = 0;
        g_hit_sweep_rot.v.y = 0;
        g_hit_sweep_rot.v.z = 0;
        ego_std_mat_init(&g_scene_mats[0], &g_scene_root, &g_scene_mats[1], &g_root_pos, &g_hit_sweep_rot, &g_ego_unit_scale);
        g_scene_mats[0].order = 1;
        ctx->frame = 0;
        ctx->state++;
        break;

    case 13:
        if (ctx->frame < 10) {
            break;
        }
        ctx->w28 = 0;
        ctx->state++;
        ctx->frame = 0;
        break;

    case 14: {
        int any_alive = 0;
        {
            register int cnt14 __asm__("$3") = tgts->count; /* DEBT(REG): pin to match ee-gcc register allocation */
            i = 0;
            if (cnt14 > 0) {
                do {
                    ego_chr_get_ground_pos(&tgts->chrs[i], (EgoFloat4 *)v0);
                    sceVu0SubVector(v0, v0, &g_caster_pos_vecs[1].v.x);
                    sceVu0Normalize(v0, v0);
                    sceVu0Normalize(v1, mA0);
                    if (ctx->flags[i] != 0) {
                        if (sceVu0InnerProduct(v0, v1) <= -0.9f) {
                            ego_ivec_init(&hitRots[i], &g_scene_root);
                            call_chr_get_yaw16_to_pos(&tgts->chrs[i], &hitRots[i].v, &g_caster_pos_vecs[1].v);
                            hitRots[i].v.y -= 0x2000;
                            ego_vec_init(&hitPos[i], &g_scene_root);
                            call_chr_get_center_pos(&tgts->chrs[i], &hitPos[i].v);
                            hitPos[i].v.w = 1.0f;
                            ego_vec_init(&hitScale[i], &g_scene_root);
                            hitScale[i].v.x = 1.0f;
                            hitScale[i].v.y = 1.0f;
                            hitScale[i].v.z = 1.0f;
                            hitScale[i].v.w = 0.1f;
                            ego_std_mat_init(&hitMats[i], &g_scene_root, &g_root_mat, &hitPos[i], &hitRots[i], &hitScale[i]);
                            hitMats[i].order = 1;
                            ego_part_init(&hitParts[i], &g_effect_root, &hitMats[i], g_particle_cfg, &g_particle_heap_mgr, 0);
                            MsSetDamage(g_caster_id, tgts->chrs[i].id, 0);
                            ctx->flags[i] = 0;
                        }
                    }
                    any_alive |= ctx->flags[i];
                    i++;
                } while (i < tgts->count);
            }
        }
        if (any_alive == 0 || ctx->frame >= 30) {
            g_bg_light.factors[2] = 1.0f;
            g_bg_light.factors[1] = 1.0f;
            g_bg_light.factors[0] = 1.0f;
            g_bg_light.color[2] = 1.0f;
            g_bg_light.color[1] = 1.0f;
            g_bg_light.color[0] = 1.0f;
            call_bg_val_start_fade_threshold(&g_bg_light, 0, 0.02f, 1.0f);
            ctx->state++;
        }
        spinRot->v.y -= 0x1000;
        break;
    }

    case 15:
        if (call_chr_check_motion(&g_caster_ego_chr) != 0) {
            ctx->state = 10000;
            goto top; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        ego_chr_detach(&g_caster_ego_chr);
        ego_chr_restore(&g_caster_ego_chr);
        ego_task_unlink(arg->task);
        break;
    }

    ctx->frame++;
}
