#include "model_particle_scene.h"

#define COPY_VEC(dst, src) __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory")

extern ParticleScene9351 *D_01B0E828;
extern s32 D_01B0E81C;

extern void func_01B061F8(s32 a0, float *a1, s32 a2);
extern void func_01B075B8(float *a0);
extern void func_01B09848(float *dst, float *a, float *b);
extern void func_01B07468(s32 a0, void *a1);
extern void func_01B079E8(s32 a0, void *a1, float *a2);
extern void func_01B09950(float *a0, float *a1, float *a2);
extern float func_01B06648(s32 a0);
extern void func_01B01C18(void);
extern void func_01B01E68(void);

void ovl_09351_01b01a20(void)
{
    float v00[4];             /* sp+0x00 */
    float v10[4];             /* sp+0x10 */
    float v20[4];             /* sp+0x20 */
    float v30[4];             /* sp+0x30 */
    ParticleScene9351 *g = D_01B0E828;

    func_01B061F8(-1, v00, 0);
    func_01B075B8(v10);
    func_01B09848(v30, v00, v10);
    v30[0] = 0.0f;
    func_01B07468(-1, g->transform);
    COPY_VEC(g->facing, v30);
    func_01B079E8(-1, g->transform, v30);

    v20[0] = 0.0f;
    v20[2] = 47.645859f;
    v20[1] = 0.0f;
    v20[3] = 1.0f;
    COPY_VEC(g->front, v10);
    func_01B09950(v30, g->front, v20);
    COPY_VEC(g->transform[3], g->front);
    g->heading = v30[1];

    v20[2] = -30.0f;
    v20[3] = 1.0f;
    v20[0] = 0.0f;
    v20[1] = 0.0f;
    COPY_VEC(g->ground, v10);
    func_01B09950(v30, g->ground, v20);
    g->ground[1] = func_01B06648(-1);
    COPY_VEC(g->groundCopy, g->ground);
    COPY_VEC(g->origin, g->ground);
    g->origin[1] -= 130.0f;

    COPY_VEC(g->offsetPoint, v10);
    v20[2] = 10.0f;
    func_01B09950(v30, g->offsetPoint, v20);
    g->offsetPoint[1] -= 50.0f;

    COPY_VEC(g->rear, v10);
    v20[2] = -20.0f;
    func_01B09950(v30, g->rear, v20);

    g->finished = 0;
    g->targetTask = 0;
    g->updateTask = 0;
    g->acknowledged = 0;
    D_01B0E81C = 1;
    func_01B01C18();
    func_01B01E68();
}
