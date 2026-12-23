#include "scene.h"
#include "ovl_resident.h"

extern void MsEffectEndMotion(s32, s32);
extern void EgoListItm_unlink(void *);

void passado_mindy_anim_task(AnimationTask *s2) {
    void *m0[1];
    Animation *s0 = s2->work;
    CharacterNode *s1 = s0->source;

    for (;;) {
        switch (s0->state) {
        case 0:
            MsEffectSetMotion(s1->animation, 184);
            s0->state++;
            break;
        case 1:
            if (MsEffectCheckMotion(s1->animation) != 0) {
                MsEffectSetMotion(s1->animation, 185);
                s0->state++;
            }
            break;
        case 10:
            MsEffectSetMotion(s1->animation, 186);
            s0->timer = 96;
            s0->state++;
            break;
        case 11:
            if (s0->timer <= 0) {
                s0->state = 20;
                continue;
            }
            break;
        case 20:
            MsEffectSetMotion(s1->animation, 187);
            s0->state++;
            break;
        case 21:
            if (MsEffectCheckMotion(s1->animation) != 0) {
                MsEffectEndMotion(s1->animation, 0);
                m0[0] = s2->task;
                EgoListItm_unlink(m0);
                s0->state = 20000;
            }
            break;
        }
        s0->timer--;
        break;
    }
}
