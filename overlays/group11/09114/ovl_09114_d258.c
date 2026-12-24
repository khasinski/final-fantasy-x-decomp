/* Effect 09114: the task that directs a summon scene, started by ixion_summon_init and run every frame by
 * ixion_summon_update. It plays the motions of the first target and of the caster, who is hidden at the start, and
 * adds particles, sounds, flashes, blur, pad vibration and an arc at the target's weapon. After the opening shot it
 * switches the camera by writing the state of the camera task in ovl_09114_b778.c. The scene deals no damage. */
/* Group 11 effect 09114 (summon of Ixion): the characters, the particles, their sounds, blur, flash and light. */
#include "../../ego_scene_calls.h"
#include "../../ego_chr_draw.h"
#include "../../directional_sprite_emitter.h"
#include "ixion_tasks.h"
#include "ovl_resident.h"
#include "ffx/oef2.h"

/* Position that moves from its start to `target`. */
typedef struct EgoMoveVec {
    EgoVec node;
    EgoFloat4 start;            /* 0x30 */
    EgoVec *target;             /* 0x40 */
    float progress;             /* 0x44 */
    float step;                 /* 0x48 */
} EgoMoveVec;

extern s32 g_start_state;
extern struct Oef2Hdr *g_effect_oef2;
extern u8 D_01B00964;           /* mark of the current pass */
extern ParticlePathTiming g_arc_path_params;
extern PartCallback g_debris_particle_callbacks[];
extern s32 g_caster_part_bones[];
extern s32 g_caster_id;
extern u8 g_target_ids;
extern EgoVec g_root_pos;
extern EgoVec g_ego_unit_scale;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;    /* parent of the positions, matrices and sounds */
extern EgoNode D_01B00FB0;      /* parent of the light, blur, flash and particles */
extern struct { u8 pad00[0x20]; EgoFloat4 v; } g_target_org_pos;
extern struct Pool g_arc_path_pool;
extern BlurNode g_target_blur;
extern EgoChrDraw g_caster_chr_draw;
extern ParticleNode g_weapon_arc;
extern LinkedEffectNode g_arc_targets[2];
extern EgoVec g_weapon_optpos;
extern EgoMoveVec g_moving_part_pos;
extern EgoBoneMat g_bone_mats[2];
extern ModelLight g_bg_light;
extern ColorTransition g_scene_flash;
extern EgoChr g_target_ego_chr;
extern EgoChr g_caster_ego_chr;
extern SceneTranslation g_arc_waypoint_pos[];
extern SceneTranslation g_offset_positions[];
extern EgoVec g_scene_vecs[];
extern EgoIVec g_scene_rots[];
extern EgoIVec g_caster_rot;
extern EgoStdMat g_scene_mats[];
extern EgoStdMat g_debris_part_mat;
extern EgoNdPart g_scene_parts[];
extern EgoNdPart g_weapon_part;
extern EgoNdPart g_target_offset_part;
extern EgoAncBldDirectional g_sprite_burst;
extern EgoSe g_scene_ses[];
extern struct HeapMgr D_01B1EB50;
extern EgoPartRes *g_particle_cfg;

extern void op_et_bindeff(Chr *);
extern int op_oef2_tex_clut_cue_check(int);
extern void Ch_MotionSetHokan(Chr *, int);
extern int MsEffectCheckMotion(int);
extern Chr *MsGetWeaponHandle(int, int);
extern void EgoAncBld_init_directional(void *);
extern void EgoChr_get_center_pos(void *);
extern void EgoNdPart_set_active(void *);
extern void EgoThTgt_clear_active(void *);
extern void EgoOptpos_init(void *);
extern void EgoMoveVec_init(void *);

/* Position that follows a marked point of a model. Parent and model are untyped: retail keeps the order of the two stores. */
static __inline__ void ego_optpos_init(EgoVec *position, EgoNode *parent, Chr *chr, int point)
{
    struct { EgoVec *position; void *parent; void *chr; int point; } m;
    m.chr = chr;
    m.parent = parent;
    m.position = position;
    m.point = point;
    EgoOptpos_init(&m);
}

static __inline__ void ego_move_vec_init(EgoMoveVec *position, EgoNode *parent, EgoVec *target)
{
    struct { EgoMoveVec *position; EgoNode *parent; EgoVec *target; } m;
    m.position = position;
    m.parent = parent;
    m.target = target;
    EgoMoveVec_init(&m);
}

static __inline__ void ego_chr_reset_cloth(EgoChr *chr)
{
    EgoChr *m = chr;
    EgoChr_cloth_reset(&m);
}

static __inline__ void ego_blur_clear_active(BlurNode *blur)
{
    BlurNode *m = blur;
    EgoThTgt_clear_active(&m);
}

/* Sprites that leave `origin` along `velocity`. The library replaces storage, capacity and stride by its own. */
static __inline__ void ego_anc_bld_init_directional(EgoAncBldDirectional *sprites, EgoNode *parent,
                                                    SpriteParticle *storage, u16 capacity, u16 stride,
                                                    EgoFloat4 *origin, EgoFloat4 *velocity)
{
    EgoAncBldDirectionalInit m;
    m.object = sprites;
    m.parent = parent;
    m.storage = storage;
    m.capacity = capacity;
    m.stride = stride;
    m.origin = origin;
    m.velocity = velocity;
    EgoAncBld_init_directional(&m);
}

static __inline__ void ego_chr_get_center_pos(EgoChr *chr, EgoFloat4 *out)
{
    EgoChrQuery m;
    m.chr = chr;
    m.out = out;
    EgoChr_get_center_pos(&m);
}

static __inline__ void ego_part_set_active(EgoNdPart *part, int active)
{
    EgoPartControl m;
    m.obj = part;
    m.val = active;
    EgoNdPart_set_active(&m);
}

void ixion_summon_scene_task(EgoTaskCall *call)
{
    EgoFloat4 matrix[4];
    EgoFloat4 position;
    EgoFloat4 vector; /* DEBT(PADDING) */
    s32 i;
    EgoVec *casterPosition;
    EgoStdMat *targetMat;
    IxionAction *work;
    EgoVec *casterPartScale;
    EgoNdPart *targetPart;
    EgoVec *weaponOffset;
    EgoVec *weaponScale;
    EgoStdMat *casterPartMat;
    EgoStdMat *offsetMat;
    EgoNdPart *offsetPart;
    ColorTransition *flash;
    EgoChrDraw *chrDraw;
    EgoNdPart *casterPart;
    EgoNdPart *trailPart;
    EgoChr *target;
    EgoChr *caster;
    SceneTranslation *focus;
    EgoIVec *targetAngles;
    EgoIVec *casterAngles;
    EgoStdMat *followMat;

    if (g_start_state < 4) {
        return;
    }

    casterPosition = &g_scene_vecs[9];
    targetMat = &g_scene_mats[3];
    work = call->context;
    casterPartScale = &g_scene_vecs[15];
    targetPart = &g_scene_parts[1];
    weaponOffset = &g_scene_vecs[16];
    weaponScale = &g_scene_vecs[17];
    offsetMat = &g_scene_mats[11];
    flash = &g_scene_flash;
    chrDraw = &g_caster_chr_draw;
    casterPart = &g_scene_parts[7];
    casterPartMat = &g_scene_mats[10];
    offsetPart = &g_scene_parts[8];
    trailPart = &g_scene_parts[3];
    target = &g_target_ego_chr;
    caster = &g_caster_ego_chr;
    focus = &g_offset_positions[1];
    targetAngles = &g_scene_rots[0];
    casterAngles = &g_caster_rot;
    followMat = &g_scene_mats[1];

loop:
    switch (work->state) {
    case 0:
        TkSetVibrateStream(7, 0, op_oef2_a_get(g_effect_oef2, OEF2_TABLE_VIBRATIONS, 0));
        ego_rt_pos2_init(&g_offset_positions[0], &g_scene_root, targetMat);
        g_offset_positions[0].translation[0] = 0.0f;
        g_offset_positions[0].translation[1] = -50.0f;
        g_offset_positions[0].translation[2] = 70.0f;
        {
            ego_se_init(&g_scene_ses[0], &g_scene_root, &g_root_mat, &g_root_pos, g_effect_oef2, 0);
        }
        g_scene_ses[0].flags |= 6;
        ego_se_start(&g_scene_ses[0], 0);
        ego_bg_val_init(&g_bg_light, &D_01B00FB0);
        work->state = 10;
        /* fallthrough */
    case 10:
        g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 0.5f;
        g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = 0.5f;
        ego_bg_val_start_fade(&g_bg_light, 0, 0.02f);
        work->state++;
        break;
    case 11:
        work->state = 12;
        break;
    case 12:
        if (MsEffectCheckMotion(g_target_ids) != 0) {
            MsEffectSetMotion(g_target_ids, 0xD9);
            {
                EgoVec *startPosition = &g_scene_vecs[9];
                EgoVec *scale = &g_scene_vecs[10];
                EgoIVec *angles = &g_caster_rot;
                EgoStdMat *mat = &g_scene_mats[4];
                SceneTranslation *start = &g_offset_positions[0];
                EgoFloat4 unused; /* DEBT(PADDING) */

                ego_vec_init(startPosition, &g_scene_root);
                startPosition->v.x = start->translation[0];
                startPosition->v.y = start->translation[1] + 5.0f;
                startPosition->v.z = start->translation[2] + 45.0f;
                startPosition->v.w = 1.0f;
                ego_ivec_init(angles, &g_scene_root);
                angles->v.x = -0x1800;
                angles->v.y = 0;
                angles->v.z = 0;
                ego_vec_init(scale, &g_scene_root);
                ego_std_mat_init(mat, &g_scene_root, targetMat, startPosition, angles, scale);

                ego_chr_init(caster, &g_scene_root, g_caster_id, 0);
                ego_chr_set_org_mtx(caster, mat);
                ego_chr_set_draw_situation(caster, 0xFF);
                ego_chr_set_draw_en_effect(caster, 0);
                ego_chr_play_motion(caster, 176);
                ego_chr_get_scale(caster, &scale->v);
            }
            {
                EgoVec *center = &g_scene_vecs[0];
                EgoVec *scale = &g_scene_vecs[1];
                EgoStdMat *mat = &g_scene_mats[0];
                EgoNdPart *part = &g_scene_parts[0];

                ego_vec_init(center, &g_scene_root);
                ego_chr_get_center_pos(target, &center->v);
                center->v.y -= 5.0f;
                center->v.w = 1.0f;
                position.x = -0.5f;
                position.y = 0.0f;
                position.z = 0.0f;
                position.w = 1.0f;
                sceVu0CopyMatrix(matrix, targetMat->mA0);
                sceVu0CopyVector(&matrix[3], &g_root_pos.v);
                sceVu0ApplyMatrix(&position, matrix, &position);
                center->v.x += position.x;
                center->v.z += position.z;
                ego_vec_init(scale, &g_scene_root);
                scale->v.x = 1.0f;
                scale->v.y = 1.0f;
                scale->v.z = 1.0f;
                scale->v.w = 0.175f;
                ego_std_mat_init(mat, &g_scene_root, &g_root_mat, center, targetAngles, scale);
                mat->order = 1;
                ego_part_init(part, &D_01B00FB0, mat, g_particle_cfg, &D_01B1EB50, 0);
            }
            work->stateFrames = 0;
            work->state = 30;
        }
        break;
    case 30:
        if (work->stateFrames >= 80) {
            EgoVec *targetPosition = &g_scene_vecs[2];
            EgoVec *scale = &g_scene_vecs[3];
            EgoStdMat *mat = &g_scene_mats[1];
            EgoNdPart *part = &g_scene_parts[1];

            D_01B0ACA8.camera.state = 160;
            ego_vec_init(targetPosition, &g_scene_root);
            ego_chr_get_pos(target, &targetPosition->v);
            targetPosition->v.y -= 3.0f;
            targetPosition->v.w = 1.0f;
            ego_vec_init(scale, &g_scene_root);
            scale->v.x = scale->v.y = scale->v.z = 1.0f;
            scale->v.w = 0.35f;
            ego_std_mat_init(mat, &g_scene_root, &g_root_mat, targetPosition, targetAngles, scale);
            mat->order = 1;
            ego_part_init(part, &D_01B00FB0, mat, g_particle_cfg, &D_01B1EB50, 1);
            ego_se_init(&g_scene_ses[1], &g_scene_root, mat, &g_root_pos, g_effect_oef2, 1);
            ego_se_start(&g_scene_ses[1], 0);
            work->stateFrames = 0;
            work->state++;
        }
        break;
    case 31:
        if (work->stateFrames >= 80) {
            MsEffectSetMotion(g_target_ids, 0xDA);
            work->state++;
        }
        break;
    case 32:
        if (work->stateFrames >= 90) {
            EgoVec *center = &g_scene_vecs[0];
            BlurNode *blur = &g_target_blur;

            ego_blur_init(blur, &D_01B00FB0, center, &g_root_mat);
            initBlurFade(blur);
            ego_blur_start_fade(blur, 0, 0.05f, 0.05f);
            work->state = 60;
        }
        break;
    case 60:
        if (work->stateFrames >= 117) {
            ego_flash_init(flash, &D_01B00FB0);
            flash->current.r = flash->current.g = flash->current.b = 0.0f;
            flash->current.a = 128.0f;
            flash->target.r = flash->target.g = flash->target.b = 255.0f;
            flash->target.a = 128.0f;
            ego_flash_start_fade(flash, 0.125f, 1);
            work->stateFrames = 0;
            work->state++;
        }
        /* fallthrough */
    case 61:
        if (MsEffectCheckMotion(g_target_ids) != 0) {
            MsEffectSetMotion(g_target_ids, 0xDB);
            work->state++;
        }
        break;
    case 62:
        if (work->stateFrames >= 8) {
            D_01B0ACA8.camera.state = 180;
            flash->current.r = flash->current.g = flash->current.b = 255.0f;
            flash->current.a = 128.0f;
            flash->target.r = flash->target.g = flash->target.b = 0.0f;
            flash->target.a = 128.0f;
            ego_flash_start_fade(flash, 1.0f / 18.0f, 1);
            ego_blur_clear_active(&g_target_blur);
            ego_vec_init(weaponOffset, &g_scene_root);
            weaponOffset->v.x = 0.0f;
            weaponOffset->v.y = 0.0f;
            weaponOffset->v.z = -5.0f;
            weaponOffset->v.w = 1.0f;
            ego_vec_init(weaponScale, &g_scene_root);
            weaponScale->v.x = 1.0f;
            weaponScale->v.y = 1.0f;
            weaponScale->v.z = 1.0f;
            weaponScale->v.w = 0.05f;
            ego_std_mat_init(offsetMat, &g_scene_root, targetMat, weaponOffset, &g_root_rot, weaponScale);
            offsetMat->order = 1;
            ego_part_init(offsetPart, &D_01B00FB0, offsetMat, g_particle_cfg, &D_01B1EB50, 10);
            {
                EgoNdPart *part = &g_scene_parts[0];
                EgoStdMat *mat = &g_scene_mats[0];
                EgoVec *weaponPosition = &g_weapon_optpos;
                EgoVec *scale = &g_scene_vecs[1];

                ego_optpos_init(weaponPosition, &g_scene_root, MsGetWeaponHandle(g_target_ids, 0), 14);
                ego_part_free(part);
                ego_part_stop(part);
                mat->n0 = weaponPosition;
                scale->v.w = 0.025f;
                ego_part_init(part, &D_01B00FB0, mat, g_particle_cfg, &D_01B1EB50, 2);
            }
            work->stateFrames = 0;
            work->state = 50;
        }
        break;
    case 50:
        if (work->stateFrames >= 20) {
            D_01B0ACA8.camera.state = 410;
            work->state++;
        }
        break;
    case 51:
        if (work->stateFrames >= 30) {
            op_oef2_tex_clut_cue_multi(g_effect_oef2, 10, 11, 2);
            MsEffectSetMotion(g_target_ids, 0xDC);
            work->stateFrames = 0;
            work->state++;
        }
        break;
    case 52:
        if (work->stateFrames >= 33) {
            EgoVec *weaponPosition = &g_weapon_optpos;
            EgoVec *center = &g_scene_vecs[0];
            EgoStdMat *mat = &g_scene_mats[2];
            EgoIVec *angles = &g_scene_rots[2];
            EgoNdPart *part = &g_scene_parts[2];
            EgoStdMat *centerMat = &g_scene_mats[0];
            EgoVec *scale;
            EgoVec *weaponPartScale;
            EgoStdMat *trailMat;
            EgoStdMat *weaponPartMat;
            EgoNdPart *weaponPart;
            EgoVec *offset;
            EgoIVec *trailAngles;
            EgoVec *trailScale;
            EgoNdPart *trail;
            EgoMoveVec *move;
            EgoVec *moveTarget;

            sceVu0CopyVector(&center->v, &weaponPosition->v);
            scale = &g_scene_vecs[4];
            weaponPartScale = &g_scene_vecs[11];
            ego_vec_init(scale, &g_scene_root);
            scale->v.x = 1.0f;
            scale->v.y = 1.0f;
            scale->v.z = 1.0f;
            scale->v.w = 0.06f;
            ego_ivec_init(angles, &g_scene_root);
            angles->v.x = targetAngles->v.x;
            angles->v.y = targetAngles->v.y + 0x8000;
            angles->v.z = targetAngles->v.z;
            trailMat = &g_debris_part_mat;
            ego_std_mat_init(mat, &g_scene_root, &g_root_mat, center, angles, scale);
            mat->order = 1;
            ego_part_init(part, &D_01B00FB0, mat, g_particle_cfg, &D_01B1EB50, 6);
            weaponPartMat = &g_scene_mats[6];
            weaponPart = &g_scene_parts[4];
            offset = &g_scene_vecs[6];
            trailAngles = &g_scene_rots[1];
            trailScale = &g_scene_vecs[7];
            trail = &g_scene_parts[3];
            ego_vec_init(weaponPartScale, &g_scene_root);
            weaponPartScale->v.x = 1.0f;
            weaponPartScale->v.y = 1.0f;
            weaponPartScale->v.z = 1.0f;
            weaponPartScale->v.w = 0.06f;
            ego_std_mat_init(weaponPartMat, &g_scene_root, &g_root_mat, weaponPosition, &g_root_rot, weaponPartScale);
            weaponPartMat->order = 1;
            ego_part_init(weaponPart, &D_01B00FB0, weaponPartMat, g_particle_cfg, &D_01B1EB50, 3);
            moveTarget = &g_offset_positions[0].node;
            move = &g_moving_part_pos;
            ego_move_vec_init(move, &g_scene_root, moveTarget);
            sceVu0CopyVector(&move->start, &centerMat->mA0[3]);
            centerMat->n0 = &move->node;
            move->step = 0.35f;
            ego_chr_draw_init_simple(chrDraw, &D_01B00FB0, 255);
            ego_vec_init(offset, &g_scene_root);
            offset->v.x = 0.0f;
            offset->v.y = 0.0f;
            offset->v.z = 5.0f;
            offset->v.w = 1.0f;
            ego_ivec_init(trailAngles, &g_scene_root);
            trailAngles->v.x = 0x4000;
            trailAngles->v.y = 0;
            trailAngles->v.z = 0;
            ego_vec_init(trailScale, &g_scene_root);
            trailScale->v.x = 1.0f;
            trailScale->v.y = 1.0f;
            trailScale->v.z = 1.0f;
            trailScale->v.w = 1.08f;
            ego_std_mat_init(trailMat, &g_scene_root, followMat, offset, trailAngles, trailScale);
            trailMat->order = 1;
            ego_part_init(trail, &D_01B00FB0, trailMat, g_particle_cfg, &D_01B1EB50, 7);
            trail->partCallbacks = g_debris_particle_callbacks;
            ego_part_set_delay(trail, 33);
            {
                EgoBoneMat *joint = &g_bone_mats[0];
                LinkedEffectNode *link = &g_arc_targets[0];
                ParticleNode *arc = &g_weapon_arc;
                struct Pool *paths = &g_arc_path_pool;
                ParticlePathTiming *timing = &g_arc_path_params;

                ego_bone_mat_init(joint, &g_scene_root, &g_root_pos, &g_root_rot, &g_ego_unit_scale);
                joint->chr = MsGetWeaponHandle(g_target_ids, 0);
                joint->bone = 0;
                ego_th_tgt_init(link, &g_scene_root, &move->node, 0);
                link->f30 = 30.0f;
                link->f34 = 1.0f;
                link->f38 = 2.0f;
                KeThResHd_Init(paths, 2, 0x80);
                ego_th_cst_init(arc, &D_01B00FB0, link, weaponPosition, paths, timing, joint);
                D_01B0ACA8.camera.state = 400;
                arc->pathState.flag |= 0x18;
                arc->flag54 |= 1;
            }
            work->state = 40;
        }
        break;
    case 40:
        if (op_oef2_tex_clut_cue_check(2) == 0 && g_moving_part_pos.progress >= 1.0f) {
            EgoStdMat *mat = &g_scene_mats[1];
            EgoNdPart *part = &g_scene_parts[0];
            ParticleNode *arc;
            EgoBoneMat *joint;
            EgoBoneMat *weaponJoint;
            SceneTranslation *waypoint;
            LinkedEffectNode *firstLink;
            LinkedEffectNode *link;

            ego_part_free(part);
            ego_part_stop(part);
            part = &g_scene_parts[1];
            joint = &g_bone_mats[1];
            ego_bone_mat_init(joint, &g_scene_root, &g_root_pos, &g_root_rot, &g_ego_unit_scale);
            joint->bone = 114;
            joint->chr = caster->chr;
            ego_rt_pos2_init(focus, &g_scene_root, &joint->base);
            focus->translation[0] = 0.5f;
            focus->translation[1] = 5.0f;
            focus->translation[2] = 0.0f;
            weaponJoint = &g_bone_mats[0];
            waypoint = &g_arc_waypoint_pos[0];
            firstLink = &g_arc_targets[0];
            link = &g_arc_targets[1];
            arc = &g_weapon_arc;
            ego_rt_pos2_init(waypoint, &g_scene_root, &weaponJoint->base);
            waypoint->translation[0] = 50.0f;
            waypoint->translation[1] = 0.0f;
            waypoint->translation[2] = 0.0f;
            ego_th_tgt_init(link, &g_scene_root, &waypoint->node, firstLink);
            link->f30 = 120.0f;
            link->f34 = 0.5f;
            link->f38 = 60.0f;
            arc->p4C = link;
            mat->n0 = &g_arc_waypoint_pos[1].node;
            mat->n1 = targetAngles;
            mat->n2->v.w = 0.126f;
            /* DEBT(TYPE): LinkedEffectNode.source is declared as EgoVec, but the store does not alias mat->n0 (an EgoVec) in retail. */
            *(EgoNode **)&firstLink->source = &focus->node.node;
            ego_std_mat_visit(mat, D_01B00964);
            ego_part_init(part, &D_01B00FB0, mat, g_particle_cfg, &D_01B1EB50, 4);
            work->state++;
        }
        break;
    case 41:
        if (MsEffectCheckMotion(g_target_ids) != 0) {
            MsEffectSetMotion(g_target_ids, 0xDD);
            work->stateFrames = 0;
            work->state = 70;
        }
        break;
    case 70:
        if (work->stateFrames >= 40) {
            D_01B0ACA8.camera.state = 700;
            op_et_bindeff(caster->chr);
            TkSetVibrateStream(7, 1, op_oef2_a_get(g_effect_oef2, OEF2_TABLE_VIBRATIONS, 0));
            {
                SceneTranslation *start = &g_offset_positions[0];

                ego_se_init(&g_scene_ses[2], &g_scene_root, &g_root_mat, &start->node, g_effect_oef2, 2);
            }
            ego_se_start(&g_scene_ses[2], 0);
            work->state++;
        }
        break;
    case 71:
        if (work->stateFrames >= 54) {
            ego_chr_set_hide(caster, 0);
            ego_chr_set_draw_en_effect(caster, 1);
            ego_vec_init(casterPartScale, &g_scene_root);
            casterPartScale->v.x = 1.0f;
            casterPartScale->v.y = 1.0f;
            casterPartScale->v.z = 1.0f;
            casterPartScale->v.w = 0.2f * 0.3f;
            ego_std_mat_init(casterPartMat, &g_scene_root, &g_root_mat, &focus->node, targetAngles, casterPartScale);
            casterPartMat->order = 1;
            ego_part_init(casterPart, &D_01B00FB0, casterPartMat, g_particle_cfg, &D_01B1EB50, 9);
            work->zStep = 1.0f;
            work->yStep = 0.01f;
            work->state++;
        }
        break;
    case 72:
        if (work->stateFrames >= 112) {
            work->state++;
        }
        /* fallthrough */
    case 73: {
        EgoVec *startPosition = &g_scene_vecs[9];

        work->zStep *= 0.95f;
        startPosition->v.z -= work->zStep;
        if (work->stateFrames >= 116) {
            work->stateFrames = 0;
            work->state = 20;
        }
        break;
    }
    case 20:
        ego_chr_play_motion(target, 222);
        D_01B0ACA8.camera.state = 170;
        work->stateFrames = 0;
        work->state++;
        break;
    case 21:
        if (work->stateFrames >= 2) {
            ego_part_set_active(targetPart, 0);
            ego_part_set_active(trailPart, 0);
            work->state++;
        }
        break;
    case 22:
        if (work->stateFrames >= 89) {
            D_01B0ACA8.camera.state = 1000;
            work->state = 100;
        }
        break;
    case 100:
        work->stateFrames = 0;
        work->state = 101;
        break;
    case 101:
        if (work->stateFrames >= 1) {
            g_target_org_pos.v.x = 0.0f;
            g_target_org_pos.v.y = -50.0f;
            g_target_org_pos.v.z = -50.0f;
            MsEffectSetMotion(g_target_ids, 0xDF);
            ego_part_set_active(targetPart, 1);
            ego_part_set_active(trailPart, 1);
            MsEffectSetMotion(g_caster_id, 177);
            work->state++;
        }
        break;
    case 102:
        if (work->stateFrames >= 12) {
            SceneTranslation *start = &g_offset_positions[0];

            ego_anc_bld_init_directional(&g_sprite_burst, &D_01B00FB0, 0, 0, 0, &start->node.v, &targetMat->mA0[2]);
            g_sprite_burst.anims[0] = op_oef2_a_get(g_effect_oef2, 9, 0);
            g_sprite_burst.anims[1] = op_oef2_a_get(g_effect_oef2, 9, 0);
            flash->current.r = flash->current.g = flash->current.b = 180.0f;
            flash->current.a = 128.0f;
            flash->target.r = flash->target.g = flash->target.b = 0.0f;
            flash->target.a = 128.0f;
            ego_flash_start_fade_and_detach(flash, 1.0f / 30.0f, 1);
            ego_se_init(&g_scene_ses[3], &g_scene_root, &g_root_mat, &start->node, g_effect_oef2, 3);
            ego_se_start(&g_scene_ses[3], 0);
            work->state++;
        }
        break;
    case 103:
        if (work->stateFrames >= 12) {
            work->zStep = 2.0f;
            work->yStep = -0.5f;
            work->stateFrames = 0;
            work->state = 104;
        }
        break;
    case 104: {
        EgoVec *startPosition = &g_scene_vecs[9];

        startPosition->v.y += work->yStep;
        startPosition->v.z -= work->zStep;
        if (work->stateFrames >= 30) {
            work->state = 90;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }
    case 80:
        ego_chr_get_ground_pos(target, &casterPosition->v);
        D_01B0ACA8.camera.state = 800;
        casterPosition->v.y -= 60.0f;
        casterPosition->v.z += 160.0f;
        casterAngles->v.x = 0;
        work->stateFrames = 0;
        work->state++;
        break;
    case 81:
        casterPosition->v.z -= 6.0f;
        if (MsEffectCheckMotion(g_target_ids) != 0) {
            work->state = 90;
        }
        break;
    case 90:
        D_01B0ACA8.camera.state = 900;
        TkSetVibrateStream(7, 2, op_oef2_a_get(g_effect_oef2, OEF2_TABLE_VIBRATIONS, 0));
        work->state++;
        break;
    case 91: {
        EgoVec *startPosition;

        ego_part_free(targetPart);
        ego_part_stop(targetPart);
        ego_part_free(casterPart);
        ego_part_stop(casterPart);
        ego_part_free(&g_scene_parts[4]);
        ego_part_stop(&g_scene_parts[4]);
        ego_th_cst_detach(&g_weapon_arc);
        ego_th_cst_free(&g_weapon_arc);
        g_target_org_pos.v.x = 0.0f;
        g_target_org_pos.v.y = 0.0f;
        g_target_org_pos.v.z = 30.0f;
        MsEffectSetMotion(g_target_ids, 0xDF);
        Ch_MotionSetHokan(target->chr, 0);
        ego_chr_reset_cloth(target);
        startPosition = &g_scene_vecs[9];
        startPosition->v.x = -10.0f;
        startPosition->v.y = 0.0f;
        startPosition->v.z = -60.0f;
        startPosition->v.w = 1.0f;
        casterAngles->v.x = 0;
        MsEffectSetMotion(g_caster_id, 179);
        Ch_MotionSetHokan(caster->chr, 0);
        work->stateFrames = 0;
        work->state++;
        break;
    }
    case 92:
        if (work->stateFrames >= 32) {
            EgoVec *scale = &g_scene_vecs[8];

            ego_vec_init(scale, &g_scene_root);
            scale->v.x = scale->v.y = scale->v.z = 1.0f;
            scale->v.w = 0.05f;
            for (i = 0; i < 2; i++) {
                EgoVec *spark = &g_scene_vecs[12 + i];
                EgoStdMat *mat = &g_scene_mats[8 + i];
                EgoNdPart *part = &g_scene_parts[5 + i];

                ego_vec_init(spark, &g_scene_root);
                ego_chr_get_bone_pos(caster, g_caster_part_bones[i], &spark->v);
                spark->v.w = 1.0f;
                ego_std_mat_init(mat, &g_scene_root, &g_root_mat, spark, &g_root_rot, scale);
                mat->order = 1;
                ego_part_init(part, &D_01B00FB0, mat, g_particle_cfg, &D_01B1EB50, 5);
            }
            work->stateFrames = 0;
            work->state++;
        }
        break;
    case 93:
        if (work->stateFrames >= 53) {
            EgoStdMat *mat = &g_scene_mats[0];

            ego_se_init(&g_scene_ses[5], &g_scene_root, mat, &g_root_pos, g_effect_oef2, 5);
            ego_se_start(&g_scene_ses[5], 0);
            work->state++;
        }
        break;
    case 94:
        if (work->stateFrames >= 60) {
            EgoNdPart *part = &g_scene_parts[0];
            EgoStdMat *mat = &g_scene_mats[0];
            EgoVec *scale = &g_scene_vecs[1];

            mat->n0 = &focus->node;
            focus->translation[1] = 2.5f;
            scale->v.x = 1.0f;
            scale->v.y = 1.0f;
            scale->v.z = 1.0f;
            scale->v.w = 0.35f * 0.35f;
            ego_part_init(part, &D_01B00FB0, mat, g_particle_cfg, &D_01B1EB50, 8);
            ego_se_init(&g_scene_ses[4], &g_scene_root, mat, &g_root_pos, g_effect_oef2, 4);
            ego_se_start(&g_scene_ses[4], 0);
            work->state++;
        }
        break;
    case 95:
        if (work->stateFrames >= 100) {
            g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 1.0f;
            g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = 1.0f;
            ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.05f, 1.0f);
            work->state++;
        }
        break;
    case 96:
        if (work->stateFrames >= 125) {
            work->state = 10000;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        work->stateFrames = 0;
        work->state = 10001;
        /* fallthrough */
    case 10001:
        D_01B0ACA8.camera.state = 10000;
        work->state++;
        break;
    case 10002:
        ego_part_free(&g_scene_parts[0]);
        ego_part_stop(&g_scene_parts[0]);
        ego_chr_draw_detach(chrDraw);
        ego_chr_draw_free(chrDraw);
        ego_blur_detach(&g_target_blur);
        ego_blur_free(&g_target_blur);
        /* Both characters go back to their battle positions. */
        ego_chr_get_btl_pos(target, &position);
        ego_chr_set_pos(target, &position);
        ego_chr_detach(target);
        ego_chr_restore(target);
        ego_chr_get_btl_pos(caster, &position);
        ego_chr_set_pos(caster, &position);
        caster->i6C = 0;
        ego_chr_detach(caster);
        ego_chr_restore(caster);
        ego_task_unlink(call->task);
        work->state = 20000;
        break;
    }

    work->stateFrames++;
    work->totalFrames++;
}
