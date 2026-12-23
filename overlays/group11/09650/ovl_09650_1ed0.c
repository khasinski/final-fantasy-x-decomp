#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    s16 x, y, z;
} V3_1ed0;


extern void vec3_dir_to_pitch_yaw(float *, float *, float *);

void diamond_dust_ice_shards_init(void)
{
    float mtx0[16];
    float mtx40[16];
    float vec80[4];
    float vec90[4];
    float vecA0[4];
    u8 *work = D_01B0A478;
    u8 *s2;
    V3_1ed0 *verts;
    V3_1ed0 *v;
    u8 *s1;
    u8 *s3;
    s32 s4;
    s32 s5;
    float min_z;
    float max_z;
    float span_z;
    float ang;
    u8 *s0;

    s2 = (u8 *)op_oef2_a_get(&D_01B0FB90, 4, 0);
    min_z = 50000.0f;
    max_z = -50000.0f;
    s1 = s2 + *(s32 *)(s2 + 4);
    verts = (V3_1ed0 *)(s2 + *(s32 *)(s2 + 8));
    s5 = *(s16 *)(s2 + 0x10);

    while (s5 > 0) {
        s3 = s1 + 0x10;
        if (*(s8 *)(s1 + 1) == 1) {
            for (s4 = 0; s4 < *(s16 *)(s1 + 2); s4++, s3 += 0x1C) {
                float z;
                v = &verts[*(u16 *)(s3 + 0xC)];
                z = (float)v->z;
                if (z < min_z) {
                    min_z = z;
                }
                if (z > max_z) {
                    max_z = z;
                }
            }
        }
        s5 -= *(s16 *)(s1 + 2);
        s1 = s3;
    }

    span_z = max_z - min_z;
    sceVu0UnitMatrix(mtx0);
    s0 = work + 0xA00;
    sceVu0RotMatrixY(mtx0, mtx0, *(float *)(work + 0x6278));
    vec90[0] = 0.0f;
    vec90[1] = 0.0f;
    vec90[2] = 70.0f;
    vec90[3] = 0.0f;
    sceVu0ApplyMatrix(vec90, mtx0, vec90);

    ang = *(float *)(work + 0x6278) + 3.1415927410125732f;
    s1 = s2 + *(s32 *)(s2 + 4);
    s5 = *(s16 *)(s2 + 0x10);
    if (ang > 3.1415927410125732f) {
        ang -= 6.2831854820251465f;
    } else if (ang < -3.1415927410125732f) {
        ang += 6.2831854820251465f;
    }

    sceVu0UnitMatrix(mtx0);
    mtx0[10] = 0.01f;
    mtx0[5] = 0.01f;
    mtx0[0] = 0.01f;
    sceVu0RotMatrixY(mtx0, mtx0, ang);

    while (s5 > 0) {
        s3 = s1 + 0x10;
        if (*(s8 *)(s1 + 1) == 1) {
            for (s4 = 0; s4 < *(s16 *)(s1 + 2); s4++, s3 += 0x1C, s0 += 0xD0) {
                float f;
                s32 r;
                v = &verts[*(u16 *)(s3 + 0xC)];

                *(float *)(s0 + 0x0) = (float)v->x;
                *(float *)(s0 + 0x4) = 0.0f;
                *(float *)(s0 + 0x8) = (float)v->z;
                *(float *)(s0 + 0xC) = 1.0f;
                *(s32 *)(s0 + 0xAC) = (s32)(((*(float *)(s0 + 0x8) - min_z) / span_z) * 10.0f) + (func_002EFD78() % 3);
                sceVu0ApplyMatrix((float *)s0, mtx0, (float *)s0);
                vec3_dir_to_pitch_yaw(vecA0, vec90, (float *)s0);
                sceVu0UnitMatrix(mtx40);
                sceVu0RotMatrixY(mtx40, mtx40, vecA0[1]);
                vec80[0] = 0.0f;
                vec80[1] = 0.0f;
                vec80[2] = -(op_random(1.25f) + 1.25f);
                vec80[3] = 1.0f;
                sceVu0ApplyMatrix(vec80, mtx40, vec80);

                *(float *)(s0 + 0x10) = 0.0f;
                *(float *)(s0 + 0x14) = ang + op_random(0.31415927410125732f);
                *(float *)(s0 + 0x18) = 0.0f;
                *(float *)(s0 + 0x60) = op_random(3.1415927410125732f);
                *(float *)(s0 + 0x64) = op_random(3.1415927410125732f);
                *(float *)(s0 + 0x68) = op_random(3.1415927410125732f);
                *(float *)(s0 + 0x70) = op_random(0.031415928155183792f);
                *(float *)(s0 + 0x74) = op_random(0.031415928155183792f);
                *(float *)(s0 + 0x78) = 0.0f;
                *(float *)(s0 + 0x90) = op_random_p(1.0f) + 1.0f;
                *(float *)(s0 + 0x94) = op_random_p(1.0f) + 1.0f;
                *(float *)(s0 + 0x98) = op_random(0.01f);
                *(float *)(s0 + 0x9C) = op_random(0.01f);
                *(s32 *)(s0 + 0xB8) = (func_002EFD78() % 17) + 0x40;
                *(s32 *)(s0 + 0xBC) = (func_002EFD78() % 17) + 0x20;
                *(s32 *)(s0 + 0xC0) = func_002EFD78() % 3;
                switch (*(s32 *)(s0 + 0xC0)) {
                case 0:
                    *(float *)(s0 + 0x80) = (op_random(0.5f) + 1.0f) * 0.02f * 1.5f;
                    *(float *)(s0 + 0x84) = (op_random(0.5f) + 1.0f) * 0.02f * 1.5f;
                    *(float *)(s0 + 0x88) = (op_random(0.5f) + 1.0f) * 0.02f * 1.5f;
                    break;
                case 1:
                    *(float *)(s0 + 0x80) = (op_random(0.5f) + 1.0f) * 0.01f * 1.5f;
                    *(float *)(s0 + 0x84) = (op_random(0.5f) + 1.0f) * 0.01f * 1.5f;
                    *(float *)(s0 + 0x88) = (op_random(0.5f) + 1.0f) * 0.01f * 1.5f;
                    break;
                default:
                    *(float *)(s0 + 0x80) = (op_random(0.1f) + 1.0f) * 0.01f * 1.5f;
                    *(float *)(s0 + 0x84) = (op_random(0.1f) + 1.0f) * 0.01f * 1.5f;
                    *(float *)(s0 + 0x88) = (op_random(0.1f) + 1.0f) * 0.01f * 1.5f;
                    break;
                }
                f = op_random(0.25f) * 1.5f + 0.75f;
                *(float *)(s0 + 0x40) = op_random_p(0.1f) * 1.5f + 0.01f;
                *(float *)(s0 + 0x44) = op_random_p(0.1f) * 1.5f + 0.01f;
                *(float *)(s0 + 0x48) = 0.0f;
                *(float *)(s0 + 0x4C) = 0.0f;
                if ((func_002EFD78() & 1) == 0) {
                    *(float *)(s0 + 0x40) = -*(float *)(s0 + 0x40);
                }
                if ((func_002EFD78() & 1) == 0) {
                    *(float *)(s0 + 0x44) = -*(float *)(s0 + 0x44);
                }
                *(float *)(s0 + 0x50) = *(float *)(s0 + 0x40) * -0.005f * 1.5f;
                *(float *)(s0 + 0x54) = *(float *)(s0 + 0x44) * -0.005f * 1.5f;
                *(float *)(s0 + 0x58) = 0.0f;
                *(float *)(s0 + 0x5C) = 0.0f;
                *(float *)(s0 + 0x20) = vec80[0] * f;
                *(float *)(s0 + 0x24) = -(op_random_p(4.5f) + 0.5f);
                *(float *)(s0 + 0x28) = vec80[2] * f;
                *(float *)(s0 + 0x2C) = 1.0f;
                *(float *)(s0 + 0x30) = *(float *)(s0 + 0x20) * -0.006f * 1.5f;
                *(float *)(s0 + 0x34) = *(float *)(s0 + 0x24) * -0.012f * 1.5f;
                *(float *)(s0 + 0x38) = *(float *)(s0 + 0x28) * -0.006f * 1.5f;
                *(float *)(s0 + 0x3C) = 1.0f;
                *(s32 *)(s0 + 0xC4) = func_002EFD78() % 17;
                *(s32 *)(s0 + 0xA8) = (func_002EFD78() % 21) + 45;
                r = (func_002EFD78() % 11) + 20;
                {
                    s32 sum = *(s32 *)(s0 + 0xA8) + r;
                    *(s32 *)(s0 + 0xA0) = r;
                    *(s32 *)(s0 + 0xB4) = sum;
                    *(s32 *)(s0 + 0xA4) = r;
                    *(s32 *)(s0 + 0xB0) = sum;
                }
            }
        }
        s5 -= *(s16 *)(s1 + 2);
        s1 = s3;
    }
}
