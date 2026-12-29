/* Battle-effect character command library (TU rank 1, family F2), 113 containers.
 * Compiled with -O0. In file09047 this unit spans 0x01B04A98..0x01B071D8;
 * the vector-length helper at 0x01B071D8 is registered as vector_length.c.
 * Every command handler takes its argument block in s0 (`register`); the dead `r = 0;` stores
 * are in the original code (-O0 keeps them). */
#include "character_commands.h"
#include "shared/character/character_node_init.h"

float ego_vec3_len(P5Vec *v);
void EgoCtrl_init(EgoChrArgs *a);
void EgoNode_attach(CharacterNodeInit *a);
void EgoNode_visit(EgoChrArgs *a);
float ego_vec_angle_xz(P5Vec *v);
float ego_dir_rad_to_yaw(float f);
int ego_rad_to_angle16(float f);
int ego_chr_get_yaw16(int id);
#ifdef FFX_EFFECT_CLOTH_RESET
void Ch_ClothReset(Chr *chr);
#endif

void EgoChr_cloth_reset(register EgoChrArgs *a)
{
    EgoChr *c;
    Chr *w; /* DEBT(PADDING): unused, keeps r at 8(s8) like EgoChr_calc_elements */
    int r;

    c = a->c;
#ifdef FFX_EFFECT_CLOTH_RESET
    Ch_ClothReset((Chr *)c->chr);
#else
    Ch_ClothReset2((Chr *)c->chr);
#endif
    r = 0;
}

void EgoChr_calc_elements(register EgoChrArgs *a)
{
    EgoChr *c;
    Chr *w;
    int r;

    c = a->c;
    Ch_CalcElement((Chr *)c->chr);
    if (!(c->flags & 1)) {
        w = MsGetWeaponHandle(c->id, 0);
        if (w) {
            Ch_CalcElement(w);
        }
        w = MsGetWeaponHandle(c->id, 1);
        if (w) {
            Ch_CalcElement(w);
        }
    }
    r = 0;
}

void EgoChr_get_scale(register EgoChrArgs *a)
{
    EgoChr *c;

    c = a->c;
    if (c->flags & 1) {
        a->a[0].fp[0] = Ch_GetScaleX((Chr *)c->chr);
        a->a[0].fp[1] = Ch_GetScaleY((Chr *)c->chr);
        a->a[0].fp[2] = Ch_GetScaleZ((Chr *)c->chr);
    } else {
        MsGetChrScale(c->id, a->a[0].fp);
    }
    a->a[0].fp[3] = Ch_GetDataScale((Chr *)c->chr) * 0.001f;
}

void EgoChr_get_clamped_width(register EgoChrArgs *a)
{
    EgoChr *c;

    c = a->c;
    if (c->flags & 1) {
        a->a[0].fp[0] = 1.0f;
        a->a[0].fp[1] = 1.0f;
        a->a[0].fp[2] = 1.0f;
    } else {
        a->a[0].fp[0] = 1.0f;
        a->a[0].fp[1] = 1.0f;
        a->a[0].fp[2] = 1.0f;
    }
    a->a[0].fp[3] = MsGetChrWidth(c->id);
    if (a->a[0].fp[3] < a->a[1].f) {
        a->a[0].fp[3] = a->a[1].f;
    }
    if (a->a[0].fp[3] > a->a[2].f) {
        a->a[0].fp[3] = a->a[2].f;
    }
}

void EgoChr_set_gravity(register EgoChrArgs *a)
{
    EgoChr *c;
    int r;

    c = a->c;
    if (a->a[0].i) {
        c->gravity = MsSetChrGravity(c->id, 1);
    } else {
        c->gravity = MsSetChrGravity(c->id, 0);
    }
    r = 0;
}

void EgoChr_set_clip(register EgoChrArgs *a)
{
    EgoChr *c;
    int r;

    c = a->c;
    Ch_EnClip((Chr *)c->chr, a->a[0].i);
    r = 0;
}

void EgoChr_set_draw_situation(register EgoChrArgs *a)
{
    EgoChr *c;
    Chr *w;
    int r;

    c = a->c;
    Ch_DrawSetSituation((Chr *)c->chr, a->a[0].b);
    if (!(c->flags & 1)) {
        w = MsGetWeaponHandle(c->id, 0);
        if (w) {
            Ch_DrawSetSituation(w, a->a[0].b);
        }
        w = MsGetWeaponHandle(c->id, 1);
        if (w) {
            Ch_DrawSetSituation(w, a->a[0].b);
        }
    }
    if (a->a[0].b) {
        op_et_draw_flags_save((Chr *)c->chr);
        c->flags |= 0x800;
    } else {
        c->flags &= ~0x800;
    }
    r = 0;
}

void EgoChr_set_draw_en_effect(register EgoChrArgs *a)
{
    EgoChr *c;
    int r;

    c = a->c;
    Ch_DrawEnEffect((Chr *)c->chr, a->a[0].i == 0);
    r = 0;
}

void EgoChr_set_hide(register EgoChrArgs *a)
{
    EgoChr *c;
    int r;

    c = a->c;
    if (c->flags & 1) {
        Ch_SetHideEffect((Chr *)c->chr, a->a[0].i);
    } else {
        MsSetChrVisible(c->id, a->a[0].i == 0);
    }
    r = 0;
}

void EgoChr_set_shade_color(register EgoChrArgs *a)
{
    EgoChr *c;
    int r;

    c = a->c;
    Ch_SetShadeCol((Chr *)c->chr, a->a[0].f, a->a[1].f, a->a[2].f, a->a[3].i);
    r = 0;
}

void EgoChr_start_bounce(register EgoChrArgs *a)
{
    EgoChr *c;
    P5Vec pos;

    c = a->c;
    if (c->flags & 1) {
    } else {
        c->h96 = a->a[3].b;
        c->f84 = a->a[0].f;
        c->f7C = a->a[0].f;
        c->f80 = a->a[1].f;
        c->f88 = a->a[4].f;
        c->f8C = a->a[2].f;
        c->gravity = MsSetChrGravity(c->id, 0);
        c->flags |= 0x40;
        MsGetChrPos(c->id, &pos);
    }
    c->flags &= ~0x400;
}

void EgoChr_set_pos(register EgoChrArgs *a)
{
    EgoChr *c;
    int r;

    c = a->c;
    if (c->flags & 1) {
    } else {
        MsSetChrPos(c->id, a->a[0].v);
    }
    r = 0;
}

void EgoChr_set_org_mtx(register EgoChrArgs *a)
{
    EgoChr *c;

    c = a->c;
    Ch_SetOrgMatrix((Chr *)c->chr, a->a[0].org->world);
    c->org = a->a[0].org;
    c->flags |= 0x10;
}

void EgoChr_clear_org_mtx(register EgoChrArgs *a)
{
    EgoChr *c;
    int r;

    c = a->c;
    if (c->flags & 1) {
    } else {
        Ch_SetOrgMatrix((Chr *)c->chr, 0);
        c->flags &= ~0x10;
        MsSetChrPos(c->id, &c->org->world[3]);
    }
    r = 0;
}

void EgoChr_start_return_lerp(register EgoChrArgs *a)
{
    EgoChr *c;

    c = a->c;
    if (c->flags & 1) {
        return;
    }
    sceVu0CopyVector(&c->pos30, &c->pos20);
    c->f78 = a->a[0].f;
    c->flags |= 8;
}

void EgoChr_start_lerp_to(register EgoChrArgs *a)
{
    EgoChr *c;

    c = a->c;
    if (c->flags & 1) {
        return;
    }
    MsGetChrPos(c->id, &c->pos20);
    sceVu0CopyVector(&c->pos30, a->a[0].v);
    c->f78 = a->a[1].f;
    c->flags |= 8;
}

void EgoChr_start_lerp_offset(register EgoChrArgs *a)
{
    EgoChr *c;

    c = a->c;
    if (c->flags & 1) {
        return;
    }
    MsGetChrPos(c->id, &c->pos20);
    a->a[0].fp[3] = 0.0f;
    sceVu0AddVector(&c->pos30, &c->pos20, a->a[0].v);
    c->f78 = a->a[1].f;
    c->flags |= 8;
}

void EgoChr_get_dist_to_chr(register EgoChrArgs *a)
{
    EgoChr *c;
    P5Vec p;
    P5Vec q;

    c = a->c;
    if (c->flags & 1) {
        return;
    }
    MsGetChrPos(c->id, &p);
    MsGetChrPos(a->a[1].i, &q);
    sceVu0SubVector(&p, &p, &q);
    a->a[0].f = ego_vec3_len(&p);
}

void EgoChr_calc_arc_height_to_chr(register EgoChrArgs *a)
{
    EgoChr *c;
    P5Vec p;
    P5Vec q;
    float cs;
    float sn;
    float tn;

    c = a->c;
    if (c->flags & 1) {
        return;
    }
    cs = eff_sin_t[((a->a[2].i + 0x4000) & 0xFFFF) >> 4];
    sn = eff_sin_t[(a->a[2].i & 0xFFFF) >> 4];
    tn = sn / cs;
    MsGetChrPos(c->id, &p);
    MsGetChrPos(a->a[1].i, &q);
    sceVu0SubVector(&q, &p, &q);
    sn = ego_vec3_len(&q);
    cs = sn / cs;
    sn = tn * cs;
    a->a[0].f = sn - q.y;
}

void EgoChr_calc_arc_height_to_pos(register EgoChrArgs *a)
{
    EgoChr *c;
    P5Vec p;
    P5Vec q;
    float cs;
    float sn;
    float tn;

    c = a->c;
    if (c->flags & 1) {
        return;
    }
    cs = eff_sin_t[((a->a[2].i + 0x4000) & 0xFFFF) >> 4];
    sn = eff_sin_t[(a->a[2].i & 0xFFFF) >> 4];
    tn = sn / cs;
    MsGetChrPos(c->id, &p);
    sceVu0SubVector(&q, &p, a->a[1].v);
    sn = ego_vec3_len(&q);
    cs = sn / cs;
    sn = tn * cs;
    a->a[0].f = sn - q.y;
}

void EgoChr_get_yaw16_to_pos(register EgoChrArgs *a)
{
    EgoChr *c;
    P5Vec p;

    c = a->c;
    a->a[0].ip[0] = a->a[0].ip[2] = 0;
    if (c->flags & 1) {
        return;
    }
    MsGetChrPos(c->id, &p);
    sceVu0SubVector(&p, a->a[1].v, &p);
    a->a[0].ip[1] = ego_rad_to_angle16(ego_dir_rad_to_yaw(ego_vec_angle_xz(&p)));
}

void EgoChr_get_yaw16(register EgoChrArgs *a)
{
    EgoChr *c;

    c = a->c;
    a->a[0].ip[0] = a->a[0].ip[2] = 0;
    if (c->flags & 1) {
        a->a[0].ip[1] = ego_rad_to_angle16(ego_dir_rad_to_yaw(Ch_GetRot((Chr *)c->chr)));
    } else {
        a->a[0].ip[1] = ego_chr_get_yaw16(c->id);
    }
}

void EgoChr_face_pos(register EgoChrArgs *a)
{
    EgoChr *c;
    P5Vec p;
    int r;

    c = a->c;
    if (c->flags & 1) {
    } else {
        MsGetChrPos(c->id, &p);
        sceVu0SubVector(&p, a->a[0].v, &p);
        MsSetChrRot(c->id, ego_vec_angle_xz(&p));
    }
    r = 0;
}

void EgoChr_set_rot(register EgoChrArgs *a)
{
    EgoChr *c;
    int r;

    c = a->c;
    if (c->flags & 1) {
    } else {
        MsSetChrRot(c->id, a->a[0].f);
    }
    r = 0;
}

void EgoChr_start_motion_move(register EgoChrArgs *a)
{
    EgoChr *c;
    P5Vec d;
    float f;

    c = a->c;
    if (c->flags & 1) {
        return;
    }
    c->motion = MsEffectSetMotion(c->id, a->a[0].i);
    c->f74 = c->motion;
    MsGetChrPos(c->id, &c->pos20);
    sceVu0SubVector(&d, a->a[1].v, &c->pos20);
    f = ego_vec3_len(&d);
    f = (f - a->a[2].f) / f;
    sceVu0ScaleVector(&d, &d, f);
    sceVu0AddVector(&c->pos30, &c->pos20, &d);
    c->flags |= 4;
    c->flags &= ~8;
}

void EgoChr_start_motion_move_delayed(register EgoChrArgs *a)
{
    EgoChr *c;
    P5Vec d;
    float f;

    c = a->c;
    c->h98 = a->a[3].h;
    if (c->flags & 1) {
        return;
    }
    c->motion = MsEffectSetMotion(c->id, a->a[0].i) - a->a[3].i;
    c->f74 = c->motion;
    MsGetChrPos(c->id, &c->pos20);
    sceVu0SubVector(&d, a->a[1].v, &c->pos20);
    f = ego_vec3_len(&d);
    f = (f - a->a[2].f) / f;
    sceVu0ScaleVector(&d, &d, f);
    sceVu0AddVector(&c->pos30, &c->pos20, &d);
    c->flags |= 4;
    c->flags &= ~8;
}

void EgoChr_set_transparent(register EgoChrArgs *a)
{
    if (a->c->flags & 1) {
        Ch_SetHideEffect((Chr *)a->c->chr, 0);
        Ch_SetTransparent((Chr *)a->c->chr, a->a[0].f, a->a[1].i);
    } else {
        MsSetChrVisible(a->c->id, 1);
        MsSetChrTransparent(a->c->id, a->a[0].f, a->a[1].i);
    }
    if (a->a[0].f == 0.0f) {
        a->c->i5C = a->a[1].i;
        a->c->flags |= 2;
    }
}

void EgoChr_check_motion(register EgoChrArgs *a)
{
    if (a->c->flags & 1) {
        a->a[0].i = Ch_GetWaitMotion((Chr *)a->c->chr);
    } else {
        a->a[0].i = MsEffectCheckMotion(a->c->id);
    }
}

void EgoChr_play_motion(register EgoChrArgs *a)
{
    EgoChr *c;
    int r;

    c = a->c;
    if (c->flags & 1) {
        Ch_ResetMotion((Chr *)c->chr);
        Ch_SetSequence((Chr *)c->chr, a->a[0].i);
        c->flags |= 0x200;
    } else {
        MsEffectSetMotion(c->id, a->a[0].i);
    }
    c->i64 = a->a[0].i;
    c->flags |= 0x100;
    r = 0;
}

void EgoChr_play_motion_loop(register EgoChrArgs *a)
{
    EgoChr *c;
    int r;

    c = a->c;
    if (a->c->flags & 1) {
        Ch_SetSequence((Chr *)a->c->chr, a->a[0].i);
        c->flags |= 0x200;
    } else {
        MsEffectSetMotion(a->c->id, a->a[0].i);
    }
    c->i64 = a->a[0].i;
    a->c->flags |= 0x120;
    r = 0;
}

void EgoChr_play_motion_then_loop(register EgoChrArgs *a)
{
    EgoChr *c;
    int r;

    c = a->c;
    if (a->c->flags & 1) {
        Ch_SetSequence((Chr *)a->c->chr, a->a[0].i);
        c->flags |= 0x200;
    } else {
        MsEffectSetMotion(a->c->id, a->a[0].i);
    }
    c->i64 = a->a[1].i;
    a->c->flags |= 0x120;
    r = 0;
}

void EgoChr_get_top_pos(register EgoChrArgs *a)
{
    int r;

    if (!(a->c->flags & 1)) {
        MsGetChrTopPos(a->c->id, a->a[0].v);
    }
    r = 0;
}

void EgoChr_get_btl_pos(register EgoChrArgs *a)
{
    int r;

    if (!(a->c->flags & 1)) {
        MsGetChrBtlPos(a->c->id, a->a[0].v);
    }
    r = 0;
}

void EgoChr_get_ground_pos(register EgoChrArgs *a)
{
    int r;

    Ch_GetPos((Chr *)a->c->chr, a->a[0].fp, &a->a[0].fp[1], &a->a[0].fp[2]);
    a->a[0].fp[1] = Ch_GetJimen((Chr *)a->c->chr);
    r = 0;
}

void EgoChr_get_center_pos(register EgoChrArgs *a)
{
    int r;

    if (!(a->c->flags & 1)) {
        MsGetChrCenterPos(a->c->id, a->a[0].v);
    }
    r = 0;
}

void EgoChr_get_optpos17(register EgoChrArgs *a)
{
    int r;

    Ch_OptposGet((Chr *)a->c->chr, 17, a->a[0].fp);
    a->a[0].fp[3] = 1.0f;
    r = 0;
}

void EgoChr_get_optpos17_grounded(register EgoChrArgs *a)
{
    int r;

    Ch_OptposGet((Chr *)a->c->chr, 17, a->a[0].fp);
    a->a[0].fp[3] = 1.0f;
    if (a->a[1].i) {
        a->a[0].fp[1] = Ch_GetJimen((Chr *)a->c->chr);
    }
    r = 0;
}

void EgoChr_get_pos(register EgoChrArgs *a)
{
    int r;

    Ch_GetPos((Chr *)a->c->chr, a->a[0].fp, &a->a[0].fp[1], &a->a[0].fp[2]);
    r = 0;
}

void EgoChr_get_bone_pos(register EgoChrArgs *a)
{
    int r;

    Ch_ElemGetPos((Chr *)a->c->chr, a->a[0].i, 0, a->a[1].v);
    r = 0;
}

void EgoChr_get_bottom_pos(register EgoChrArgs *a)
{
    int r;

    Ch_OptposGetBottom((Chr *)a->c->chr, a->a[0].p);
    r = 0;
}

void EgoChr_get_optpos(register EgoChrArgs *a)
{
    int r;

    Ch_OptposGet((Chr *)a->c->chr, a->a[0].i, a->a[1].fp);
    r = 0;
}

void EgoChr_get_bone_mtx(register EgoChrArgs *a)
{
    int r;

    Ch_ElemGetMatrix((Chr *)a->c->chr, a->a[0].i, a->a[1].p);
    r = 0;
}

void EgoChr_get_root_mtx(register EgoChrArgs *a)
{
    int r;

    Ch_GetRootGlobalMatrix((Chr *)a->c->chr, a->a[0].p);
    r = 0;
}

void EgoChr_init_base(register CharacterNodeInit *a)
{
    EgoChr *c;
    int r;

    c = a->object;
    EgoNode_attach(a);
    c->id = a->characterId;
    c->flags = a->flags;
    c->i6C = 0;
    c->i70 = 0;
    c->gravity = -1;
    if (a->flags & 1) {
        c->chr = (sptr)AtelGetCharHandleFromBindPC(a->characterId);
    } else {
        c->chr = (sptr)MsGetChrHandle(a->characterId);
    }
    Ch_GetScale((Chr *)c->chr, &c->scale[0], &c->scale[1], &c->scale[2]);
    c->f90 = Ch_GetRot((Chr *)c->chr);
    r = 0;
}

void EgoChr_init_from_handle_base(register EgoChrArgs *a)
{
    EgoCtrl_init(a);
    a->c->klass = &g_ego_chr_class;
    a->c->flags = a->a[2].b;
    a->c->chr = (sptr)a->a[1].chr;
    a->c->flags |= 0x80;
    a->c->flags |= 1;
}

void EgoChr_restore(register EgoChrArgs *a)
{
    EgoChr *c;
    Chr *w;
    int r;

    c = a->c;
    if (!(c->flags & 1)) {
        if (c->gravity != -1) {
            MsSetChrGravity(c->id, c->gravity);
        }
        MsEffectEndMotion(c->id, c->i70);
    }
    if (c->flags & 0x10) {
        Ch_SetOrgMatrix((Chr *)c->chr, 0);
    }
    Ch_SetScale((Chr *)c->chr, 7, c->scale[0], c->scale[1], c->scale[2]);
    Ch_SetRot((Chr *)c->chr, c->f90);
    if (c->flags & 0x800) {
        op_et_draw_flags_restore((Chr *)c->chr);
        Ch_DrawSetSituation((Chr *)c->chr, 0);
        if (!(c->flags & 1)) {
            w = MsGetWeaponHandle(c->id, 0);
            if (w) {
                Ch_DrawSetSituation(w, 0);
            }
            w = MsGetWeaponHandle(c->id, 1);
            if (w) {
                Ch_DrawSetSituation(w, 0);
            }
        }
    }
    r = 0;
}

void EgoChr_visit(register EgoChrArgs *a)
{
    P5Vec p;
    P5Vec q;
    EgoChr *c;
    float g;
    EgoChrOriginVisit m;
    int w;

    EgoNode_visit(a);
    if (!(a->a[0].b & 1)) {
        return;
    }
    c = a->c;
    if (c->flags & 0x10) {
        m.org = c->org;
        m.mark = a->a[0].bb[1];
        m.org->klass->methods[EGO_NODE_VISIT].visitOrigin(&m);
    }
    if (c->flags & 0x100) {
        if (!(c->flags & 1)) {
            w = MsEffectCheckMotion(c->id);
        } else {
            w = Ch_GetWaitMotion((Chr *)c->chr);
        }
        if (w) {
            if (c->flags & 0x20) {
                if (c->flags & 1) {
                    Ch_SetSequence((Chr *)c->chr, c->i64);
                } else {
                    MsEffectSetMotion(c->id, c->i64);
                }
            } else {
                if (c->flags & 1) {
                } else {
                    MsEffectSetMotion(c->id, 16);
                }
                c->flags &= ~0x100;
            }
        }
    }
motion_done: /* DEBT(GOTO): unreferenced label; at -O0 it emits the nop at +0x1B4 */
    ;
    if ((c->flags & 2) && c->i5C == 0) {
        if (!(c->flags & 1)) {
            MsSetChrVisible(c->id, 0);
        } else {
            Ch_SetHideEffect((Chr *)c->chr, 1);
        }
    }
    c->i5C--;
    if (c->flags & 4) {
        if (!(c->flags & 1)) {
            if (c->h98) {
                c->h98--;
            } else if (c->motion) {
                c->motion--;
                sceVu0SubVector(&p, &c->pos20, &c->pos30);
                sceVu0DivVector(&p, &p, c->f74);
                sceVu0ScaleVector(&p, &p, c->motion);
                sceVu0AddVector(&p, &c->pos30, &p);
                MsSetChrPos(c->id, &p);
            } else {
                c->flags &= ~4;
            }
        }
    } else if (c->flags & 8) {
        if (!(c->flags & 1)) {
            MsGetChrPos(c->id, &p);
            sceVu0SubVector(&q, &c->pos30, &p);
            sceVu0ScaleVector(&q, &q, c->f78);
            q.w = 0.0f;
            sceVu0AddVector(&p, &p, &q);
            MsSetChrPos(c->id, &p);
        }
    } else if (c->flags & 0x40) {
        if (!(c->flags & 1)) {
            c->f7C -= c->f80;
            if (c->f7C >= 0.0f) {
                c->f7C -= (c->f7C - c->f8C) * c->f8C;
            } else {
                c->f7C += (c->f7C - c->f8C) * c->f8C;
            }
            MsGetChrPos(c->id, &p);
            p.y -= c->f7C;
            g = MsGetChrGround(c->id);
            if (MsGetChrFly(c->id)) {
                g += MsGetChrBtlPosHeight(c->id);
            }
            if (p.y >= g) {
                c->flags |= 0x400;
                if (--c->h96) {
                    c->f7C = c->f84 * c->f88;
                    p.y = g - c->f7C;
                } else {
                    MsSetChrGravity(c->id, c->gravity);
                    c->flags &= ~0x40;
                    p.y = g;
                }
            }
            MsSetChrPos(c->id, &p);
        }
    }
}
