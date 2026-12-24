#include "particle_shake.h"
#include "p8_types.h"
#include "common.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

typedef struct {
    s32 unk0;
    s32 count;
} Cnt24C8;

extern u8 g_explosion_success_sound_cmds[];
extern u8 g_explosion_miss_sound_cmds[];
extern Cnt24C8 g_targets;

extern void effect_color_flash_start(void *, s32);
extern void effect_screen_shake_start(ParticleShake *, s32);
extern void effect_target_get_root_mtx(s32, void *);
extern void effect_target_set_org_mtx(s32, void *);
extern s32 effect_target_can_jump(s32);
extern float effect_target_get_height(s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(void *);
extern void energy_rain_targets_knockback_task(P8Task *);
struct Chr;

typedef struct {
    float mat00[12];
    float vec30[4];
    float mat40[12];
    float vec70[4];
    float unk80;
    float unk84;
    float unk88;
    float unk8C;
    float unk90;
    float unk94;
    float unk98;
    float unk9C;
    float unkA0[4];
    float unkB0;
    float unkB4;
    float unkB8;
    float unkBC;
    float unkC0;
    float unkC4;
    float unkC8;
    float unkCC;
    s32 unkD0;
    s32 unkD4;
    s32 unkD8;
    s32 unkDC;
} Item24C8;

void energy_rain_explosion_start(void) {
    u8 *s = g_scene_work;
    s32 idx;
    void *tbl;
    u8 *obj;
    u8 *p;
    ParticleShake *s1;
    Item24C8 *it;
    s32 i;
    P8Task *task;

    if (*(s32 *)(s + 0x54C0) != 0) {
        idx = 3;
        tbl = g_explosion_success_sound_cmds;
    } else {
        idx = 10;
        tbl = g_explosion_miss_sound_cmds;
    }

    obj = s + idx * 0x130;
    particle_mgr_start(g_particle_mgr, obj, idx, 0, 0, 0, 0.3f);
    *(float *)(obj + 0xC4) = *(float *)(s + 0xFB4);
    copy_vec(obj + 0xD0, s + 0xFC0);
    *(float *)(obj + 0xD4) -= 0.5f;
    effect_sound_seq_init(s + 0x5460, g_effect_oef2_data, tbl);
    *(void **)(obj + 0x110) = s + 0x5460;

    p = s + 0x1090;
    p[0x83] = 0x80;
    p[0x82] = 0x80;
    p[0x81] = 0x80;
    p[0x80] = 0x80;
    p[0x84] = 0x80;
    p[0x85] = 0x80;
    p[0x86] = 0x80;
    p[0x87] = 0;
    *(s32 *)(p + 0x88) = 0;
    p[0x98] = 0x48;
    p[0x99] = 0;
    effect_color_flash_start(p, 0x14);

    s1 = (ParticleShake *)(s + 0x1130);
    effect_screen_shake_start(s1, 50);
    s1->flags |= 3;
    s1->curve[0][1] = 0.2f;
    s1->curve[1][0] = 3.0f;
    s1->curve[1][1] = 1.5f;
    s1->curve[0][2] = 0.0f;
    s1->curve[1][2] = 0.0f;
    s1->curve[0][0] = 0.0f;

    it = (Item24C8 *)(s + 0x4D20);
    for (i = 0; i < g_targets.count; i++, it++) {
        s32 dur;
        float half_neg;
        s32 st;

        effect_target_get_root_mtx(i, it->mat40);
        copy_vec(it->unkA0, it->vec70);
        effect_target_set_org_mtx(i, it->mat40);

        dur = rand() % 6 + 45;
        it->unkD4 = dur;
        it->unkD0 = dur;
        half_neg = (float)dur * -0.5f;
        st = effect_target_can_jump(i);
        it->unkDC = st;
        if (st == 1) {
            float r1;
            float r2;

            it->unkB4 = -4.0f;
            it->unkC4 = -4.0f / half_neg;
            sceVu0CopyMatrix(it->mat00, it->mat40);
            it->unk80 = 0.0f;
            it->unk84 = 0.0f;
            it->unk88 = 0.0f;
            if ((rand() & 1) == 0) {
                it->unk90 = 6.2831855f;
            } else {
                it->unk90 = -6.2831855f;
            }
            it->unk94 = op_random(0.31415927f);
            it->unk98 = op_random(1.5707964f);
            r1 = effect_target_get_width(i);
            r2 = effect_target_get_height(i);
            if (r1 <= 13.0f && r2 <= 26.0f) {
                it->unkD8 = 1;
            } else {
                it->unkD8 = 0;
            }
        } else {
            it->unkD0 = 4;
        }
    }

    task = effect_task_alloc(energy_rain_targets_knockback_task);
    task->group = 1;
    effect_task_enqueue(task);
    effect_screen_fade_gray_start(s + 0x11E0, 30, 50, 0.5f, 1.0f);
    *(float *)(s + 0x11E0) = 0.6f;
    op_et_weapon_afterimage_fade(*(s32 *)(s + 0x54BC));
    *(s32 *)(s + 0x54BC) = -1;
}
