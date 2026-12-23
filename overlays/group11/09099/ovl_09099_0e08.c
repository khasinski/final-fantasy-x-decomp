#include "p8_motion.h"
#include "common.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x18];
    u8 prio;
} OvlTask9099;

typedef struct {
    u8 pad00[0x54];
    int f54;
} Sub58a0;

extern int g_498[];
extern int g_5910;
extern float g_5800[6][4];
extern float g_4b0[5][4];
extern float g_500[5][4];
extern int g_590c;
extern float g_5900;
extern P8Motion g_5718;
extern const P8MotCmd g_568[];
extern Sub58a0 g_58a0;
extern u8 g_550[];

extern int effect_target_get_model_id(int);
extern float effect_target_get_yaw(int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_sound_follower_start(void *, void *, void *, int);
extern OvlTask9099 *effect_task_alloc(void (*)(void *));
extern void effect_task_enqueue(OvlTask9099 *);
extern void effect_apply_damage(int, int);
extern void effect_task_free(void *);
extern void effect_target_set_transparent(int, int, float);
extern float float_table_sample_smooth(float, void *, int, int);
extern float angle_table_sample_smooth(float, void *, int, int);
extern int effect_target_get_chr_id(int);
extern void MsSetChrDirF(int, float);
extern void effect_target_set_pos(int, void *);

void bribe_flee_task(void *task);

void bribe_flee_start(void)
{
    float mat[16];
    float v40[4];
    float v50[4];
    float v60[4];
    float v70[4];
    float v80[4];
    int found = 0;
    int id;
    int *p;
    float *dst;
    float *src;
    int i;
    OvlTask9099 *t;

    id = effect_target_get_model_id(0);
    for (p = g_498; *p != -1; p++) {
        if (*p == id) {
            found = 1;
            break;
        }
    }
    g_5910 = found;

    effect_target_get_pos(-1, v60, 0);
    effect_target_get_pos(0, v40, 0);
    vec3_dir_to_pitch_yaw(v70, v40, v60);
    if (found == 1) {
        v70[1] = effect_target_get_yaw(0);
    }
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, v70[1]);

    MMI_COPY_VEC_A3(v50, v40);
    dst = g_5800[0];
    MMI_COPY_VEC_A3(dst, v40);
    dst[3] = effect_target_get_yaw(0);

    src = (found == 0) ? g_4b0[0] : g_500[0];
    for (i = 0; i < 5; i++, src += 4) {
        dst += 4;
        sceVu0ApplyMatrix(v80, mat, src);
        VU0_ADD_XYZ_SRC_FIRST(dst, v40, v80);
        vec3_dir_to_pitch_yaw(v70, v50, dst);
        dst[3] = v70[1];
        MMI_COPY_VEC_A3(v50, dst);
    }

    g_5900 = 0.0f;
    g_590c = 60;
    effect_motion_seq_init(0, &g_5718, g_568);
    effect_sound_follower_start(&g_58a0, g_res_data, g_550, 1);
    g_58a0.f54 = 0;

    t = effect_task_alloc(bribe_flee_task);
    t->prio = 1;
    effect_task_enqueue(t);
}

void bribe_flee_task(void *task)
{
    float pos[4];
    float t;

    if (--g_590c == 0) {
        effect_apply_damage(-5, 0);
        g_5914 = 1;
        effect_task_free(task);
        return;
    }

    if (g_590c == 10) {
        effect_target_set_transparent(0, 10, 0.0f);
    }

    t = g_5900 + 0.1f;
    g_5900 = t;
    pos[0] = float_table_sample_smooth(t, &g_5800[0][0], 6, 4);
    pos[1] = g_5800[0][1];
    pos[2] = float_table_sample_smooth(t, &g_5800[0][2], 6, 4);
    pos[3] = 1.0f;

    if (g_5910 == 0) {
        float ang = 4.712389f - angle_table_sample_smooth(t, &g_5800[0][3], 6, 4);
        if (ang > 3.1415927f) {
            ang -= 6.2831855f;
        } else if (ang < -3.1415927f) {
            ang += 6.2831855f;
        }
        MsSetChrDirF(effect_target_get_chr_id(0), ang);
    }
    effect_target_set_pos(0, pos);
}
