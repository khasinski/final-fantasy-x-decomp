#include "p8_character_path.h"
/* EE Battle-Effect Overlay: group 0x11, file 09244 (0x01B00AF8..0x01B00C20)
 * Load base: 0x01B00000, .text: 0x01B00AF8..0x01B00C20 (1 function)
 */
#include "task_transition.h"

#include "ovl_vec.h"
#include "externs.h"
extern P8Motion g_caster_motion_seq;
extern P8CharacterPath g_caster_paths[2];
extern u8 g_particle_mgr[];

extern void effect_task_terminate_after_delay(P8Task *);

int effect_target_get_chr_id(int);
s32 MsGetChrBtlPos(int, float *);
void effect_chr_path_start(P8CharacterPath *, int, void *, float, float, float, int);
int effect_motion_seq_update(P8Motion *);
int particle_mgr_update(void *, void *);

void blades_main_task(P8Task *t)
{
    Vec4 v;
    int done = 0;
    int r1;
    int r2;

    if (g_return_started == 0) {
        if (g_caster_paths[0].flags & P8_PATH_COMPLETE) {
            P8CharacterPath *s = &g_caster_paths[1];
            MsGetChrBtlPos(effect_target_get_chr_id(-1), &v.x);
            effect_chr_path_start(s, -1, &v, 0.5f, 0.75f, 0.99f, 0x18);
            s->motion.done = 1;
            s->delay = 0x28;
            g_return_started = 1;
        }
    } else {
        int flg = g_caster_paths[1].flags & P8_PATH_COMPLETE;
        done = flg != 0;
    }

    r1 = effect_motion_seq_update(&g_caster_motion_seq);
    r2 = particle_mgr_update(g_particle_mgr, g_ppp_packet_buf);
    if (r2 == 1 && r1 == 1 && done == 1) {
        SetTaskCountdown(t, 3, effect_task_terminate_after_delay);
    }
}
