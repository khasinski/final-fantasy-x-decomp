#include "death_work.h"
#include "scene_state.h"

extern void ego_death_burst_start(DeathBurst *, void *, float);

void ego_death_burst_spawner_task(EgoTaskCall *call) {
    u8 pad[0x60]; /* DEBT(PADDING): not used, stack space of the original */
    DeathBurstSpawner *spawner = call->context;

    switch (spawner->state) {
    case 0:
        spawner->state = 10;
        spawner->timer = 40;
        break;
    case 10:
        if (spawner->timer <= 0) {
            int idx = spawner->count % 2;
            if (spawner->bursts[idx].state == 20000) {
                ego_death_burst_start(&spawner->bursts[idx], spawner->position, 1.0f);
                spawner->timer = 55;
                spawner->count++;
            }
        }
        break;
    case 10000:
        ego_task_unlink(call->task);
        ego_task_free(call->task);
        spawner->state = 20000;
        break;
    }
    spawner->timer--;
    (void)pad;
}
