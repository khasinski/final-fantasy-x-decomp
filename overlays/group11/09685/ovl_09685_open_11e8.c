/* EE Battle-Effect Overlay: group 0x11, file 09685
 * .text: 0x01B011E8..0x01B01778 (7 functions).
 */
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct PObj9685 {
    u8 pad00[0x10];
    float x, y, z, w;
    float vx, vy, vz, vw;
    s32 w30, w34, w38;
    u8 pad3c[0x34];
    float f70, f74;
    u8 pad78[0x18];
    s32 c90, c94, c98, c9c;
    s32 ca0, ca4, ca8, cac;
    float fb0, fb4;
} PObj9685;

typedef struct DrawCtx_09685 {
    u16 h00;
    u16 h02;
    u32 w04;
    u8 pad08[0x28];
} DrawCtx_09685;

extern u8 *D_01B00460;
extern u8 *D_01B00464;
extern void *D_01B00DB0;
extern DrawCtx_09685 D_01B00DC0;
extern void *D_01B00DF0;
extern u8 D_01B00E00[];
extern void *D_01B00E78;
extern char D_01B043A0[];
extern char D_01B043B0[];
extern char D_01B043C0[];
extern char D_01B043C8[];
extern char D_01B043E8[];

extern void jecht_shot_window_flags_clear(void);
extern void jecht_shot_window_flags_poll(void);
extern void jecht_shot_windows_state_update(int);
extern void func_01B02910(const char *);
extern void func_01B02940(const char *);
extern void anim_particle_pool_init(void *, void *, int);
extern void anim_particle_pool_update(void *);
extern PObj9685 *anim_particle_pool_alloc(void *, void *);
extern u8 *anim_particle_pool_draw(void *, void *, void *, float);
extern void anim_particle_pool_set_forces(void *, int, float, float);
extern void timed_effect_ring_update(void *);

struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
extern void *AtelGetCharHandleFromBindPC2(int);

void jecht_shot_trail_spawn_particle(void *a0, void *a1, float *pos)
{
    PObj9685 *p;
    float f;

    p = anim_particle_pool_alloc(a0, a1);
    if (p == 0) {
        func_01B02910(D_01B043A0);
        return;
    }
    p->w34 = 0x10;
    p->w30 = 0x10;
    p->w38 = 0xC;
    p->x = pos[0] + ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f;
    p->y = pos[1] + ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f;
    p->z = pos[2] + ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f;
    p->vx = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f;
    p->vy = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f;
    p->vz = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f;
    p->f74 = TkDegtoRad(((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 360.0f);
    p->f70 = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 0.0625f;
    f = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 0.0625f;
    p->c90 = 0x62;
    p->c94 = 0x74;
    p->c98 = 0xBA;
    p->c9c = 0x10;
    p->ca0 = 0x2B;
    p->ca4 = 0x2A;
    p->ca8 = 0x6B;
    p->cac = 0;
    p->fb0 = f;
    p->fb4 = f * 4.0f;
}

int jecht_shot_trail_init(void)
{
    func_01B02910(D_01B043B0);
    D_01B00E78 = AtelGetCharHandleFromBindPC2(0x14);
    if (D_01B00E78 == 0) {
        func_01B02940(D_01B043C0);
    }
    D_01B00DB0 = op_oef2_a_get(D_01B00470, 4, 0);
    func_002EF0D0(&D_01B00DC0, 0, 0x30);
    D_01B00DC0.h02 = 0x80;
    D_01B00DC0.w04 = 0x80808080;
    anim_particle_pool_init(D_01B00E00, D_01B00DF0, 0x64);
    anim_particle_pool_set_forces(D_01B00E00, 0, 0.0f, 0.0f);
    return 1;
}

int jecht_shot_trail_update(void)
{
    float pos[4];

    Ch_ElemGetPos(D_01B00E78, 0, 0, (struct Vec4 *)pos);
    jecht_shot_trail_spawn_particle(D_01B00E00, D_01B00DB0, pos);
    jecht_shot_trail_spawn_particle(D_01B00E00, D_01B00DB0, pos);
    anim_particle_pool_update(D_01B00E00);
    D_01B00464 = anim_particle_pool_draw(D_01B00E00, &D_01B00DC0, D_01B00464, 0.0f);
    if (D_01B00464 >= D_01B00460 + 0x80000) {
        func_01B02940(D_01B043C8);
    }
    func_002DA610(0, 0);
    return 1;
}

int jecht_shot_trail_close(void)
{
    func_01B02910(D_01B043E8);
    return 1;
}

void jecht_shot_window_before_wot_cb(void *arg0, void *arg1)
{
    if (AtelGetEffectFlag(9) == 0) {
        return;
    }
    op_zbuf_fill(0);
    if (AtelGetEffectFlag(10) != 0) {
        jecht_shot_window_flags_clear();
        jecht_shot_windows_state_update(0);
    } else {
        jecht_shot_window_flags_poll();
        jecht_shot_windows_state_update(1);
    }
    timed_effect_ring_update(D_01B00F98);
}

void jecht_shot_window_flags_clear(void)
{
    int i;

    for (i = 0; i < 9; i++) {
        D_01B00EA8[i] = D_01B00E80[i];
        D_01B00E80[i] = 0;
    }
}

void jecht_shot_window_flags_poll(void)
{
    int i;

    for (i = 0; i < 9; i++) {
        D_01B00EA8[i] = D_01B00E80[i];
    }
    for (i = 0; i < 9; i++) {
        if (AtelGetEffectFlag(i) != 0) {
            D_01B00E80[i] = 1;
        } else {
            D_01B00E80[i] = 0;
        }
    }
}
