#include "common.h"

#include "vector_ops.h"
#include "ovl_resident.h"
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    u8 pad00[0x60];
    float f60;
    float f64;
    float f68;
    float f6C;
    s16 h70;
    s16 h72;
    s16 h74;
    s16 h76;
    u8 pad78[0x08];
    float m80[16];
    float fC0;
    float fC4;
    u8 padC8[0x08];
    Vec4 vD0;
    u8 padE0[0x24];
    void *p104;
    u8 pad108[0x10];
    int w118;
    u8 pad11C[0x04];
    int w120;
    u8 pad124[0x02];
    u8 b126;
    u8 pad127[0x09];
} SubObj_09437_2c90;




extern void effect_target_get_opt_pos(int, int, void *);

void func_01B028B8(SubObj_09437_2c90 *o);
void blitz_ace_track_ball_opt6_once(SubObj_09437_2c90 *o);

void blitz_ace_track_ball_opt6_once(SubObj_09437_2c90 *o)
{
    effect_target_get_opt_pos(1, 6, &o->vD0);
    o->p104 = 0;
}
