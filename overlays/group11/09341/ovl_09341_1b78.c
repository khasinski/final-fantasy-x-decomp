/* Effect 09341: an actor of an event scene (actor 0x14 of the field script) dissolves. This task hides its model and
 * draws a lit copy in its place, flashes the screen white and plays the actor's motions. Two particle parts start one
 * after the other, and with the second one the copy fades out over 120 frames. The copy is the class EgoChrOvr, drawn
 * in ovl_09341_2b28.c. */
#include "ego_chr_ovr.h"
#include "ego_chr_mat2.h"
#include "ego_init.h"
#include "color_transition.h"
#include "ovl_resident.h"
#include "ego_api.h"
#include "ego_chr_pos2.h"
#include "ego_objects.h"

extern struct Oef2Hdr *g_effect_oef2;
extern EgoVec g_ego_unit_scale;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern void *g_monster_mdc;
extern ColorTransition g_screen_flash;
extern EgoChr g_monster_ego_chr;
extern EgoChrPos2Local g_monster_pos;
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
extern void EgoChr_set_draw_en_effect_thunk(void *);

typedef struct {
    EgoChr *chr;
    u32 done;
} EgoChrMotionCheck;

static __inline__ void call_chr_set_draw_en_effect(EgoChr *chr, s32 v)
{
    struct { EgoChr *chr; s32 v; } m;
    m.chr = chr;
    m.v = v;
    EgoChr_set_draw_en_effect_thunk(&m);
}

static __inline__ void call_chr_play_motion(EgoChr *chr, u32 motion)
{
    struct { EgoChr *chr; u32 motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion_thunk(&m);
}

static __inline__ void call_chr_pos2_init(EgoChrPos2Local *vec, EgoNode *parent, EgoChr *chr)
{
    struct { EgoChrPos2Local *vec; EgoNode *parent; EgoChr *chr; } m;
    m.vec = vec;
    m.parent = parent;
    m.chr = chr;
    EgoChrPos2_init(&m);
}

static __inline__ void call_chr_mat2_init(EgoChrMat2 *obj, EgoNode *parent, EgoChr *chr)
{
    EgoChrMat2Init m;
    m.obj = obj;
    m.parent = parent;
    m.character = chr;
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

static __inline__ void call_flash_init(ColorTransition *obj, EgoNode *parent)
{
    struct { ColorTransition *obj; EgoNode *parent; } m;
    m.obj = obj;
    m.parent = parent;
    EgoFlash_init(&m);
}

static __inline__ void call_flash_start_fade(ColorTransition *obj, float speed, u32 flags)
{
    struct { ColorTransition *obj; float speed; u32 flags; } m;
    m.obj = obj;
    m.speed = speed;
    m.flags = flags;
    EgoFlash_start_fade_and_detach(&m);
}

void ego_chr_ovr_death_scene_task(EgoTaskCall *ctx)
{
    Ovl09341Scene *obj = ctx->context;

again:
    switch (obj->state) {
    case 0: {
        EgoChr *monsterChr = &g_monster_ego_chr;
        EgoNode *sceneRoot = &g_scene_root;
        EgoChrPos2Local *monsterPos = &g_monster_pos;
        EgoChrOvr *monsterOvr = &g_monster_chr_ovr;
        EgoChrMat2 *monsterMat = &g_monster_mat;

        ego_chr_init(monsterChr, sceneRoot, 0x14, 1);
        monsterChr->i70 = 1;
        call_chr_set_draw_en_effect(monsterChr, 0);
        call_chr_mat2_init(monsterMat, sceneRoot, monsterChr);
        call_chr_ovr_init(monsterOvr, &g_effect_root, monsterChr, monsterMat);
        call_chr_ovr_build_mdc(monsterOvr, g_monster_mdc, 0x000F0000, 0x000BB800, 1, 0, 1);
        call_chr_ovr_set_tex_mode(monsterOvr, 2, op_oef2_a_get(g_effect_oef2, OEF2_TABLE_TEXTURES, 6));
        call_chr_ovr_set_blend_params(monsterOvr, op_oef2_a_get(g_effect_oef2, OEF2_TABLE_CLUTS, 6));
        call_chr_ovr_enable(monsterOvr);

        call_flash_init(&g_screen_flash, &g_effect_root);
        call_chr_pos2_init(monsterPos, sceneRoot, monsterChr);

        monsterPos->mode = 0;
        ego_se_init(&g_scene_se, sceneRoot, &g_root_mat, &monsterPos->base, g_effect_oef2, 0);
        ego_se_start(&g_scene_se, 0);

        obj->state = 10;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }

    case 10: {
        call_chr_play_motion(&g_monster_ego_chr, 0x10751051);
        {
            float f255 = 255.0f;
            ColorTransition *flash = &g_screen_flash;
            float fz = 0.0f;
            float f128 = 128.0f;
            flash->current.b = f255;
            flash->current.g = f255;
            flash->current.r = f255;
            flash->current.a = f128;
            flash->target.b = fz;
            flash->target.g = fz;
            flash->target.r = fz;
            flash->target.a = f128;
            call_flash_start_fade(flash, 0.05f, 1);
        }
        obj->state++;
        break;
    }

    case 11: {
        EgoChrMotionCheck check;
        check.chr = &g_monster_ego_chr;
        EgoChr_check_motion_thunk(&check);
        if (check.done != 0) {
            call_chr_play_motion(&g_monster_ego_chr, 0x10751053);
            obj->state = 20;
            obj->timer = 0;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 20: {
        if (obj->timer >= 20) {
            EgoIVec *monsterRot = &g_monster_rot;
            EgoChr *monsterChr = &g_monster_ego_chr;
            EgoVec *partOffset = &g_part_vecs[2];
            EgoStdMat *partMat0 = &g_part_mats[0];
            EgoChrPos2Local *monsterPos = &g_monster_pos;
            EgoStdMat *monsterRootMat = &g_part_mats[2];
            EgoVec *partScale0 = &g_part_vecs[0];
            EgoNdPart *part0 = &g_scene_parts[0];

            ego_ivec_init(monsterRot, &g_scene_root);
            ego_chr_get_yaw16(monsterChr, &monsterRot->v);
            ego_std_mat_init(monsterRootMat, &g_scene_root, &g_root_mat, &monsterPos->base, monsterRot, &g_ego_unit_scale);

            ego_vec_init(partOffset, &g_scene_root);
            partOffset->v.x = 0.0f;
            partOffset->v.y = -10.0f;
            partOffset->v.z = -10.0f;
            partOffset->v.w = 1.0f;

            ego_vec_init(partScale0, &g_scene_root);
            partScale0->v.x = 1.0f;
            partScale0->v.y = 1.0f;
            partScale0->v.z = 1.0f;
            partScale0->v.w = 2.0f;

            ego_std_mat_init(partMat0, &g_scene_root, monsterRootMat, partOffset, &g_root_rot, partScale0);
            ego_part_init(part0, &g_effect_root, partMat0, g_particle_cfg, &g_particle_heap_mgr, 0);
            call_chr_ovr_set_fade_range(&g_monster_chr_ovr, 100.0f, 200.0f, -2000.0f, -4.0f);

            obj->timer = 0;
            obj->state++;
        }
        break;
    }

    case 21: {
        if (obj->timer >= 125) {
            EgoVec *partOffset = &g_part_vecs[2];
            EgoVec *partScale1 = &g_part_vecs[1];
            EgoStdMat *partMat1 = &g_part_mats[1];
            EgoNdPart *part1 = &g_scene_parts[1];
            EgoStdMat *monsterRootMat = &g_part_mats[2];

            ego_vec_init(partScale1, &g_scene_root);
            partScale1->v.x = 1.0f;
            partScale1->v.y = 1.0f;
            partScale1->v.z = 1.0f;
            partScale1->v.w = 0.325f;

            ego_std_mat_init(partMat1, &g_scene_root, monsterRootMat, partOffset, &g_root_rot, partScale1);
            ego_part_init(part1, &g_effect_root, partMat1, g_particle_cfg, &g_particle_heap_mgr, 1);
            call_chr_ovr_start_alpha_fade(&g_monster_chr_ovr, 0x78, 0x10);
            obj->state++;
        }
        break;
    }

    case 22: {
        EgoChrMotionCheck check;
        check.chr = &g_monster_ego_chr;
        EgoChr_check_motion_thunk(&check);
        if (check.done != 0) {
            call_chr_play_motion(&g_monster_ego_chr, 0x10751054);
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
        ego_chr_restore(&g_monster_ego_chr);
        ego_task_unlink(ctx->task);
        break;
    }

    obj->timer++;
}
