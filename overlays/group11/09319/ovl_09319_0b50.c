#include "p8_motion.h"
#include "ffx/oef2.h"
#include "p8_effects.h"
#include "vu0.h"

#include "ovl_resident.h"
#define VEC_COPY(dst, src) do { MMI_COPY_VEC_A3((dst), (src)); } while (0)

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x08];
    Vec4 vD0;
    u8 padE0[0x08];
    float fE8;
} ObjEff;

typedef struct {
    float w00;
    float f04;
    s32 w08;
    s32 w0C;
    Vec4 v10;
    u8 pad20[0x80];
    P8SoundFollower subA0;
    u8 padFC[0x0C];
    s32 w108;
    s32 w10C;
    s32 w110;
} Work09319_09319_0b50;

extern u8 D_01B00040[];
extern u8 D_01B006A8[];
extern const P8MotCmd D_01B00700[];
extern void voodoo_main_task(P8Task *);
extern void voodoo_doll_task(P8Task *);
extern P8Motion D_01B056C8;
extern u8 *D_01B056E8;
extern Work09319_09319_0b50 *D_01B056EC;
extern u8 *D_01B056F0;
extern P8PppMgr D_01B056F8;
extern ObjEff D_01B059A0;
extern u8 *D_01B05C00;
extern u8 *D_01B05C04;
extern Oef2Hdr D_01B0B310;
extern u8 D_01B93040[];

extern void voodoo_spawn_clone(void);
extern void voodoo_set_clone_scale(void);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, Vec4 *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern void particle_mgr_start(P8PppMgr *, ObjEff *, int, float, int, int, void *);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, int);

int voodoo_scene_init(void)
{
    float mat[16];
    Vec4 v40;
    u8 *heap = D_01B93040;
    P8PppMgr *mgr = &D_01B056F8;
    Work09319_09319_0b50 *w;
    ObjEff *eff;
    P8Task *t;
    /* DEBT(REG): Keep ang in $f20 to avoid an extra move. */
    register float ang __asm__("$f20");

    D_01B05C00 = heap;
    D_01B05C04 = heap + 0x40000;
    D_01B056E8 = heap + 0x140000;
    D_01B056F0 = heap + 0x190000;
    D_01B056EC = (Work09319_09319_0b50 *)(heap + 0x194000);
    mgr->cfg = op_oef2_a_get(&D_01B0B310, 8, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B05C00, 0x40000);
    w = D_01B056EC;
    ang = effect_target_get_yaw(-1);
    eff = &D_01B059A0;
    particle_mgr_start(mgr, eff, 2, 0.05f, 50, 0, 0);
    effect_target_get_pos(-1, &eff->vD0, 3);
    eff->fC4 = ang;
    eff->fE8 = -6.0f;
    v40.x = 0.0f;
    v40.y = 0.0f;
    v40.z = -6.0f;
    v40.w = 1.0f;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, ang);
    sceVu0ApplyMatrix(&v40, mat, &v40);
    VEC_COPY(&w->v10, &eff->vD0);
    VU0_ADD_XYZ_INPLACE(&w->v10, &v40);
    {
        float y;
        ang += 3.1415927f;
        y = eff->vD0.y - 1.0f;
        eff->vD0.y = y;
        w->w00 = 0.0f;
    }
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    w->w08 = 0;
    w->w0C = 0;
    w->w108 = 0;
    w->w110 = 0;
    /* DEBT(ORDER): Keep ang live through the access to w->w108. */
    __asm__("" : "+f"(ang) : "m"(w->w08), "m"(w->w0C), "m"(w->w108));
    w->f04 = ang;
    w->w10C = 50;
    voodoo_spawn_clone();
    voodoo_set_clone_scale();
    {
        P8SoundFollower *sub = &w->subA0;
        effect_sound_follower_start(sub, &D_01B0B310, D_01B006A8, 1);
        sub->target = -1;
    }
    effect_motion_seq_init(-1, &D_01B056C8, D_01B00700);
    effect_task_enqueue(effect_task_alloc(voodoo_doll_task));
    t = effect_task_alloc(voodoo_main_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
