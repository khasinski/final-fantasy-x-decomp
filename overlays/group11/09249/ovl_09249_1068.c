#include "p8_motion.h"
#include "animated_particle_slot.h"
#include "vu0.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x4];
    s32 w04;
    u8 pad08[0xD];
    u8 b15;
    u8 pad16[0xAE];
    s32 wC4;
} Obj5E8;

typedef struct {
    u8 pad00[0x390];
    u8 sub390[0x40];
    s32 w3D0;
    float f3D4;
    s32 w3D8;
    s32 w3DC;
    Vec4 vec3E0;
    Vec4 vec3F0;
} Work62B0_09249_1068;

extern Work62B0_09249_1068 *D_01B062B0;
extern Obj5E8 D_01B005E8;
extern P8Motion D_01B06290;
extern const P8MotCmd D_01B00560[];

extern s32 func_01B02D00(s32);
extern float func_01B015D0(s32);
extern void func_01B02968(s32, void *);
extern void func_01B02EE8(s32, void *, void *);
extern void func_01B03150(int, P8Motion *, const P8MotCmd *);
extern AnimatedParticleSlot *func_01B05D68(void);
extern void func_01B053E0(ShapePlayer *, ShapeAnimation *);

void ovl_09249_1068(void)
{
    Work62B0_09249_1068 *s1 = D_01B062B0;
    Obj5E8 *s0 = &D_01B005E8;
    s32 id;
    float ang;

    id = func_01B02D00(12308);
    s0->b15 = 32;
    s0->wC4 = id;
    func_00110648(id, 0);
    {
        s32 next = s0->w04;
        s1->w3D0 = 0;
        s0->w04 = next + 1;
    }
    ang = func_01B015D0(0) + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    s1->w3D8 = 0;
    s1->w3DC = 0;
    s1->f3D4 = ang;
    func_01B016F8(0, &s1->vec3F0, 0);
    s1->vec3F0.y -= 20.0f;
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(&s1->vec3E0), "r"(&s1->vec3F0)
                     : "$7", "memory");
    s1->vec3E0.y -= 50.0f;
    func_01B02968(1, s1->sub390);
    func_01B02EE8(1, s1->sub390, &s1->w3D0);
    func_01B03150(1, &D_01B06290, D_01B00560);
}

void ovl_09249_11b8(void)
{
    Work62B0_09249_1068 *s1 = D_01B062B0;
    AnimatedParticleSlot *s0 = func_01B05D68();

    if (s0 != 0) {
        func_01B053E0(&s0->animation, func_002B49A0(D_01B0BA10, 9, 0));
        __asm__ volatile("lq       $7, 0(%1)\n"
                         "sq       $7, 0(%0)"
                         :
                         : "r"(&s0->pos), "r"(&s1->vec3E0)
                         : "$7", "memory");
        s0->pos[0] += func_002B3DB0(4.0f);
        s0->pos[1] += func_002B3DB0(4.0f);
        s0->pos[2] += func_002B3DB0(4.0f);
        s0->velocity[0] = func_002B3DB0(0.001f);
        s0->velocity[1] = -func_002B3DF8(0.001f);
        s0->velocity[2] = func_002B3DB0(0.001f);
        s0->angle = 0.0f;
        s0->acceleration[0] = 0.0f;
        s0->acceleration[1] = func_002B3DB0(0.005f) + (-0.01f);
        s0->acceleration[2] = 0.0f;
        s0->accelerationScale = 1.0f;
        {
            float sz = (func_002B3DB0(0.3f) + 0.7f) * 0.01f;
            s0->scaleFrame = 0;
            s0->life = 24;
            s0->colorDuration = 24;
            s0->scaleFactor = 0.5f;
            s0->scaleDuration = 24;
            s0->endColor.rgba[3] = 0;
            s0->baseScale = sz;
        }
    }
}
