/* Effect 09197 (Pain): Main task of the scene, a state machine timed in seconds. The caster plays its motion with a
 * screen blur in front of a slightly dimmed background; particles start at 2.2 seconds. After 5 seconds the
 * background goes almost black and sprites fly out from the caster. At 5.2 seconds a second particle effect appears
 * on the first target, damage goes to all targets and the background comes back. The task ends with the motion. */
#include "ego_init.h"
#include "anchor_emitter.h"

#include "ovl_resident.h"
#include "ffx/oef2.h"
typedef struct {
    u8 pad00[0x18];
    u32 state;
    float f1C;
    float f20;
    u8 pad24[0x04];
    int w28;
} Ctx9308;

typedef struct {
    EgoTask *p00;
    Ctx9308 *ctx;
} Arg9308;

typedef struct {
    u8 pad00[0x30];
    u8 b30;
    u8 b31;
} ObjEE0;

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    u8 pad40[0x20];
    float f60;
    float f64;
    u8 pad68[0x10];
    u8 b78;
} ObjFade;

typedef struct {
    u8 pad00[0x44];
    float f44;
    float f48;
    float f4C;
} ObjF20;

typedef struct {
    u8 pad00[0x20];
    union {
        int i[4];
        float f[4];
    } v20_09197_9308;
} Elem30;

typedef struct {
    u8 pad00[0x14C];
    u8 b14C;
    u8 pad14D[3];
} Obj150;

typedef struct {
    SpriteAnchor anchor;
    u8 padE0[0x70];
    void *w150;
    int w154;
} Obj1180;

typedef struct {
    void *p00;
    void *p04;
} Cmd2_09197_9308;

typedef struct {
    void *p00;
    int w04;
    float f08;
    float f0C;
} Cmd4F;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    void *p0C;
    void *p10;
    void *p14;
} Cmd6_09197_9308;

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
extern ObjEE0 g_target_pos;
extern ObjF20 g_target_look_ang;
extern EgoNdPart g_caster_part;
extern EgoNdPart g_target_part;
extern Obj1180 g_caster_bone_mat;
extern EgoAncBldAnchor g_sprite_burst;
extern ObjFade g_bg_ambient;
extern ObjFade g_bg_light;
extern ObjFade g_screen_blur;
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
extern void EgoNode_detach(void *);
extern void ego_color_scalar_fade_start(void *);
extern void EgoBgAmb_init(void *);
extern void EgoBgAmb_cleanup(void *);
extern void EgoBgAmb_detach_thunk(void *);
extern void EgoBgAmb_start_fade(void *);
extern void EgoBgVal_init(void *);
extern void EgoBgVal_restore_thunk(void *);
extern void EgoBgVal_detach_thunk(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void func_01B0DC00(void *);
extern void EgoOptpos_init(void *);

static __inline__ void call_dc00(void *a0, void *a1) { Cmd2_09197_9308 m; m.p00 = a0; m.p04 = a1; func_01B0DC00(&m); }
static __inline__ void call_optpos(void *a0, void *a1, void *a2, void *a3) { struct { void *a, *b, *c, *d; } m; m.a = a0; m.b = a1; m.c = a2; m.d = a3; EgoOptpos_init(&m); }
static __inline__ void call_bgamb_init(void *a0, void *a1) { Cmd2_09197_9308 m; m.p00 = a0; m.p04 = a1; EgoBgAmb_init(&m); }
static __inline__ void call_bgamb_fade(void *a0, int w04, float f08) { struct { void *p00; int w04; float f08; } m; m.p00 = a0; m.w04 = w04; m.f08 = f08; EgoBgAmb_start_fade(&m); }
static __inline__ void call_ca78(void *a0, void *a1) { Cmd2_09197_9308 m; m.p00 = a0; m.p04 = a1; EgoBgVal_init(&m); }
static __inline__ void call_bgval_fade(void *a0, int w04, float f08) { struct { void *p00; int w04; float f08; } m; m.p00 = a0; m.w04 = w04; m.f08 = f08; EgoBgVal_start_fade(&m); }
static __inline__ void call_bgval_fade_t(void *a0, int w04, float f08, float f0C) { Cmd4F m; m.p00 = a0; m.w04 = w04; m.f08 = f08; m.f0C = f0C; EgoBgVal_start_fade_with_threshold(&m); }
static __inline__ void call_blur_init(void *a0, void *a1, void *a2, void *a3) { struct { void *a, *b, *c, *d; } m; m.a = a0; m.b = a1; m.c = a2; m.d = a3; EgdBlur_init(&m); }
static __inline__ void call_scalar_fade(void *a0, int w04, float f08, float f0C) { Cmd4F m; m.p00 = a0; m.w04 = w04; m.f08 = f08; m.f0C = f0C; ego_color_scalar_fade_start(&m); }
static __inline__ void call_lookang(void *a0, void *a1, void *a2, void *a3) { struct { void *a, *b, *c, *d; } m; m.a = a0; m.b = a1; m.c = a2; m.d = a3; EgoLookAng_init(&m); }

static __inline__ void init_anchor(EgoAncBldAnchor *obj, EgoNode *parent, void *storage, int cap, int stride, SpriteOrigin *origin, SpriteAnchor *xf)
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

void pain_scene_task(Arg9308 *arg)
{
    void *p30;
    void *p34;
    void *p38;
    void *p3C;
    void *p40;
    void *p44;
    void *p48;
    Ctx9308 *ctx = arg->ctx;

    ctx->f1C += 1.0f / 30.0f;
    ctx->f20 += 1.0f / 30.0f;
    ctx->w28++;

    switch (ctx->state) {
    case 0:
        TkSetVibrateStream(7, 0, op_oef2_a_get(g_effect_oef2, OEF2_TABLE_VIBRATIONS, 0));

        call_dc00(&g_target_pos, &g_scene_root);

        g_target_pos.b30 = g_target_ids;
        g_target_pos.b31 |= 1;
        g_caster_chr = MsGetChrHandle(g_caster_id);

        call_optpos(&g_caster_optpos, &g_scene_root, g_caster_chr, (void *)2);
        call_bgamb_init(&g_bg_ambient, &g_scene_root);

        g_bg_ambient.f20 = 128.0f;
        g_bg_ambient.f24 = 128.0f;
        g_bg_ambient.f28 = 128.0f;
        g_bg_ambient.f2C = 128.0f;
        g_bg_ambient.f30 = 128.0f;
        g_bg_ambient.f34 = 90.0f;
        g_bg_ambient.f38 = 90.0f;
        g_bg_ambient.f3C = 128.0f;
        call_bgamb_fade(&g_bg_ambient, 1, 0.01f);

        call_ca78(&g_bg_light, &g_scene_root);

        g_bg_light.f20 = 1.0f;
        g_bg_light.f24 = 1.0f;
        g_bg_light.f28 = 1.0f;
        g_bg_light.f2C = 1.0f;
        g_bg_light.f30 = 0.75f;
        g_bg_light.f34 = 0.75f;
        g_bg_light.f38 = 0.75f;
        g_bg_light.f3C = 1.0f;
        call_bgval_fade(&g_bg_light, 1, 0.01f);

        call_blur_init(&g_screen_blur, &g_effect_root, &g_caster_optpos, &g_root_mat);

        g_screen_blur.b78 = 0;
        g_screen_blur.f20 = 128.0f;
        g_screen_blur.f24 = 128.0f;
        g_screen_blur.f28 = 128.0f;
        g_screen_blur.f2C = 0.0f;
        g_screen_blur.f30 = 128.0f;
        g_screen_blur.f34 = 128.0f;
        g_screen_blur.f38 = 128.0f;
        g_screen_blur.f3C = 90.0f;
        g_screen_blur.f60 = 1.0f;
        g_screen_blur.f64 = 0.945f;
        call_scalar_fade(&g_screen_blur, 0, 0.01f, 0.01f);

        ctx->state = 10;
        /* fallthrough */
    case 10:
        MsEffectSetMotion(g_caster_id, 0xB8);

        ego_ivec_init(&g_scene_rots[0], &g_scene_root);
        call_lookang(&g_target_look_ang, &g_scene_rots[0], &g_target_pos, &g_caster_optpos);

        g_target_look_ang.f44 = 1.0f;
        g_target_look_ang.f48 = 1.0f;
        g_target_look_ang.f4C = 1.0f;

        ego_vec_init(&g_scene_vecs[0], &g_scene_root);

        g_scene_vecs[0].v.x = 1.0f;
        g_scene_vecs[0].v.y = 1.0f;
        g_scene_vecs[0].v.z = 1.0f;
        g_scene_vecs[0].v.w = 0.14f;
        ego_std_mat_init(&g_caster_part_mat, &g_scene_root, &g_root_mat, (EgoVec *)&g_caster_optpos, &g_scene_rots[0], &g_scene_vecs[0]);

        g_caster_part_mat.order = 1;
        ego_se_init(&g_cast_se, &g_scene_root, &g_caster_part_mat, &g_root_pos, g_effect_oef2, 0);
        ego_se_start(&g_cast_se, 0);

        ctx->f20 = 0.0f;
        ctx->state = 20;
        /* fallthrough */
    case 20:
        if (ctx->f20 < 2.2f) {
            break;
        }
        ego_part_init(&g_caster_part, &g_effect_root, &g_caster_part_mat, g_particle_cfg, &g_particle_heap_mgr, 0);

        ctx->state = 30;
        /* fallthrough */
    case 30:
        if (ctx->f20 < 5.0f) {
            break;
        }
        ego_bone_mat_init((EgoBoneMat *)&g_caster_bone_mat, &g_scene_root, &g_root_pos, &g_root_rot, &g_ego_unit_scale);

        g_caster_bone_mat.w150 = g_caster_chr;
        g_caster_bone_mat.w154 = 14;

        init_anchor(&g_sprite_burst, &g_effect_root, 0, 0, 0, &g_caster_optpos, &g_caster_bone_mat.anchor);

        g_sprite_burst.anims[0] = op_oef2_a_get(g_effect_oef2, 9, 0);
        g_sprite_burst.anims[1] = op_oef2_a_get(g_effect_oef2, 9, 1);
        g_sprite_burst.direction[0] = 0.0f;
        g_sprite_burst.direction[1] = -1.0f;
        g_sprite_burst.direction[2] = -1.0f;
        g_sprite_burst.direction[3] = 1.0f;

        g_bg_light.f30 = 0.005f;
        g_bg_light.f34 = 0.005f;
        g_bg_light.f38 = 0.005f;
        g_bg_light.f3C = 1.0f;
        call_bgval_fade(&g_bg_light, 1, 0.7f);

        g_screen_blur.f3C = 0.0f;
        g_screen_blur.f64 = 1.0f;
        call_scalar_fade(&g_screen_blur, 1, 0.7f, 0.7f);

        ego_se_init(&g_darken_se, &g_scene_root, &g_caster_part_mat, &g_root_pos, g_effect_oef2, 2);
        ego_se_start(&g_darken_se, 0);

        ctx->state = 40;
        /* fallthrough */
    case 40:
        if (ctx->f20 < 5.2f) {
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

        ego_std_mat_init(&g_target_part_mat, &g_scene_root, &g_root_mat, &g_scene_vecs[2], &g_scene_rots[1], &g_scene_vecs[1]);

        g_target_part_mat.order = 1;

        ego_part_init(&g_target_part, &g_effect_root, &g_target_part_mat, g_particle_cfg, &g_particle_heap_mgr, 1);

        TkSetVibrateStream(7, 1, op_oef2_a_get(g_effect_oef2, OEF2_TABLE_VIBRATIONS, 0));

        ego_se_init(&g_hit_se, &g_scene_root, &g_target_part_mat, &g_root_pos, g_effect_oef2, 1);
        ego_se_start(&g_hit_se, 0);

        MsSetDamage(g_caster_id, -5, 0);

        {
            ObjFade *f33b0 = &g_bg_light;
            f33b0->f30 = 1.0f;
            f33b0->f34 = 1.0f;
            f33b0->f38 = 1.0f;
            call_bgval_fade_t(f33b0, 0, 0.02f, 0.999f);
        }

        g_bg_ambient.f30 = 128.0f;
        g_bg_ambient.f34 = 128.0f;
        g_bg_ambient.f38 = 128.0f;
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
        p30 = &g_screen_blur;
        EgoNode_detach(&p30);
        p34 = &g_screen_blur;
        EgdBlur_free(&p34);
        p38 = &g_bg_light;
        EgoBgVal_detach_thunk(&p38);
        p3C = &g_bg_light;
        EgoBgVal_restore_thunk(&p3C);
        p40 = &g_bg_ambient;
        EgoBgAmb_detach_thunk(&p40);
        p44 = &g_bg_ambient;
        EgoBgAmb_cleanup(&p44);
        p48 = arg->p00;
        EgoListItm_unlink(&p48);
        break;
    }
}
