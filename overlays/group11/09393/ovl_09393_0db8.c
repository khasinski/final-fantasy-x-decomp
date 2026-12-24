#include "p8_motion.h"
/* EE Battle-Effect Overlay: group 0x11, file 09393 (shared 0x01B00DB8..0x01B00EB4, also in 09635)
 * Load base: 0x01B00000, .text: 0x01B00DB8..0x01B00EB4 (1 function)
 */
#include "effect_script.h"
#include "common.h"
#include "vu0.h"

typedef struct Vec4_09393_0db8 {
    float x, y, z, w;
} Vec4_09393_0db8;


typedef struct Mat40 {
    u8 pad00[0x30];
    Vec4_09393_0db8 pos;
} Mat40;

typedef struct Work09393 {
    u8 pad0000[0x18F0];
    Mat40 unk18F0[3];    /* 0x18F0 */
    Vec4_09393_0db8 unk19B0[3];     /* 0x19B0 */
    Vec4_09393_0db8 unk19E0[3];     /* 0x19E0 */
    u8 pad1A10[0x250];
    int unk1C60;         /* 0x1C60 */
} Work09393;

extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern P8Motion g_head_motion_seqs[3];
extern Work09393 *g_scene_work;

int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
void hellbiter_dispose_head_chrs(void);
void effect_task_free(void *a0);

void hellbiter_script_task(void *a0)
{
    int r2;
    int r1;
    Work09393 *w = g_scene_work;
    int i;

    r1 = effect_script_run(&g_scene_script);
    r2 = effect_motion_seq_update(&g_caster_motion_seq);
    {
        P8Motion *p = g_head_motion_seqs;
        /* DEBT(ORDER): Form the table base before entering the motion loop. */
        __asm__("" : "+r"(p));
        for (i = 0; i < 3; i++) {
            effect_motion_seq_update(&p[i]);
        }
    }
    /* DEBT(ORDER): Reload the work fields after the motion calls. */
    __asm__("" : "+r"(w) : : "memory");
    {
        Vec4_09393_0db8 *src = w->unk19E0;
        u8 *dp = (u8 *)&w->unk18F0[0].pos;
        for (i = 0; i < 3; ) {
            MMI_COPY_VEC_A3(dp, src);
            i++;
            src++;
            dp += 0x40;
            /* DEBT(ORDER): Form both vector addresses before the quadword load. */
            __asm__("" :  : "r"(i));
        }
    }
    if (1 == r1 && r2 == r1) {
        w->unk1C60 = 1;
        hellbiter_dispose_head_chrs();
        effect_task_free(a0);
    }
}
