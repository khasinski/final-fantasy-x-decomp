#include "particle_part_scene.h"
#include "vu0.h"
#include "ovl_resident.h"
#include "externs.h"

static __inline__ void copy_first_position(float *dest, float *src)
{
    /* DEBT(REG): Keep the first position destination in s7. */
    MMI_COPY_VEC_A3(dest, src);
}

static __inline__ void copy_middle_position(float *dest, float *src)
{
    /* DEBT(REG): Carry the middle position source in fp. */
    MMI_COPY_VEC_A3(dest, src);
}

static __inline__ void copy_last_position(P8PObj *part, float *src)
{
    float *rs = src;
    MMI_COPY_LQ_A3_SRC(rs);
    /* DEBT(ORDER): Keep lq/sq split so ee-gcc preserves spill-slot order 4(sp)/8(sp)/0(sp) (merging rotates slots to 8/0/4). */
    MMI_COPY_SQ_A3(part->trans.f);
}

extern PartScene9348 *D_01B0AB88;
extern int D_01B01008[];
extern u8 D_01B01028[];
extern void ifrit_summon_emblem_lift_cb(P8PObj *);

extern P8PObj *particle_mgr_start(void *, P8PObj *, int, int, int, P8PObjFn, float);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_screen_fade_gray_start(void *, float, float, int, int);
extern void effect_screen_blur_start(BlurTrack *, int);
extern void effect_screen_shake_start(ParticleShake *, int);

void ifrit_summon_eruption_intro_start(void)
{
    PartScene9348 *s;
    int id;
    float half;
    float opacity;
    int found;
    int i;
    int *p;
    float y;
    float base_y;
    P8PObj *sub1;
    P8PObj *sub2;
    BlurTrack *firstBlur;
    BlurTrack *secondBlur;
    ParticleShake *p15C8;

    s = D_01B0AB88;
    s->liftVelocity = 0.0f;
    id = MsGetBattleScene();
    found = -1;
    i = 0;
    p = D_01B01008;
    while (*p != -1) {
        if (*p == id) {
            found = i;
            break;
        }
        p++;
        i++;
    }

    y = s->vec1580[1];
    if (found != -1) base_y = y - 0.2f; else base_y = y;

    particle_mgr_start(D_01B0A9C0, &s->parts.objects[0], 0, 0, 0, 0, 0.035f);
    copy_first_position(s->parts.objects[0].trans.f, s->vec1580);
    s->parts.objects[0].trans.f[1] -= 12.0f;
    s->parts.objects[0].rot.v.y = s->f1840;
    s->parts.objects[0].offset.v.x = -0.5f;
    s->parts.objects[0].on_tick = ifrit_summon_emblem_lift_cb;

    sub2 = &s->parts.objects[2];
    particle_mgr_start(D_01B0A9C0, sub2, 2, 0x98, 0, 0, 0.003f);
    copy_last_position(sub2, s->vec1580);
    sub2->rot.v.y = s->f1840;
    sub2->trans.f[1] = base_y - 0.2f;

    sub1 = &s->parts.objects[1];
    particle_mgr_start(D_01B0A9C0, sub1, 1, 0x66, 0, 0, 0.035f);
    copy_middle_position(sub1->trans.f, s->vec1580);

    effect_sound_seq_init(s->buf1800, D_01C00590, D_01B01028);
    half = 0.5f;
    sub1->rot.v.y = s->f1840;
    sub1->attachment = s->buf1800;
    sub1->trans.f[1] = base_y - half;
    opacity = -0.7f;
    sub1->offset.v.x = opacity;
    effect_screen_fade_gray_start(s->buf1630, 1.0f, half, 0x1E, 0);

    firstBlur = &s->blurs[0];
    firstBlur->start = 0x50;
    s->blurs[0].onFinish = 0;
    firstBlur->end = 0;
    firstBlur->delay = 0x89;
    effect_screen_blur_start(firstBlur, 0x1C);

    secondBlur = &s->blurs[1];
    secondBlur->start = 0x50;
    secondBlur->delay = 0xCC;
    s->blurs[1].onFinish = 0;
    secondBlur->end = 0x28;
    effect_screen_blur_start(secondBlur, 0x4C);

    p15C8 = &s->shakes[0];
    effect_screen_shake_start(p15C8, 0x4C);
    p15C8->curve[0][0] = 1.0f;
    p15C8->curve[0][1] = 1.0f;
    p15C8->curve[0][2] = 0.0f;
    p15C8->curve[1][0] = 4.0f;
    p15C8->curve[1][1] = 4.0f;
    p15C8->curve[1][2] = 0.0f;
    p15C8->delay = 0xCC;
    p15C8->flags |= 3;
}
