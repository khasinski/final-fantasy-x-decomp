/* Battle-effect character command library (TU rank 1, family F2), 113 containers.
 * Compiled with -O0. In file09047 this unit spans 0x01B04A98..0x01B071D8;
 * the vector-length helper at 0x01B071D8 is registered as vector_length.c.
 * Every command handler takes its argument block in s0 (`register`); the dead `r = 0;` stores
 * are in the original code (-O0 keeps them). */
#include "character_commands.h"
#include "shared/character/character_node_init.h"

float ego_vec3_len(P5Vec *v);
void EgoCtrl_init(EgoChrArgs *args);
void EgoNode_attach(CharacterNodeInit *args);
void EgoNode_visit(EgoChrArgs *args);
float ego_vec_angle_xz(P5Vec *v);
float ego_dir_rad_to_yaw(float f);
int ego_rad_to_angle16(float f);
int ego_chr_get_yaw16(int id);
#ifdef FFX_EFFECT_CLOTH_RESET
void Ch_ClothReset(Chr *chr);
#endif

void EgoChr_cloth_reset(register EgoChrArgs *args)
{
    EgoChr *character;
    Chr *weapon; /* DEBT(PADDING): unused, keeps r at 8(s8) like EgoChr_calc_elements */
    int r;

    character = args->character;
#ifdef FFX_EFFECT_CLOTH_RESET
    Ch_ClothReset((Chr *)character->chr);
#else
    Ch_ClothReset2((Chr *)character->chr);
#endif
    r = 0;
}

void EgoChr_calc_elements(register EgoChrArgs *args)
{
    EgoChr *character;
    Chr *weapon;
    int r;

    character = args->character;
    Ch_CalcElement((Chr *)character->chr);
    if (!(character->flags & EGO_CHR_MODEL_ONLY)) {
        weapon = MsGetWeaponHandle(character->id, 0);
        if (weapon) {
            Ch_CalcElement(weapon);
        }
        weapon = MsGetWeaponHandle(character->id, 1);
        if (weapon) {
            Ch_CalcElement(weapon);
        }
    }
    r = 0;
}

void EgoChr_get_scale(register EgoChrArgs *args)
{
    EgoChr *character;

    character = args->character;
    if (character->flags & EGO_CHR_MODEL_ONLY) {
        args->arg[0].fp[0] = Ch_GetScaleX((Chr *)character->chr);
        args->arg[0].fp[1] = Ch_GetScaleY((Chr *)character->chr);
        args->arg[0].fp[2] = Ch_GetScaleZ((Chr *)character->chr);
    } else {
        MsGetChrScale(character->id, args->arg[0].fp);
    }
    args->arg[0].fp[3] = Ch_GetDataScale((Chr *)character->chr) * 0.001f;
}

void EgoChr_get_clamped_width(register EgoChrArgs *args)
{
    EgoChr *character;

    character = args->character;
    if (character->flags & EGO_CHR_MODEL_ONLY) {
        args->arg[0].fp[0] = 1.0f;
        args->arg[0].fp[1] = 1.0f;
        args->arg[0].fp[2] = 1.0f;
    } else {
        args->arg[0].fp[0] = 1.0f;
        args->arg[0].fp[1] = 1.0f;
        args->arg[0].fp[2] = 1.0f;
    }
    args->arg[0].fp[3] = MsGetChrWidth(character->id);
    if (args->arg[0].fp[3] < args->arg[1].f) {
        args->arg[0].fp[3] = args->arg[1].f;
    }
    if (args->arg[0].fp[3] > args->arg[2].f) {
        args->arg[0].fp[3] = args->arg[2].f;
    }
}

void EgoChr_set_gravity(register EgoChrArgs *args)
{
    EgoChr *character;
    int r;

    character = args->character;
    if (args->arg[0].i) {
        character->gravity = MsSetChrGravity(character->id, 1);
    } else {
        character->gravity = MsSetChrGravity(character->id, 0);
    }
    r = 0;
}

void EgoChr_set_clip(register EgoChrArgs *args)
{
    EgoChr *character;
    int r;

    character = args->character;
    Ch_EnClip((Chr *)character->chr, args->arg[0].i);
    r = 0;
}

void EgoChr_set_draw_situation(register EgoChrArgs *args)
{
    EgoChr *character;
    Chr *weapon;
    int r;

    character = args->character;
    Ch_DrawSetSituation((Chr *)character->chr, args->arg[0].b);
    if (!(character->flags & EGO_CHR_MODEL_ONLY)) {
        weapon = MsGetWeaponHandle(character->id, 0);
        if (weapon) {
            Ch_DrawSetSituation(weapon, args->arg[0].b);
        }
        weapon = MsGetWeaponHandle(character->id, 1);
        if (weapon) {
            Ch_DrawSetSituation(weapon, args->arg[0].b);
        }
    }
    if (args->arg[0].b) {
        op_et_draw_flags_save((Chr *)character->chr);
        character->flags |= EGO_CHR_DRAW_FLAGS_SAVED;
    } else {
        character->flags &= ~EGO_CHR_DRAW_FLAGS_SAVED;
    }
    r = 0;
}

void EgoChr_set_draw_en_effect(register EgoChrArgs *args)
{
    EgoChr *character;
    int r;

    character = args->character;
    Ch_DrawEnEffect((Chr *)character->chr, args->arg[0].i == 0);
    r = 0;
}

void EgoChr_set_hide(register EgoChrArgs *args)
{
    EgoChr *character;
    int r;

    character = args->character;
    if (character->flags & EGO_CHR_MODEL_ONLY) {
        Ch_SetHideEffect((Chr *)character->chr, args->arg[0].i);
    } else {
        MsSetChrVisible(character->id, args->arg[0].i == 0);
    }
    r = 0;
}

void EgoChr_set_shade_color(register EgoChrArgs *args)
{
    EgoChr *character;
    int r;

    character = args->character;
    Ch_SetShadeCol((Chr *)character->chr, args->arg[0].f, args->arg[1].f, args->arg[2].f, args->arg[3].i);
    r = 0;
}

void EgoChr_start_bounce(register EgoChrArgs *args)
{
    EgoChr *character;
    P5Vec pos;

    character = args->character;
    if (character->flags & EGO_CHR_MODEL_ONLY) {
    } else {
        character->bouncesLeft = args->arg[3].b;
        character->bounceStart = args->arg[0].f;
        character->bounceSpeed = args->arg[0].f;
        character->bounceGravity = args->arg[1].f;
        character->bounceKeep = args->arg[4].f;
        character->bounceDrag = args->arg[2].f;
        character->gravity = MsSetChrGravity(character->id, 0);
        character->flags |= EGO_CHR_BOUNCE;
        MsGetChrPos(character->id, &pos);
    }
    character->flags &= ~EGO_CHR_BOUNCE_LANDED;
}

void EgoChr_set_pos(register EgoChrArgs *args)
{
    EgoChr *character;
    int r;

    character = args->character;
    if (character->flags & EGO_CHR_MODEL_ONLY) {
    } else {
        MsSetChrPos(character->id, args->arg[0].v);
    }
    r = 0;
}

void EgoChr_set_org_mtx(register EgoChrArgs *args)
{
    EgoChr *character;

    character = args->character;
    Ch_SetOrgMatrix((Chr *)character->chr, args->arg[0].org->world);
    character->org = args->arg[0].org;
    character->flags |= EGO_CHR_ORG_MATRIX;
}

void EgoChr_clear_org_mtx(register EgoChrArgs *args)
{
    EgoChr *character;
    int r;

    character = args->character;
    if (character->flags & EGO_CHR_MODEL_ONLY) {
    } else {
        Ch_SetOrgMatrix((Chr *)character->chr, 0);
        character->flags &= ~EGO_CHR_ORG_MATRIX;
        MsSetChrPos(character->id, &character->org->world[3]);
    }
    r = 0;
}

void EgoChr_start_return_lerp(register EgoChrArgs *args)
{
    EgoChr *character;

    character = args->character;
    if (character->flags & EGO_CHR_MODEL_ONLY) {
        return;
    }
    sceVu0CopyVector(&character->moveTarget, &character->moveFrom);
    character->followRatio = args->arg[0].f;
    character->flags |= EGO_CHR_FOLLOW;
}

void EgoChr_start_lerp_to(register EgoChrArgs *args)
{
    EgoChr *character;

    character = args->character;
    if (character->flags & EGO_CHR_MODEL_ONLY) {
        return;
    }
    MsGetChrPos(character->id, &character->moveFrom);
    sceVu0CopyVector(&character->moveTarget, args->arg[0].v);
    character->followRatio = args->arg[1].f;
    character->flags |= EGO_CHR_FOLLOW;
}

void EgoChr_start_lerp_offset(register EgoChrArgs *args)
{
    EgoChr *character;

    character = args->character;
    if (character->flags & EGO_CHR_MODEL_ONLY) {
        return;
    }
    MsGetChrPos(character->id, &character->moveFrom);
    args->arg[0].fp[3] = 0.0f;
    sceVu0AddVector(&character->moveTarget, &character->moveFrom, args->arg[0].v);
    character->followRatio = args->arg[1].f;
    character->flags |= EGO_CHR_FOLLOW;
}

void EgoChr_get_dist_to_chr(register EgoChrArgs *args)
{
    EgoChr *character;
    P5Vec p;
    P5Vec q;

    character = args->character;
    if (character->flags & EGO_CHR_MODEL_ONLY) {
        return;
    }
    MsGetChrPos(character->id, &p);
    MsGetChrPos(args->arg[1].i, &q);
    sceVu0SubVector(&p, &p, &q);
    args->arg[0].f = ego_vec3_len(&p);
}

void EgoChr_calc_arc_height_to_chr(register EgoChrArgs *args)
{
    EgoChr *character;
    P5Vec p;
    P5Vec q;
    float cs;
    float sn;
    float tn;

    character = args->character;
    if (character->flags & EGO_CHR_MODEL_ONLY) {
        return;
    }
    cs = eff_sin_t[((args->arg[2].i + 0x4000) & 0xFFFF) >> 4];
    sn = eff_sin_t[(args->arg[2].i & 0xFFFF) >> 4];
    tn = sn / cs;
    MsGetChrPos(character->id, &p);
    MsGetChrPos(args->arg[1].i, &q);
    sceVu0SubVector(&q, &p, &q);
    sn = ego_vec3_len(&q);
    cs = sn / cs;
    sn = tn * cs;
    args->arg[0].f = sn - q.y;
}

void EgoChr_calc_arc_height_to_pos(register EgoChrArgs *args)
{
    EgoChr *character;
    P5Vec p;
    P5Vec q;
    float cs;
    float sn;
    float tn;

    character = args->character;
    if (character->flags & EGO_CHR_MODEL_ONLY) {
        return;
    }
    cs = eff_sin_t[((args->arg[2].i + 0x4000) & 0xFFFF) >> 4];
    sn = eff_sin_t[(args->arg[2].i & 0xFFFF) >> 4];
    tn = sn / cs;
    MsGetChrPos(character->id, &p);
    sceVu0SubVector(&q, &p, args->arg[1].v);
    sn = ego_vec3_len(&q);
    cs = sn / cs;
    sn = tn * cs;
    args->arg[0].f = sn - q.y;
}

void EgoChr_get_yaw16_to_pos(register EgoChrArgs *args)
{
    EgoChr *character;
    P5Vec p;

    character = args->character;
    args->arg[0].ip[0] = args->arg[0].ip[2] = 0;
    if (character->flags & EGO_CHR_MODEL_ONLY) {
        return;
    }
    MsGetChrPos(character->id, &p);
    sceVu0SubVector(&p, args->arg[1].v, &p);
    args->arg[0].ip[1] = ego_rad_to_angle16(ego_dir_rad_to_yaw(ego_vec_angle_xz(&p)));
}

void EgoChr_get_yaw16(register EgoChrArgs *args)
{
    EgoChr *character;

    character = args->character;
    args->arg[0].ip[0] = args->arg[0].ip[2] = 0;
    if (character->flags & EGO_CHR_MODEL_ONLY) {
        args->arg[0].ip[1] = ego_rad_to_angle16(ego_dir_rad_to_yaw(Ch_GetRot((Chr *)character->chr)));
    } else {
        args->arg[0].ip[1] = ego_chr_get_yaw16(character->id);
    }
}

void EgoChr_face_pos(register EgoChrArgs *args)
{
    EgoChr *character;
    P5Vec p;
    int r;

    character = args->character;
    if (character->flags & EGO_CHR_MODEL_ONLY) {
    } else {
        MsGetChrPos(character->id, &p);
        sceVu0SubVector(&p, args->arg[0].v, &p);
        MsSetChrRot(character->id, ego_vec_angle_xz(&p));
    }
    r = 0;
}

void EgoChr_set_rot(register EgoChrArgs *args)
{
    EgoChr *character;
    int r;

    character = args->character;
    if (character->flags & EGO_CHR_MODEL_ONLY) {
    } else {
        MsSetChrRot(character->id, args->arg[0].f);
    }
    r = 0;
}

void EgoChr_start_motion_move(register EgoChrArgs *args)
{
    EgoChr *character;
    P5Vec d;
    float f;

    character = args->character;
    if (character->flags & EGO_CHR_MODEL_ONLY) {
        return;
    }
    character->moveFramesLeft = MsEffectSetMotion(character->id, args->arg[0].i);
    character->moveFrames = character->moveFramesLeft;
    MsGetChrPos(character->id, &character->moveFrom);
    sceVu0SubVector(&d, args->arg[1].v, &character->moveFrom);
    f = ego_vec3_len(&d);
    f = (f - args->arg[2].f) / f;
    sceVu0ScaleVector(&d, &d, f);
    sceVu0AddVector(&character->moveTarget, &character->moveFrom, &d);
    character->flags |= EGO_CHR_MOVE;
    character->flags &= ~EGO_CHR_FOLLOW;
}

void EgoChr_start_motion_move_delayed(register EgoChrArgs *args)
{
    EgoChr *character;
    P5Vec d;
    float f;

    character = args->character;
    character->moveDelay = args->arg[3].h;
    if (character->flags & EGO_CHR_MODEL_ONLY) {
        return;
    }
    character->moveFramesLeft = MsEffectSetMotion(character->id, args->arg[0].i) - args->arg[3].i;
    character->moveFrames = character->moveFramesLeft;
    MsGetChrPos(character->id, &character->moveFrom);
    sceVu0SubVector(&d, args->arg[1].v, &character->moveFrom);
    f = ego_vec3_len(&d);
    f = (f - args->arg[2].f) / f;
    sceVu0ScaleVector(&d, &d, f);
    sceVu0AddVector(&character->moveTarget, &character->moveFrom, &d);
    character->flags |= EGO_CHR_MOVE;
    character->flags &= ~EGO_CHR_FOLLOW;
}

void EgoChr_set_transparent(register EgoChrArgs *args)
{
    if (args->character->flags & EGO_CHR_MODEL_ONLY) {
        Ch_SetHideEffect((Chr *)args->character->chr, 0);
        Ch_SetTransparent((Chr *)args->character->chr, args->arg[0].f, args->arg[1].i);
    } else {
        MsSetChrVisible(args->character->id, 1);
        MsSetChrTransparent(args->character->id, args->arg[0].f, args->arg[1].i);
    }
    if (args->arg[0].f == 0.0f) {
        args->character->hideDelay = args->arg[1].i;
        args->character->flags |= EGO_CHR_HIDE_AFTER_FADE;
    }
}

void EgoChr_check_motion(register EgoChrArgs *args)
{
    if (args->character->flags & EGO_CHR_MODEL_ONLY) {
        args->arg[0].i = Ch_GetWaitMotion((Chr *)args->character->chr);
    } else {
        args->arg[0].i = MsEffectCheckMotion(args->character->id);
    }
}

void EgoChr_play_motion(register EgoChrArgs *args)
{
    EgoChr *character;
    int r;

    character = args->character;
    if (character->flags & EGO_CHR_MODEL_ONLY) {
        Ch_ResetMotion((Chr *)character->chr);
        Ch_SetSequence((Chr *)character->chr, args->arg[0].i);
        character->flags |= EGO_CHR_SEQUENCE_SET;
    } else {
        MsEffectSetMotion(character->id, args->arg[0].i);
    }
    character->loopMotion = args->arg[0].i;
    character->flags |= EGO_CHR_MOTION_PLAYING;
    r = 0;
}

void EgoChr_play_motion_loop(register EgoChrArgs *args)
{
    EgoChr *character;
    int r;

    character = args->character;
    if (args->character->flags & EGO_CHR_MODEL_ONLY) {
        Ch_SetSequence((Chr *)args->character->chr, args->arg[0].i);
        character->flags |= EGO_CHR_SEQUENCE_SET;
    } else {
        MsEffectSetMotion(args->character->id, args->arg[0].i);
    }
    character->loopMotion = args->arg[0].i;
    args->character->flags |= EGO_CHR_LOOP_MOTION | EGO_CHR_MOTION_PLAYING;
    r = 0;
}

void EgoChr_play_motion_then_loop(register EgoChrArgs *args)
{
    EgoChr *character;
    int r;

    character = args->character;
    if (args->character->flags & EGO_CHR_MODEL_ONLY) {
        Ch_SetSequence((Chr *)args->character->chr, args->arg[0].i);
        character->flags |= EGO_CHR_SEQUENCE_SET;
    } else {
        MsEffectSetMotion(args->character->id, args->arg[0].i);
    }
    character->loopMotion = args->arg[1].i;
    args->character->flags |= EGO_CHR_LOOP_MOTION | EGO_CHR_MOTION_PLAYING;
    r = 0;
}

void EgoChr_get_top_pos(register EgoChrArgs *args)
{
    int r;

    if (!(args->character->flags & EGO_CHR_MODEL_ONLY)) {
        MsGetChrTopPos(args->character->id, args->arg[0].v);
    }
    r = 0;
}

void EgoChr_get_btl_pos(register EgoChrArgs *args)
{
    int r;

    if (!(args->character->flags & EGO_CHR_MODEL_ONLY)) {
        MsGetChrBtlPos(args->character->id, args->arg[0].v);
    }
    r = 0;
}

void EgoChr_get_ground_pos(register EgoChrArgs *args)
{
    int r;

    Ch_GetPos((Chr *)args->character->chr, args->arg[0].fp, &args->arg[0].fp[1], &args->arg[0].fp[2]);
    args->arg[0].fp[1] = Ch_GetJimen((Chr *)args->character->chr);
    r = 0;
}

void EgoChr_get_center_pos(register EgoChrArgs *args)
{
    int r;

    if (!(args->character->flags & EGO_CHR_MODEL_ONLY)) {
        MsGetChrCenterPos(args->character->id, args->arg[0].v);
    }
    r = 0;
}

void EgoChr_get_optpos17(register EgoChrArgs *args)
{
    int r;

    Ch_OptposGet((Chr *)args->character->chr, 17, args->arg[0].fp);
    args->arg[0].fp[3] = 1.0f;
    r = 0;
}

void EgoChr_get_optpos17_grounded(register EgoChrArgs *args)
{
    int r;

    Ch_OptposGet((Chr *)args->character->chr, 17, args->arg[0].fp);
    args->arg[0].fp[3] = 1.0f;
    if (args->arg[1].i) {
        args->arg[0].fp[1] = Ch_GetJimen((Chr *)args->character->chr);
    }
    r = 0;
}

void EgoChr_get_pos(register EgoChrArgs *args)
{
    int r;

    Ch_GetPos((Chr *)args->character->chr, args->arg[0].fp, &args->arg[0].fp[1], &args->arg[0].fp[2]);
    r = 0;
}

void EgoChr_get_bone_pos(register EgoChrArgs *args)
{
    int r;

    Ch_ElemGetPos((Chr *)args->character->chr, args->arg[0].i, 0, args->arg[1].v);
    r = 0;
}

void EgoChr_get_bottom_pos(register EgoChrArgs *args)
{
    int r;

    Ch_OptposGetBottom((Chr *)args->character->chr, args->arg[0].p);
    r = 0;
}

void EgoChr_get_optpos(register EgoChrArgs *args)
{
    int r;

    Ch_OptposGet((Chr *)args->character->chr, args->arg[0].i, args->arg[1].fp);
    r = 0;
}

void EgoChr_get_bone_mtx(register EgoChrArgs *args)
{
    int r;

    Ch_ElemGetMatrix((Chr *)args->character->chr, args->arg[0].i, args->arg[1].p);
    r = 0;
}

void EgoChr_get_root_mtx(register EgoChrArgs *args)
{
    int r;

    Ch_GetRootGlobalMatrix((Chr *)args->character->chr, args->arg[0].p);
    r = 0;
}

void EgoChr_init_base(register CharacterNodeInit *args)
{
    EgoChr *character;
    int r;

    character = args->object;
    EgoNode_attach(args);
    character->id = args->characterId;
    character->flags = args->flags;
    character->i6C = 0;
    character->endMotion = 0;
    character->gravity = -1;
    if (args->flags & EGO_CHR_MODEL_ONLY) {
        character->chr = (sptr)AtelGetCharHandleFromBindPC(args->characterId);
    } else {
        character->chr = (sptr)MsGetChrHandle(args->characterId);
    }
    Ch_GetScale((Chr *)character->chr, &character->scale[0], &character->scale[1], &character->scale[2]);
    character->savedRot = Ch_GetRot((Chr *)character->chr);
    r = 0;
}

void EgoChr_init_from_handle_base(register EgoChrArgs *args)
{
    EgoCtrl_init(args);
    args->character->klass = &g_ego_chr_class;
    args->character->flags = args->arg[2].b;
    args->character->chr = (sptr)args->arg[1].chr;
    args->character->flags |= EGO_CHR_FROM_HANDLE;
    args->character->flags |= EGO_CHR_MODEL_ONLY;
}

void EgoChr_restore(register EgoChrArgs *args)
{
    EgoChr *character;
    Chr *weapon;
    int r;

    character = args->character;
    if (!(character->flags & EGO_CHR_MODEL_ONLY)) {
        if (character->gravity != -1) {
            MsSetChrGravity(character->id, character->gravity);
        }
        MsEffectEndMotion(character->id, character->endMotion);
    }
    if (character->flags & EGO_CHR_ORG_MATRIX) {
        Ch_SetOrgMatrix((Chr *)character->chr, 0);
    }
    Ch_SetScale((Chr *)character->chr, 7, character->scale[0], character->scale[1], character->scale[2]);
    Ch_SetRot((Chr *)character->chr, character->savedRot);
    if (character->flags & EGO_CHR_DRAW_FLAGS_SAVED) {
        op_et_draw_flags_restore((Chr *)character->chr);
        Ch_DrawSetSituation((Chr *)character->chr, 0);
        if (!(character->flags & EGO_CHR_MODEL_ONLY)) {
            weapon = MsGetWeaponHandle(character->id, 0);
            if (weapon) {
                Ch_DrawSetSituation(weapon, 0);
            }
            weapon = MsGetWeaponHandle(character->id, 1);
            if (weapon) {
                Ch_DrawSetSituation(weapon, 0);
            }
        }
    }
    r = 0;
}

void EgoChr_visit(register EgoChrArgs *args)
{
    P5Vec p;
    P5Vec q;
    EgoChr *character;
    float g;
    EgoChrOriginVisit m;
    int motionEnded;

    EgoNode_visit(args);
    if (!(args->arg[0].b & 1)) {
        return;
    }
    character = args->character;
    if (character->flags & EGO_CHR_ORG_MATRIX) {
        m.org = character->org;
        m.mark = args->arg[0].bb[1];
        m.org->klass->methods[EGO_NODE_VISIT].visitOrigin(&m);
    }
    if (character->flags & EGO_CHR_MOTION_PLAYING) {
        if (!(character->flags & EGO_CHR_MODEL_ONLY)) {
            motionEnded = MsEffectCheckMotion(character->id);
        } else {
            motionEnded = Ch_GetWaitMotion((Chr *)character->chr);
        }
        if (motionEnded) {
            if (character->flags & EGO_CHR_LOOP_MOTION) {
                if (character->flags & EGO_CHR_MODEL_ONLY) {
                    Ch_SetSequence((Chr *)character->chr, character->loopMotion);
                } else {
                    MsEffectSetMotion(character->id, character->loopMotion);
                }
            } else {
                if (character->flags & EGO_CHR_MODEL_ONLY) {
                } else {
                    MsEffectSetMotion(character->id, 16);
                }
                character->flags &= ~EGO_CHR_MOTION_PLAYING;
            }
        }
    }
motion_done: /* DEBT(GOTO): unreferenced label; at -O0 it emits the nop at +0x1B4 */
    ;
    if ((character->flags & EGO_CHR_HIDE_AFTER_FADE) && character->hideDelay == 0) {
        if (!(character->flags & EGO_CHR_MODEL_ONLY)) {
            MsSetChrVisible(character->id, 0);
        } else {
            Ch_SetHideEffect((Chr *)character->chr, 1);
        }
    }
    character->hideDelay--;
    if (character->flags & EGO_CHR_MOVE) {
        if (!(character->flags & EGO_CHR_MODEL_ONLY)) {
            if (character->moveDelay) {
                character->moveDelay--;
            } else if (character->moveFramesLeft) {
                character->moveFramesLeft--;
                sceVu0SubVector(&p, &character->moveFrom, &character->moveTarget);
                sceVu0DivVector(&p, &p, character->moveFrames);
                sceVu0ScaleVector(&p, &p, character->moveFramesLeft);
                sceVu0AddVector(&p, &character->moveTarget, &p);
                MsSetChrPos(character->id, &p);
            } else {
                character->flags &= ~EGO_CHR_MOVE;
            }
        }
    } else if (character->flags & EGO_CHR_FOLLOW) {
        if (!(character->flags & EGO_CHR_MODEL_ONLY)) {
            MsGetChrPos(character->id, &p);
            sceVu0SubVector(&q, &character->moveTarget, &p);
            sceVu0ScaleVector(&q, &q, character->followRatio);
            q.w = 0.0f;
            sceVu0AddVector(&p, &p, &q);
            MsSetChrPos(character->id, &p);
        }
    } else if (character->flags & EGO_CHR_BOUNCE) {
        if (!(character->flags & EGO_CHR_MODEL_ONLY)) {
            character->bounceSpeed -= character->bounceGravity;
            if (character->bounceSpeed >= 0.0f) {
                character->bounceSpeed -= (character->bounceSpeed - character->bounceDrag) * character->bounceDrag;
            } else {
                character->bounceSpeed += (character->bounceSpeed - character->bounceDrag) * character->bounceDrag;
            }
            MsGetChrPos(character->id, &p);
            p.y -= character->bounceSpeed;
            g = MsGetChrGround(character->id);
            if (MsGetChrFly(character->id)) {
                g += MsGetChrBtlPosHeight(character->id);
            }
            if (p.y >= g) {
                character->flags |= EGO_CHR_BOUNCE_LANDED;
                if (--character->bouncesLeft) {
                    character->bounceSpeed = character->bounceStart * character->bounceKeep;
                    p.y = g - character->bounceSpeed;
                } else {
                    MsSetChrGravity(character->id, character->gravity);
                    character->flags &= ~EGO_CHR_BOUNCE;
                    p.y = g;
                }
            }
            MsSetChrPos(character->id, &p);
        }
    }
}
