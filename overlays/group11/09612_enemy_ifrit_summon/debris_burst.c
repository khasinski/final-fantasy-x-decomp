#include "group11/09348_ifrit_summon/particle_part_scene.h"

extern PartScene9612 *g_scene_work;
extern void ifrit_summon_debris_part1_cb(struct ScriptWork *, void *);
extern void ifrit_summon_debris_part2_cb(struct ScriptWork *, void *);
extern void ifrit_summon_spawn_burst_embers(void);
extern void ifrit_summon_spawn_rising_sparks(void);
extern void effect_screen_blur_start(BlurTrack *, s32);
extern void effect_screen_shake_start(ParticleShake *, s32);

void ifrit_summon_debris_explode_start(void) {
    PartScene9612 *base = g_scene_work;
    PartCallback *firstCallbacks = base->parts.firstCallbacks;
    ParticlePart *firstParts = base->parts.first;
    P8PObj *firstObject = &base->parts.objects[3];
    PartCallback *secondCallbacks = base->parts.secondCallbacks;
    ParticlePart *secondParts = base->parts.second;
    P8PObj *secondObject = &base->parts.objects[5];
    BlurTrack *blur = &base->blurs[0];
    ParticleShake *shake = &base->shakes[0];
    ParticlePart *p;
    s32 i;

    for (i = 0x2F; i >= 0; i--) {
        firstCallbacks[i] = 0;
    }
    for (i = 0x16; i < 0x30; i++) {
        firstCallbacks[i] = ifrit_summon_debris_part1_cb;
    }
    p = firstParts;
    for (i = 0; i < 0x1A; i++, p++) {
        p->state = 0;
    }
    firstObject->partCallbacks = firstCallbacks;

    for (i = 0x1E; i >= 0; i--) {
        secondCallbacks[i] = 0;
    }
    for (i = 4; i < 0x1F; i++) {
        secondCallbacks[i] = ifrit_summon_debris_part2_cb;
    }
    p = secondParts;
    for (i = 0; i < 0x1B; i++, p++) {
        p->state = 0;
    }
    secondObject->partCallbacks = secondCallbacks;

    ifrit_summon_spawn_burst_embers();
    ifrit_summon_spawn_rising_sparks();

    base->blurs[0].onFinish = 0;
    blur->start = 0x64;
    blur->end = 0x28;
    blur->delay = 0;
    effect_screen_blur_start(blur, 0x50);

    effect_screen_shake_start(shake, 0x28);
    SetPartShake(shake);
}
