/* Effect 09197 (Pain): Main task of the scene, a state machine timed in seconds. The caster plays its motion with a
 * screen blur in front of a slightly dimmed background; particles start at 2.2 seconds. After 5 seconds the
 * background goes almost black and sprites fly out from the caster. At 5.2 seconds a second particle effect appears
 * on the first target, damage goes to all targets and the background comes back. The task ends with the motion. */
#include "ego_objects.h"
#include "anchor_emitter.h"
#include "ovl_resident.h"
#include "ffx/oef2.h"

typedef struct {
    EgoTask task;
    u32 state;
    float elapsed;
    float phaseTime;
    u8 pad24[0x04];
    int frames;
} PainScene;

typedef struct {
    EgoNode node;
    u8 pad1C[0x04];
    float current[4];
    float target[4];
    u8 pad40[0x20];
} BgAmbient;

typedef struct {
    EgoNode node;
    u8 pad1C[0x28];
    float scale[3];
} EgoLookAng;

typedef struct {
    SpriteAnchor anchor;
    u8 padE0[0x70];
    struct Chr *chr;
    int bone;
} CasterBoneMat;

extern struct Oef2Hdr *g_effect_oef2;
extern int g_caster_id;
extern u8 g_target_ids;
extern EgoVec g_root_pos;
extern EgoVec g_ego_unit_scale;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoIVec g_scene_rots[];
extern EgoVec g_scene_vecs[];
extern EgoStdMat g_caster_part_mat;
extern EgoStdMat g_target_part_mat;
extern SpriteOrigin g_caster_optpos;
extern EgoChrPos g_target_pos;
extern EgoLookAng g_target_look_ang;
extern EgoNdPart g_caster_part;
extern EgoNdPart g_target_part;
extern CasterBoneMat g_caster_bone_mat;
extern EgoAncBldAnchor g_sprite_burst;
extern BgAmbient g_bg_ambient;
extern ModelLight g_bg_light;
extern BlurNode g_screen_blur;
extern struct Chr *g_caster_chr;
extern EgoSe g_cast_se;
extern EgoSe g_hit_se;
extern EgoSe g_darken_se;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void MsEffectEndMotion(int, int);

extern void EgoLookAng_init(void *);
extern void EgdBlur_init(void *);
extern void EgdBlur_free(void *);
extern void EgoBgAmb_init(void *);
extern void EgoBgAmb_cleanup(void *);
extern void EgoBgAmb_detach_thunk(void *);
extern void EgoBgAmb_start_fade(void *);
extern void EgoBgVal_restore_thunk(void *);
extern void EgoBgVal_detach_thunk(void *);
extern void EgoOptpos_init(void *);

static __inline__ void call_optpos_init(SpriteOrigin *obj, EgoNode *parent, struct Chr *chr, int optpos)
{
    struct { SpriteOrigin *obj; EgoNode *parent; struct Chr *chr; int optpos; } m;
    m.obj = obj;
    m.parent = parent;
    m.chr = chr;
    m.optpos = optpos;
    EgoOptpos_init(&m);
}

static __inline__ void call_bgamb_init(BgAmbient *obj, EgoNode *parent)
{
    struct { BgAmbient *obj; EgoNode *parent; } m;
    m.obj = obj;
    m.parent = parent;
    EgoBgAmb_init(&m);
}

static __inline__ void call_bgamb_fade(BgAmbient *obj, int mode, float rate)
{
    struct { BgAmbient *obj; int mode; float rate; } m;
    m.obj = obj;
    m.mode = mode;
    m.rate = rate;
    EgoBgAmb_start_fade(&m);
}

static __inline__ void call_blur_init(BlurNode *obj, EgoNode *parent, SpriteOrigin *pos, EgoStdMat *transform)
{
    struct { BlurNode *obj; EgoNode *parent; SpriteOrigin *pos; EgoStdMat *transform; } m;
    m.obj = obj;
    m.parent = parent;
    m.pos = pos;
    m.transform = transform;
    EgdBlur_init(&m);
}

static __inline__ void call_lookang_init(EgoLookAng *obj, EgoIVec *rot, EgoChrPos *from, SpriteOrigin *to)
{
    struct { EgoLookAng *obj; EgoIVec *rot; EgoChrPos *from; SpriteOrigin *to; } m;
    m.obj = obj;
    m.rot = rot;
    m.from = from;
    m.to = to;
    EgoLookAng_init(&m);
}

static __inline__ void init_anchor(EgoAncBldAnchor *obj, EgoNode *parent, void *storage, int cap, int stride,
                                   SpriteOrigin *origin, SpriteAnchor *xf)
{
    EgoAncBldAnchorInit m;
    m.object = obj;
    m.parent = parent;
    m.storage = storage;
    m.capacity = cap;
    m.stride = stride;
    m.origin = origin;
    m.transform = xf;
    EgoAncBld_init_anchor(&m);
}

static __inline__ void call_egd_blur_free(BlurNode *obj)
{
    BlurNode *m = obj;
    EgdBlur_free(&m);
}

static __inline__ void call_bgval_detach(ModelLight *obj)
{
    ModelLight *m = obj;
    EgoBgVal_detach_thunk(&m);
}

static __inline__ void call_bgval_restore(ModelLight *obj)
{
    ModelLight *m = obj;
    EgoBgVal_restore_thunk(&m);
}

static __inline__ void call_bgamb_detach(BgAmbient *obj)
{
    BgAmbient *m = obj;
    EgoBgAmb_detach_thunk(&m);
}

static __inline__ void call_bgamb_cleanup(BgAmbient *obj)
{
    BgAmbient *m = obj;
    EgoBgAmb_cleanup(&m);
}

void pain_scene_task(EgoTaskCall *arg)
{
    PainScene *ctx = arg->context;

    ctx->elapsed += 1.0f / 30.0f;
    ctx->phaseTime += 1.0f / 30.0f;
    ctx->frames++;

    switch (ctx->state) {
    case 0:
        TkSetVibrateStream(7, 0, op_oef2_a_get(g_effect_oef2, OEF2_TABLE_VIBRATIONS, 0));

        ego_chr_pos_init(&g_target_pos, &g_scene_root);
        g_target_pos.chrId = g_target_ids;
        g_target_pos.b31 |= 1;
        g_caster_chr = MsGetChrHandle(g_caster_id);

        call_optpos_init(&g_caster_optpos, &g_scene_root, g_caster_chr, 2);
        call_bgamb_init(&g_bg_ambient, &g_scene_root);

        g_bg_ambient.current[0] = 128.0f;
        g_bg_ambient.current[1] = 128.0f;
        g_bg_ambient.current[2] = 128.0f;
        g_bg_ambient.current[3] = 128.0f;
        g_bg_ambient.target[0] = 128.0f;
        g_bg_ambient.target[1] = 90.0f;
        g_bg_ambient.target[2] = 90.0f;
        g_bg_ambient.target[3] = 128.0f;
        call_bgamb_fade(&g_bg_ambient, 1, 0.01f);

        ego_bg_val_init(&g_bg_light, &g_scene_root);

        g_bg_light.currentColor[0] = 1.0f;
        g_bg_light.currentColor[1] = 1.0f;
        g_bg_light.currentColor[2] = 1.0f;
        g_bg_light.currentColor[3] = 1.0f;
        g_bg_light.color[0] = 0.75f;
        g_bg_light.color[1] = 0.75f;
        g_bg_light.color[2] = 0.75f;
        g_bg_light.color[3] = 1.0f;
        ego_bg_val_start_fade(&g_bg_light, 1, 0.01f);

        call_blur_init(&g_screen_blur, &g_effect_root, &g_caster_optpos, &g_root_mat);

        g_screen_blur.bufferOffset = 0;
        g_screen_blur.fade.currentColor[0] = 128.0f;
        g_screen_blur.fade.currentColor[1] = 128.0f;
        g_screen_blur.fade.currentColor[2] = 128.0f;
        g_screen_blur.fade.currentColor[3] = 0.0f;
        g_screen_blur.fade.targetColor[0] = 128.0f;
        g_screen_blur.fade.targetColor[1] = 128.0f;
        g_screen_blur.fade.targetColor[2] = 128.0f;
        g_screen_blur.fade.targetColor[3] = 90.0f;
        g_screen_blur.fade.currentScalar = 1.0f;
        g_screen_blur.fade.targetScalar = 0.945f;
        ego_blur_start_fade(&g_screen_blur, 0, 0.01f, 0.01f);

        ctx->state = 10;
        /* fallthrough */
    case 10:
        MsEffectSetMotion(g_caster_id, 0xB8);

        ego_ivec_init(&g_scene_rots[0], &g_scene_root);
        call_lookang_init(&g_target_look_ang, &g_scene_rots[0], &g_target_pos, &g_caster_optpos);

        g_target_look_ang.scale[0] = 1.0f;
        g_target_look_ang.scale[1] = 1.0f;
        g_target_look_ang.scale[2] = 1.0f;

        ego_vec_init(&g_scene_vecs[0], &g_scene_root);

        g_scene_vecs[0].v.x = 1.0f;
        g_scene_vecs[0].v.y = 1.0f;
        g_scene_vecs[0].v.z = 1.0f;
        g_scene_vecs[0].v.w = 0.14f;
        ego_std_mat_init(&g_caster_part_mat, &g_scene_root, &g_root_mat, (EgoVec *)&g_caster_optpos, &g_scene_rots[0],
                         &g_scene_vecs[0]);

        g_caster_part_mat.order = 1;
        ego_se_init(&g_cast_se, &g_scene_root, &g_caster_part_mat, &g_root_pos, g_effect_oef2, 0);
        ego_se_start(&g_cast_se, 0);

        ctx->phaseTime = 0.0f;
        ctx->state = 20;
        /* fallthrough */
    case 20:
        if (ctx->phaseTime < 2.2f) {
            break;
        }
        ego_part_init(&g_caster_part, &g_effect_root, &g_caster_part_mat, g_particle_cfg, &g_particle_heap_mgr, 0);

        ctx->state = 30;
        /* fallthrough */
    case 30:
        if (ctx->phaseTime < 5.0f) {
            break;
        }
        ego_bone_mat_init((EgoBoneMat *)&g_caster_bone_mat, &g_scene_root, &g_root_pos, &g_root_rot, &g_ego_unit_scale);

        g_caster_bone_mat.chr = g_caster_chr;
        g_caster_bone_mat.bone = 14;

        init_anchor(&g_sprite_burst, &g_effect_root, 0, 0, 0, &g_caster_optpos, &g_caster_bone_mat.anchor);

        g_sprite_burst.anims[0] = op_oef2_a_get(g_effect_oef2, 9, 0);
        g_sprite_burst.anims[1] = op_oef2_a_get(g_effect_oef2, 9, 1);
        g_sprite_burst.direction[0] = 0.0f;
        g_sprite_burst.direction[1] = -1.0f;
        g_sprite_burst.direction[2] = -1.0f;
        g_sprite_burst.direction[3] = 1.0f;

        g_bg_light.color[0] = 0.005f;
        g_bg_light.color[1] = 0.005f;
        g_bg_light.color[2] = 0.005f;
        g_bg_light.color[3] = 1.0f;
        ego_bg_val_start_fade(&g_bg_light, 1, 0.7f);

        g_screen_blur.fade.targetColor[3] = 0.0f;
        g_screen_blur.fade.targetScalar = 1.0f;
        ego_blur_start_fade(&g_screen_blur, 1, 0.7f, 0.7f);

        ego_se_init(&g_darken_se, &g_scene_root, &g_caster_part_mat, &g_root_pos, g_effect_oef2, 2);
        ego_se_start(&g_darken_se, 0);

        ctx->state = 40;
        /* fallthrough */
    case 40:
        if (ctx->phaseTime < 5.2f) {
            break;
        }
        ego_ivec_init(&g_scene_rots[1], &g_scene_root);

        g_scene_rots[1].v.x = g_scene_rots[0].v.x + 0x8000;
        g_scene_rots[1].v.y = g_scene_rots[0].v.y;
        g_scene_rots[1].v.z = g_scene_rots[0].v.z;

        ego_vec_init(&g_scene_vecs[1], &g_scene_root);

        g_scene_vecs[1].v.x = 1.0f;
        g_scene_vecs[1].v.y = 1.0f;
        g_scene_vecs[1].v.z = 1.0f;
        g_scene_vecs[1].v.w = 0.23f;

        ego_vec_init(&g_scene_vecs[2], &g_scene_root);

        Ch_OptposGet(MsGetChrHandle(g_target_ids), 0x11, &g_scene_vecs[2].v);
        g_scene_vecs[2].v.w = 1.0f;

        ego_std_mat_init(&g_target_part_mat, &g_scene_root, &g_root_mat, &g_scene_vecs[2], &g_scene_rots[1],
                         &g_scene_vecs[1]);

        g_target_part_mat.order = 1;

        ego_part_init(&g_target_part, &g_effect_root, &g_target_part_mat, g_particle_cfg, &g_particle_heap_mgr, 1);

        TkSetVibrateStream(7, 1, op_oef2_a_get(g_effect_oef2, OEF2_TABLE_VIBRATIONS, 0));

        ego_se_init(&g_hit_se, &g_scene_root, &g_target_part_mat, &g_root_pos, g_effect_oef2, 1);
        ego_se_start(&g_hit_se, 0);

        MsSetDamage(g_caster_id, -5, 0);

        {
            ModelLight *light = &g_bg_light;
            light->color[0] = 1.0f;
            light->color[1] = 1.0f;
            light->color[2] = 1.0f;
            ego_bg_val_start_fade_with_threshold(light, 0, 0.02f, 0.999f);
        }

        g_bg_ambient.target[0] = 128.0f;
        g_bg_ambient.target[1] = 128.0f;
        g_bg_ambient.target[2] = 128.0f;
        call_bgamb_fade(&g_bg_ambient, 0, 0.02f);

        ctx->state++;
        /* fallthrough */
    case 41:
        if (MsEffectCheckMotion(g_caster_id) == 0) {
            break;
        }
        MsEffectEndMotion(g_caster_id, 0);
        /* fallthrough */
    case 10000:
        ego_node_detach(&g_screen_blur.node);
        call_egd_blur_free(&g_screen_blur);
        call_bgval_detach(&g_bg_light);
        call_bgval_restore(&g_bg_light);
        call_bgamb_detach(&g_bg_ambient);
        call_bgamb_cleanup(&g_bg_ambient);
        ego_task_unlink(arg->task);
        break;
    }
}
