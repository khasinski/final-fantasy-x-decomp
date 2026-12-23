#include "animated_particle_slot.h"

#include "ovl_resident.h"
typedef struct {
    float v[4];
} Vec4_09435;

typedef struct {
    u8 pad0[0x750];
    Vec4_09435 v750;           /* 0x750 */
    Vec4_09435 v760;           /* 0x760 */
    Vec4_09435 v770;           /* 0x770 */
    Vec4_09435 v780;           /* 0x780 */
    u8 pad790[0x20];
    Vec4_09435 v7B0;           /* 0x7B0 */
    Vec4_09435 v7C0;           /* 0x7C0 */
    u8 pad7D0[0x180];
    float f950;          /* 0x950 */
    int w954;            /* 0x954 */
    int w958;            /* 0x958 */
    int w95C;            /* 0x95C */
    int w960;            /* 0x960 */
    int w964;            /* 0x964 */
    int w968;            /* 0x968 */
    int w96C;            /* 0x96C */
    int w970;            /* 0x970 */
    int w974;            /* 0x974 */
    int w978;            /* 0x978 */
    int w97C;            /* 0x97C */
    int w980;            /* 0x980 */
    u8 targets[0x10];    /* 0x984 */
} Sub9435;

typedef struct {
    u8 pad0[0x280];
    Sub9435 sub;         /* 0x280 */
} Work9435_09435_1e48;

extern Work9435_09435_1e48 *D_01B09248;
struct Oef2Hdr;
extern struct Oef2Hdr D_01B0ED00;

extern void MsSetAllBodyHit(int);
extern void MsSetChrMoveFlagAll(int);

extern void effect_target_get_pos(int, Vec4_09435 *, int);
extern void effect_target_set_pos(int, Vec4_09435 *);
extern void effect_target_set_move_flag(int, int);
extern void effect_get_map_center(Vec4_09435 *);
extern int effect_targets_pick_weighted_hits(u8 *);
extern float curve_blend_5pt(float, float, float, float, float, float);
extern float vec3_distance_xz(Vec4_09435 *, Vec4_09435 *);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

int slice_dice_near_waypoint_xz(Sub9435 *sub)
{
    Vec4_09435 pos;

    effect_target_get_pos(-1, &pos, 0);
    return vec3_distance_xz(&pos, &sub->v770) < 30.0f;
}

int slice_dice_near_dest_xz(Sub9435 *sub)
{
    Vec4_09435 pos;

    effect_target_get_pos(-1, &pos, 0);
    return vec3_distance_xz(&pos, &sub->v750) < 30.0f;
}

void slice_dice_combo_init(void)
{
    Work9435_09435_1e48 *w = D_01B09248;
    Sub9435 *sub = &w->sub;

    sub->w95C = effect_targets_pick_weighted_hits(sub->targets);
    sub->w958 = 0;
    sub->w96C = 0;
    sub->w980 = 0;
    if (sub->w970 != -1) {
        sub->w96C = 3;
    } else {
        MsSetAllBodyHit(1);
    }
    MsSetChrMoveFlagAll(0);
    effect_target_set_move_flag(-1, 1);
}

void slice_dice_set_pos_clamped(Vec4_09435 *pos)
{
    Sub9435 *sub = &D_01B09248->sub;

    if (sub->w978 == 1) {
        Vec4_09435 center;
        effect_get_map_center(&center);
        if (vec3_distance_xz(&center, pos) >= sub->f950 - 2.0f) {
            return;
        }
    }
    effect_target_set_pos(-1, pos);
}

int slice_dice_dash_step_xz(Sub9435 *sub)
{
    Vec4_09435 pos;

    if (sub->w964 == 0 || sub->w960 <= 0) {
        return 1;
    }
    effect_target_get_pos(-1, &pos, 0);
    pos.v[0] += sub->v780.v[0];
    pos.v[2] += sub->v780.v[2];
    slice_dice_set_pos_clamped(&pos);
    sub->w960--;
    return sub->w960 <= 0;
}

void slice_dice_emit_skid_dust(void)
{
    Vec4_09435 pos;
    ShapeAnimation *tex;
    int i;

    tex = op_oef2_a_get(&D_01B0ED00, 9, 0);
    effect_target_get_pos(-1, &pos, 3);
    pos.v[1] -= 2.0f;
    for (i = 0; i < 1; i++) {
        AnimatedParticleSlot *p = animated_particle_pool_alloc();
        if (p == 0) {
            break;
        }
        shape_player_init(&p->animation, tex);
        p->pos[0] = pos.v[0] + op_random(5.0f);
        p->pos[1] = pos.v[1];
        p->pos[2] = pos.v[2] + op_random(5.0f);
        p->pos[3] = 1.0f;
        p->velocity[0] = op_random(0.25f);
        p->velocity[1] = -op_random_p(0.25f);
        p->velocity[2] = op_random(0.25f);
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = 0.01f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (op_random(0.2f) + 1.0f) * 0.4f;
        p->life = 0x20;
        p->colorDuration = 0;
    }
}

int slice_dice_decel_step(Sub9435 *sub)
{
    Vec4_09435 pos;
    float t;
    int i;

    if (sub->w960 > 0) {
        sub->w960--;
    }
    t = (float)sub->w960 / (float)sub->w964;
    for (i = 0; i < 3; i++) {
        float d = sub->v7C0.v[i] - sub->v7B0.v[i];
        pos.v[i] = sub->v7B0.v[i] + curve_blend_5pt(d, d * 1.1f, d * 0.8f, d * 0.4f, 0.0f, t);
    }
    slice_dice_set_pos_clamped(&pos);
    if (sub->w960 < 20) {
        slice_dice_emit_skid_dust();
    }
    return sub->w960 <= 0;
}
