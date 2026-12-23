#include "common.h"
#include "ovl_resident.h"

extern u8 D_01B00AF0[], D_01B00B08[], D_01B00880[], D_01B00850[], D_01B008E0[];
extern void total_annihilation_dual_laser_task(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void func_01B261F0(void *);
extern void func_01B27870(void *);
extern void func_01B22728(void *);
extern void func_01B28CC0(void *);
extern void func_01B2A578(void *);
extern void total_annihilation_laser_start(void *, void *, void *);

void total_annihilation_dual_laser_start(u8 *obj, u8 *src, float *position, int arg3, int arg4)
{
    void *msg[12];
    register u8 *translation __asm__("$21") = obj + 0x30; /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *rotation = obj + 0x180;
    u8 *turn = obj + 0x1B0;
    u8 *matrix = obj + 0x1E0;
    u8 *joint = obj + 0x720;

    msg[0] = obj;
    msg[1] = total_annihilation_dual_laser_task;
    msg[2] = obj;
    EgoTask_init(msg);
    msg[0] = D_01B00AF0;
    msg[1] = obj;
    EgoTaskTag_push_back(msg);

    msg[0] = translation;
    msg[1] = D_01B00B08;
    func_01B261F0(msg);

    sceVu0CopyVector(obj + 0x50, position);
    msg[0] = rotation;
    msg[1] = D_01B00B08;
    func_01B27870(msg);
    msg[0] = src;
    msg[1] = obj + 0x1A0;
    func_01B22728(msg);
    {
        void **q;
        register u8 *transformType __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
        u8 *defaultScale;
        transformType = D_01B008E0;
        q = msg + 4;
        q[0] = matrix;
        msg[7] = translation;
        q[2] = transformType;
        msg[8] = rotation;
        defaultScale = D_01B00880;
        q[1] = D_01B00B08;
        q[5] = defaultScale;
        func_01B28CC0(q);
    }

    msg[0] = turn;
    msg[1] = D_01B00B08;
    func_01B27870(msg);
    *(int *)(obj + 0x1D0) = 0;
    *(int *)(obj + 0x1D4) = 0x4000;
    *(int *)(obj + 0x1D8) = 0;
    msg[0] = joint;
    msg[1] = D_01B00B08;
    msg[2] = D_01B00850;
    msg[3] = turn;
    msg[4] = D_01B00880;
    func_01B2A578(msg);
    *(s32 *)(obj + 0x874) = 0x6F;
    *(s32 *)(obj + 0x870) = *(s32 *)(src + 0x58);
    total_annihilation_laser_start(obj + 0xBC0, matrix, joint);
    *(float *)(obj + 0x12B0) = -60.0f;
    *(float *)(obj + 0x12B4) = 0.0f;
    *(float *)(obj + 0x12B8) = 30.0f;
    *(float *)(obj + 0x12C0) = 20.0f;
    *(float *)(obj + 0x4A50) = 9.5f;
    *(float *)(obj + 0x4A54) = 1.0f;
    *(float *)(obj + 0x4A58) = -10.5f;
    total_annihilation_laser_start(obj + 0x4C20, matrix, joint);
    *(float *)(obj + 0x5310) = -60.0f;
    *(float *)(obj + 0x5314) = 0.0f;
    *(float *)(obj + 0x5318) = -30.0f;
    *(float *)(obj + 0x5320) = 20.0f;
    *(float *)(obj + 0x8AB0) = -9.5f;
    *(float *)(obj + 0x8AB4) = 1.0f;
    *(float *)(obj + 0x8AB8) = -10.5f;
    *(int *)(obj + 0x28) = arg4;
    *(int *)(obj + 0x24) = arg3;
    *(int *)(obj + 0x18) = 0;
}
