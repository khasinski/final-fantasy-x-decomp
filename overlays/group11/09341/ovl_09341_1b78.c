/* PAL 0x01B01B78, container 09341. Effect state dispatcher. */
struct Oef2Hdr;
#include "ego_init.h"
#include "ovl_resident.h"

typedef struct {
    EgoTask task;
    u32 state; /* 0x18 */
    u8 pad1C[0x0C];
    s32 timer; /* 0x28 */
} OvlObj1B78;

typedef struct {
    EgoNode node;
    u8 pad1C[4];
    EgoFloat4 color0; /* 0x20 */
    EgoFloat4 color1; /* 0x30 */
} EgoFlash;

typedef struct {
    EgoVec base;
    u8 pad30[0x14];
    u8 b44;
    u8 pad45[0x0B];
} EgoChrVec;

typedef struct { u8 pad[0xC0]; } EgoChrOvr;
typedef struct { u8 pad[0x20]; } EgoChrMat2;

extern struct Oef2Hdr *g_effect_oef2;
extern EgoVec g_ego_unit_scale;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern void *g_monster_mdc;
extern EgoFlash g_screen_flash;
extern EgoChr g_monster_ego_chr;
extern EgoChrVec g_monster_pos;
extern EgoVec g_part_vecs[3];
extern EgoStdMat g_part_mats[3];
extern EgoNdPart g_scene_parts[2];
extern EgoSe g_scene_se;
extern EgoIVec g_monster_rot;
extern EgoChrOvr g_monster_chr_ovr;
extern EgoChrMat2 g_monster_mat;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void EgoChrMat2_init(void *);
extern void EgoChrOvr_set_fade_range(void *);
extern void EgoChrOvr_build_mdc(void *);
extern void EgoChrOvr_set_tex_mode(void *);
extern void EgoChrOvr_set_blend_params(void *);
extern void EgoChrOvr_start_alpha_fade(void *);
extern void EgoChrOvr_enable(void *);
extern void EgoChrOvr_init(void *);
extern void EgoFlash_init(void *);
extern void EgoFlash_start_fade_and_detach(void *);
extern void EgoChr_set_draw_en_effect_thunk(void *);
extern void EgoChr_check_motion_thunk(void *);
extern void EgoChr_play_motion_thunk(void *);
extern void func_01B050C0(void *);
extern void EgoChrPos2_init(void *);

static __inline__ void call_4798(EgoChr *chr, s32 v)
{
    struct { EgoChr *chr; s32 v; } m;
    m.chr = chr;
    m.v = v;
    EgoChr_set_draw_en_effect_thunk(&m);
}

static __inline__ void call_4bc0(EgoChr *chr, u32 motion)
{
    struct { EgoChr *chr; u32 motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion_thunk(&m);
}

static __inline__ void call_50c0(EgoChr *chr)
{
    EgoChr *m = chr;
    func_01B050C0(&m);
}

static __inline__ void call_8290(EgoChrVec *vec, EgoNode *parent, EgoChr *chr)
{
    struct { EgoChrVec *vec; EgoNode *parent; EgoChr *chr; } m;
    m.vec = vec;
    m.parent = parent;
    m.chr = chr;
    EgoChrPos2_init(&m);
}

static __inline__ void call_chr_mat2_init(EgoChrMat2 *obj, EgoNode *parent, EgoChr *chr)
{
    struct { EgoChrMat2 *obj; EgoNode *parent; EgoChr *chr; } m;
    m.obj = obj;
    m.parent = parent;
    m.chr = chr;
    EgoChrMat2_init(&m);
}

static __inline__ void call_chr_ovr_init(EgoChrOvr *obj, EgoNode *parent, EgoChr *chr, EgoChrMat2 *mat)
{
    struct { EgoChrOvr *obj; EgoNode *parent; EgoChr *chr; EgoChrMat2 *mat; } m;
    m.obj = obj;
    m.parent = parent;
    m.chr = chr;
    m.mat = mat;
    EgoChrOvr_init(&m);
}

static __inline__ s32 call_chr_ovr_build_mdc(EgoChrOvr *obj, void *buf, u32 texBase, u32 clutBase, s32 mode, void *work,
                                              s32 flags)
{
    struct {
        EgoChrOvr *obj;
        void *buf;
        u32 texBase;
        u32 clutBase;
        s32 mode;
        void *work;
        s32 flags;
        s32 ret;
    } m;
    m.obj = obj;
    m.buf = buf;
    m.texBase = texBase;
    m.clutBase = clutBase;
    m.mode = mode;
    m.work = work;
    m.flags = flags;
    EgoChrOvr_build_mdc(&m);
    return m.ret;
}

static __inline__ void call_chr_ovr_set_tex_mode(EgoChrOvr *obj, s32 mode, void *tex)
{
    struct { EgoChrOvr *obj; s32 mode; void *tex; } m;
    m.obj = obj;
    m.mode = mode;
    m.tex = tex;
    EgoChrOvr_set_tex_mode(&m);
}

static __inline__ void call_chr_ovr_set_blend_params(EgoChrOvr *obj, void *params)
{
    struct { EgoChrOvr *obj; void *params; } m;
    m.obj = obj;
    m.params = params;
    EgoChrOvr_set_blend_params(&m);
}

static __inline__ void call_chr_ovr_enable(EgoChrOvr *obj)
{
    EgoChrOvr *m = obj;
    EgoChrOvr_enable(&m);
}

static __inline__ void call_chr_ovr_set_fade_range(EgoChrOvr *obj, float f04, float f08, float f0C, float f10)
{
    struct { EgoChrOvr *obj; float f04, f08, f0C, f10; } m;
    m.obj = obj;
    m.f04 = f04;
    m.f08 = f08;
    m.f0C = f0C;
    m.f10 = f10;
    EgoChrOvr_set_fade_range(&m);
}

static __inline__ void call_chr_ovr_start_alpha_fade(EgoChrOvr *obj, s32 frames, s32 h08)
{
    struct { EgoChrOvr *obj; s32 frames; s32 h08; } m;
    m.obj = obj;
    m.frames = frames;
    m.h08 = h08;
    EgoChrOvr_start_alpha_fade(&m);
}

static __inline__ void call_flash_init(EgoFlash *obj, EgoNode *parent)
{
    struct { EgoFlash *obj; EgoNode *parent; } m;
    m.obj = obj;
    m.parent = parent;
    EgoFlash_init(&m);
}

static __inline__ void call_flash_start_fade(EgoFlash *obj, float speed, u32 flags)
{
    struct { EgoFlash *obj; float speed; u32 flags; } m;
    m.obj = obj;
    m.speed = speed;
    m.flags = flags;
    EgoFlash_start_fade_and_detach(&m);
}

void ego_chr_ovr_death_scene_task(EgoTaskCall *ctx)
{
    OvlObj1B78 *obj = ctx->context;

again:
    switch (obj->state) {
    case 0: {
        EgoChr *pA60 = &g_monster_ego_chr;
        EgoNode *p9b8 = &g_scene_root;
        EgoChrVec *pB00 = &g_monster_pos;
        EgoChrOvr *p1240 = &g_monster_chr_ovr;
        EgoChrMat2 *p1300 = &g_monster_mat;

        ego_chr_init(pA60, p9b8, 0x14, 1);
        pA60->i70 = 1;
        call_4798(pA60, 0);
        call_chr_mat2_init(p1300, p9b8, pA60);
        call_chr_ovr_init(p1240, &g_effect_root, pA60, p1300);
        call_chr_ovr_build_mdc(p1240, g_monster_mdc, 0x000F0000, 0x000BB800, 1, 0, 1);
        call_chr_ovr_set_tex_mode(p1240, 2, op_oef2_a_get(g_effect_oef2, 2, 6));
        call_chr_ovr_set_blend_params(p1240, op_oef2_a_get(g_effect_oef2, 3, 6));
        call_chr_ovr_enable(p1240);

        call_flash_init(&g_screen_flash, &g_effect_root);
        call_8290(pB00, p9b8, pA60);

        pB00->b44 = 0;
        ego_se_init(&g_scene_se, p9b8, &g_root_mat, &pB00->base, g_effect_oef2, 0);
        ego_se_start(&g_scene_se, 0);

        obj->state = 10;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }

    case 10: {
        call_4bc0(&g_monster_ego_chr, 0x10751051);
        {
            float f255 = 255.0f;
            EgoFlash *pa00 = &g_screen_flash;
            float fz = 0.0f;
            float f128 = 128.0f;
            pa00->color0.z = f255;
            pa00->color0.y = f255;
            pa00->color0.x = f255;
            pa00->color0.w = f128;
            pa00->color1.z = fz;
            pa00->color1.y = fz;
            pa00->color1.x = fz;
            pa00->color1.w = f128;
            call_flash_start_fade(pa00, 0.05f, 1);
        }
        obj->state++;
        break;
    }

    case 11: {
        struct { EgoChr *chr; u32 ret; } m;
        m.chr = &g_monster_ego_chr;
        EgoChr_check_motion_thunk(&m);
        if (m.ret != 0) {
            call_4bc0(&g_monster_ego_chr, 0x10751053);
            obj->state = 20;
            obj->timer = 0;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 20: {
        if (obj->timer >= 20) {
            EgoIVec *p1210 = &g_monster_rot;
            EgoChr *pA60 = &g_monster_ego_chr;
            EgoVec *pBB0 = &g_part_vecs[2];
            EgoStdMat *pBE0 = &g_part_mats[0];
            EgoChrVec *pB00 = &g_monster_pos;
            EgoStdMat *pE80 = &g_part_mats[2];
            EgoVec *pB50 = &g_part_vecs[0];
            EgoNdPart *pFD0 = &g_scene_parts[0];

            ego_ivec_init(p1210, &g_scene_root);
            ego_chr_get_yaw16(pA60, &p1210->v);
            ego_std_mat_init(pE80, &g_scene_root, &g_root_mat, &pB00->base, p1210, &g_ego_unit_scale);

            ego_vec_init(pBB0, &g_scene_root);
            pBB0->v.x = 0.0f;
            pBB0->v.y = -10.0f;
            pBB0->v.z = -10.0f;
            pBB0->v.w = 1.0f;

            ego_vec_init(pB50, &g_scene_root);
            pB50->v.x = 1.0f;
            pB50->v.y = 1.0f;
            pB50->v.z = 1.0f;
            pB50->v.w = 2.0f;

            ego_std_mat_init(pBE0, &g_scene_root, pE80, pBB0, &g_root_rot, pB50);
            ego_part_init(pFD0, &g_effect_root, pBE0, g_particle_cfg, &g_particle_heap_mgr, 0);
            call_chr_ovr_set_fade_range(&g_monster_chr_ovr, 100.0f, 200.0f, -2000.0f, -4.0f);

            obj->timer = 0;
            obj->state++;
        }
        break;
    }

    case 21: {
        if (obj->timer >= 125) {
            EgoVec *pBB0 = &g_part_vecs[2];
            EgoVec *pB80 = &g_part_vecs[1];
            EgoStdMat *pD30 = &g_part_mats[1];
            EgoNdPart *p10D0 = &g_scene_parts[1];
            EgoStdMat *pE80 = &g_part_mats[2];

            ego_vec_init(pB80, &g_scene_root);
            pB80->v.x = 1.0f;
            pB80->v.y = 1.0f;
            pB80->v.z = 1.0f;
            pB80->v.w = 0.325f;

            ego_std_mat_init(pD30, &g_scene_root, pE80, pBB0, &g_root_rot, pB80);
            ego_part_init(p10D0, &g_effect_root, pD30, g_particle_cfg, &g_particle_heap_mgr, 1);
            call_chr_ovr_start_alpha_fade(&g_monster_chr_ovr, 0x78, 0x10);
            obj->state++;
        }
        break;
    }

    case 22: {
        struct { EgoChr *chr; u32 ret; } m;
        m.chr = &g_monster_ego_chr;
        EgoChr_check_motion_thunk(&m);
        if (m.ret != 0) {
            call_4bc0(&g_monster_ego_chr, 0x10751054);
            obj->state++;
        }
        break;
    }

    case 23:
        if (obj->timer >= 210) {
            obj->state = 10000;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        call_50c0(&g_monster_ego_chr);
        ego_task_unlink(ctx->task);
        break;
    }

    obj->timer++;
}
