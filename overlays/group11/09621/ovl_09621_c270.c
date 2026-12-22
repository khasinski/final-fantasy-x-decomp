#include "ego.h"
#include "ovl_resident.h"

extern EgoClass D_01B05170; /* EgoCam */
extern int MsEffectCameraGet(s32, s32, s32);
extern int MsCameraResetMove(s32, s32);

typedef struct EgoCam {
    EgoClass *klass;
    struct EgoCam *prev;
    struct EgoCam *next;
    struct EgoCam *first_child;
    struct EgoCam *last_child;
    struct EgoCam *parent;
    u16 child_count;
    u8 flags1A;
    u8 flags1B;
    u8 pad1C[4];
    u8 vec20[0x48];
    float f68;
    float f6C;
    u8 pad70[0x0C];
    u32 u7C;
    u8 pad80[0x0C];
    u32 u8C;
    u8 pad90[0x0C];
    u16 u9C;
    u8 pad9E[0x2E];
    float fCC;
    u8 padD0[0x1C];
    u32 uEC;
    u8 padF0[0x38];
    u32 u128;
    u32 u12C;
    u32 u130;
    s32 s134;
    u8 pad138[3];
    u8 b13B;
} EgoCam;

typedef struct {
    EgoCam *obj;
    EgoCam *parent;
    float f8;
} ArgC270;

#define ZERO_VF0(p, off) __asm__ volatile("sqc2 $vf0, " #off "(%0)" : : "r"(p) : "memory")

int EgoCam_init_no_pause(ArgC270 *arg) {
    EgoCam *s0 = arg->obj;
    EgoCam *parent = arg->parent;
    u8 *p;
    float f;

    s0->klass = &D_01B05170;
    s0->flags1A = 0xFF;
    s0->last_child = s0;
    s0->first_child = s0;
    s0->parent = parent;
    s0->flags1B = 0;

    if (parent != 0) {
        s0->prev = parent;
        s0->next = parent->last_child;
        if (parent->last_child == parent) {
            parent->first_child = s0;
        } else {
            parent->last_child->prev = s0;
        }
        parent->last_child = s0;
        parent->child_count++;
    }

    p = s0->vec20;
    ZERO_VF0(p, 0x0);
    ZERO_VF0(p, 0x10);
    ZERO_VF0(p, 0x20);
    ZERO_VF0(p, 0x30);
    ZERO_VF0(p, 0x40);
    ZERO_VF0(p, 0x90);
    ZERO_VF0(p, 0xA0);
    ZERO_VF0(p, 0xC0);

    s0->u12C = 0;
    s0->u128 = 0;
    s0->u130 = 0;
    s0->u8C = 0;
    s0->u7C = 0;
    s0->b13B = 0;
    s0->u9C = 0;

    s0->s134 = MsEffectCameraGet(1, 0, 7);
    s0->f6C = MsCameraGetScrDpt();

    {
        int a1 = 0;
        s32 a0 = s0->s134;
        f = arg->f8;
        s0->uEC = 0;
        s0->f68 = f;
        s0->fCC = f;
        MsCameraResetMove(a0, a1);
        return MsCameraResetMove(s0->s134, 1);
    }
}
