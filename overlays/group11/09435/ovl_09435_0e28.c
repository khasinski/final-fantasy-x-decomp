#include "common.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0x260];
    u8 f260[0x20];
    u8 f280[0x950];
    u8 padBD0[0x160];
    float fD30;
    int fD34;
    int fD38;
} Big9248;

typedef struct {
    u8 pad00[0x950];
    float f950;
    u8 pad954[0x1C];
    int f970;
    int f974;
    int f978;
    int f97C;
} Sub280;

typedef struct {
    u8 pad00[0x14];
    int f14;
} State9228;

extern Big9248 *D_01B09248;
extern State9228 D_01B09228;
extern int D_01B004A0[];
extern int D_01B004D8[];
extern int D_01B004E8[];

extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern int effect_target_get_model_id(int);
extern void effect_get_map_center(void *);
extern float vec3_distance_xz(void *, void *);
extern void slice_dice_set_target_weights(int);

void slice_dice_init_state(void)
{
    float tmp[4];
    Big9248 *s1 = D_01B09248;
    Sub280 *s0 = (Sub280 *)s1->f280;
    int id;
    int res;
    float radius;

    effect_target_get_pos(-1, s1->f260, 0);
    s1->fD30 = effect_target_get_yaw(-1);
    id = MsGetBattleScene();
    __asm__("" : "+r"(id)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    res = -1;
    {
        int idx = 0;
        __asm__("" : "+r"(id) :  : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        {
            int *p0 = D_01B004A0;
            for (; *p0 != -1; p0++, idx++) {
                if (*p0 == id) {
                    res = idx;
                    break;
                }
            }
        }
    }
    s0->f970 = res;
    radius = 100.0f;
    if (res == -1 && id != 0x02050000) {
        {
            int *p0 = D_01B004D8;
            int v = D_01B004D8[0];
            while (v != -1) {
                if (v == id) {
                    radius = 50.0f;
                    break;
                }
                p0++;
                v = *p0;
            }
        }
        id = effect_target_get_model_id(0);
        res = -1;
        __asm__("" :  :  : "$4", "$5"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        {
            int idx = 0;
            int *p0 = D_01B004E8;
            for (; *p0 != -1; p0++, idx++) {
                if (*p0 == id) {
                    res = idx;
                    break;
                }
            }
        }
        if (res != -1) {
            s0->f974 = res;
            s0->f970 = -2;
        }
        s0->f978 = 1;
    } else {
        s0->f978 = 0;
    }

    s0->f950 = radius;
    effect_get_map_center(tmp);
    if (vec3_distance_xz(tmp, s1->f260) > s0->f950) {
        s0->f978 = 0;
    }
    s0->f97C = 0;
    slice_dice_set_target_weights(-1);
    s1->fD34 = -1;
    s1->fD38 = 0;
    D_01B09228.f14 = 1;
}
