#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xD40];
    u_long128 vD40;
    u8 padD50[0x210];
    u_long128 vF60;
    u8 padF70[0x47C0];
    int w5730;
} Ovl09493Work_0e68;

extern void *D_01B00A94;
extern EffectScript D_01B08DA8;
extern P8Motion D_01B08E08;
extern Ovl09493Work_0e68 *D_01B08E28;
extern void *D_01B08E2C;

extern void func_01B01010(void);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(void *);
extern void shape_draw_work_reset(void);
extern int effect_script_run(EffectScript *);

void energy_rain_script_task(void *a0)
{
    Ovl09493Work_0e68 *s1 = D_01B08E28;
    int s0;
    int v0;

    shape_draw_work_reset();
    D_01B00A94 = D_01B08E2C;
    s0 = effect_script_run(&D_01B08DA8);
    v0 = effect_motion_seq_update(&D_01B08E08);
    if (s0 != 0 && v0 != 0) {
        s1->w5730 = 1;
        func_01B01010();
        effect_task_free(a0);
    } else {
        MMI_COPY_VEC_A3(&s1->vD40, &s1->vF60);
    }
}
