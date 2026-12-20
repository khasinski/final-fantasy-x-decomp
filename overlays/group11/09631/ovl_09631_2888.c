#include "blur_track.h"
#include "model_trail.h"
#include "externs.h"


void func_01B066D8(void *a0, void *a1);
int func_01B06268(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);
void func_01B05138(int a0, void *a1, void *a2);
void **func_01B067F8(void *a0, int a1);
void func_01B01CA8(ModelTrail *trail, TrailRes *resource);
void func_01B04AC8(int a0, int a1, float f0, float f1, float f2);
void func_01B09A88(BlurTrack *a0, int a1);

void func_01B02888(void)
{
    u8 *s3 = D_01B0A1E0;
    CompactFadeScene *scene = (CompactFadeScene *)s3;
    u8 *s1 = s3 + 0x390;
    u8 *s2 = s3 + 0xA60;
    void *tex;
    ModelTrail *trail;
    BlurTrack *s4;
    int i;

    func_01B066D8(D_01B0A0B8, s3 + 0x5F0);
    func_01B06268(D_01B0A0B8, s1, 3, 0, 0, 0, 0.8f);
    {
        u8 *dst = s3 + 0x460;
        __asm__ volatile("lq       $7, 0(%1)\n"
                         "sq       $7, 0(%0)"
                         :
                         : "r"(dst), "r"(s2)
                         : "$7", "memory");
    }
    *(float *)(s1 + 0xC4) = scene->set.yaw;
    *(float *)(s3 + 0xA40) = 0.0f;
    *(float *)(s3 + 0xA48) = 0.0f;
    *(float *)(s3 + 0xA84) = 15.0f;
    *(float *)(s3 + 0xA94) = 0.75f;
    *(float *)(s3 + 0xA44) = scene->set.yaw;
    func_01B05138(-1, s3 + 0x980, s3 + 0xA40);
    {
        u8 *dst = s3 + 0xA50;
        __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(s2) : "$7", "memory");
    }
    *(float *)(s3 + 0xA54) += 100.0f;
    tex = *func_01B067F8(D_01B0A0B8, 8);
    trail = scene->set.trails;
    for (i = 0; i < 4; i++) {
        func_01B01CA8(trail, tex);
        trail->steps = 0x96;
        trail->spacing = 4.0f;
        trail->startColor.rgba[3] = 0x18;
        trail++;
    }
    s4 = (BlurTrack *)(s3 + 0xBE0);
    func_01B04AC8(-1, 1, 1.0f, 1.0f, 1.0f);
    s4->onFinish = 0;
    s4->start = 0x50;
    s4->end = 0;
    s4->delay = 0;
    func_01B09A88(s4, 0x2D);
}
