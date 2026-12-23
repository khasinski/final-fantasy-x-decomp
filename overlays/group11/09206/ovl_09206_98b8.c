#include "effect_camera.h"
#include "p8_types.h"

extern P8Task *D_01B115A0;
extern int D_01B115A4;
extern s32 D_01B115A8;
extern EffectCamera D_01B115B0[3];
extern void *D_01B00D8C;

int MsEffectCameraGet(s32 a, u32 b, s32 c);
int MsCameraResetMove(int camera, s32 idx);
void effect_pause_special_camera(void);
void effect_camera_stop_tracks(EffectCamera *s);
P8Task *effect_task_alloc(P8TaskFn fn);
void effect_task_enqueue(P8Task *n);
void effect_task_free(P8Task *n);
void func_01B09A78(EffectCamera *s);
void D_01B0A0C8(P8Task *task);

void effect_camera_init(s32 a0)
{
    s32 i;
    EffectCamera *s;
    P8Task *node;

    D_01B115A4 = MsEffectCameraGet(0, 0, 7);
    MsCameraResetMove(D_01B115A4, 0);
    MsCameraResetMove(D_01B115A4, 1);

    if (D_01B00D8C == 0) {
        effect_pause_special_camera();
    }

    s = D_01B115B0;
    for (i = 0; i < 3; i++, s++) {
        s->shakeMode = 0;
        s->unk145 = 0;
        s->useTransform = 0;
        s->active = 0;
        s->position.w = 1.0f;
        s->target.w = 1.0f;
        effect_camera_stop_tracks(s);
        s->unk40 = 0;
        s->unk44 = 0;
        s->roll = 0;
        s->position.x = 0;
        s->position.y = 0;
        s->position.z = 0;
        s->target.x = 0;
        s->target.y = 0;
        s->target.z = 0;
        s->screenDepth = 1024.0f;
    }

    D_01B115A8 = 0;
    if (a0 == 1) {
        node = effect_task_alloc(D_01B0A0C8);
        node->group = a0;
        effect_task_enqueue(node);
    } else {
        node = 0;
    }
    D_01B115A0 = node;
}

void effect_camera_free(void)
{
    if (D_01B115A0 != 0) {
        effect_task_free(D_01B115A0);
        D_01B115A0 = 0;
    }
}

void effect_camera_update_all(void)
{
    s32 i;
    EffectCamera *s = D_01B115B0;
    for (i = 0; i < 3; i++, s++) {
        func_01B09A78(s);
    }
}
