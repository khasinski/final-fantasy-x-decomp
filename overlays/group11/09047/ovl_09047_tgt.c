#include "p6_overlay.h"
#include "externs.h"

/* F14 (docs/overlay-families.tsv): effect target-list setup, linked into 116 containers.
 * The TU starts with func_01B02898 (a switch on MsGetChrModelID(id) - 4209 with a 28-entry
 * .rodata jump table at D_01B0CC20, else MsGetChrFly(id) != 0); it is left out of this unit
 * because verify_overlays.py links .text only and discards .rodata, so the jump-table
 * reference cannot be relocated. This unit starts at the second function. */

typedef struct EgoNodeArg {
    void *node;
    int flag;
} EgoNodeArg;

extern int D_01B004E0;
extern int D_01B004E4;
extern float D_01B004E8;
extern u8 D_01B004F0[];
extern float D_01B00500[][4];
extern EgoVec D_01B00600;
extern EgoVec D_01B00630;
extern EgoIVec D_01B00660;
extern EgoStdMat D_01B00690;
extern u8 D_01B007E0[];
extern u8 D_01B00820[];
extern u8 D_01B00860[];

void func_01B07610(EgoNodeArg *arg);
void func_01B07AE0(EgoNodeArg *arg);
void func_01B08798(EgoStdMatInit *arg);

void ego_targets_update_btl_pos(void)
{
    int i;
    float *pos = D_01B00500[0];

    for (i = 0; i < D_01B004E4; i++) {
        MsGetChrBtlPos(D_01B004F0[i], pos);
        pos[3] = 1.0f;
        pos += 4;
    }
}

static inline void init_root_transform(EgoStdMat *obj, EgoVec *pos, EgoIVec *rot, EgoVec *scale)
{
    EgoStdMatInit link;
    link.obj = obj;
    link.ringParent = 0;
    link.parent = 0;
    link.n0 = pos;
    link.n1 = rot;
    link.n2 = scale;
    func_01B08798(&link);
}

void ego_root_mat_init(void)
{
    EgoNodeArg arg;

    arg.node = &D_01B00600;
    arg.flag = 0;
    func_01B07610(&arg);
    D_01B00600.v.x = 0.0f;
    D_01B00600.v.w = 1.0f;
    D_01B00600.v.y = 0.0f;
    D_01B00600.v.z = 0.0f;

    arg.node = &D_01B00660;
    arg.flag = 0;
    func_01B07AE0(&arg);
    D_01B00660.v.x = 0;
    D_01B00660.v.y = 0;
    D_01B00660.v.z = 0;

    arg.node = &D_01B00630;
    arg.flag = 0;
    func_01B07610(&arg);
    D_01B00630.v.x = 1.0f;
    D_01B00630.v.y = 1.0f;
    D_01B00630.v.z = 1.0f;
    D_01B00630.v.w = 1.0f;

    init_root_transform(&D_01B00690, &D_01B00600, &D_01B00660, &D_01B00630);
}

void ego_targets_init_battle(int id)
{
    float pos[4];
    u8 *list;
    int i;

    D_01B004DC = id;
    D_01B004E0 = MsGetEff2Chr(id);
    list = MsGetTargetList(D_01B004DC, &D_01B004E4);
    for (i = 0; i < D_01B004E4; i++) {
        D_01B004F0[i] = list[i];
    }
    ego_targets_update_btl_pos();
    MsGetChrBtlPos(D_01B004E0, pos);
    D_01B004E8 = MsGetChrGround(D_01B004E0);
    ego_root_mat_init();
}

void ego_targets_init_simple(int id)
{
    D_01B004DC = id;
    ego_root_mat_init();
}

void ego_sync_camera_and_pause(void)
{
    MsCopyScreenMatrix(D_01B00820);
    MsCopyCameraMatrix(D_01B007E0);
    sceVu0MulMatrix(D_01B00860, D_01B00820, D_01B007E0);
    sceVu0CopyMatrix(g_pppScreenMatrix, D_01B00820);
    sceVu0CopyMatrix(g_pppCameraMatrix, D_01B007E0);
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
        D_01B00040 = 1;
    } else {
        g_pppUpdatePaused = 0;
        D_01B00040 = 0;
    }
}
