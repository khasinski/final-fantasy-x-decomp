#include "event_particles.h"

extern float Ch_GetRot(struct Chr *chr);
extern struct Chr *op_get_chrhd_by_chrno(int key);

void event_particle_group_reset(EventParticleGroup *group)
{
    EventParticle *particle = group->objs;
    int i;
    for (i = 0; i < 12; i++) {
        particle->secondBone = -1;
        particle->bone = -1;
        particle->slot.slotIndex = 0;
        particle++;
    }
}

void event_particle_group_bind_chr(EventParticleGroup *group, int chrNo)
{
    struct Chr *character = op_get_chrhd_by_chrno(chrNo);
    group->character = character;
    group->yaw = (s16)(Ch_GetRot(character) * 32768.0f / 3.1415927f);
}
