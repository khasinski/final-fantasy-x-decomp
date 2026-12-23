#include "ego_spark.h"
#include "ovl_resident.h"

extern struct Oef2Hdr *D_01B00780;

extern void EgoFlash_start_fade(void *);

static __inline__ void ego_flash_start_fade(ColorTransition *flash, float rate, int repetitions)
{
    ColorTransitionMessage m;
    m.transition = flash;
    m.step = rate;
    m.repetitions = repetitions;
    EgoFlash_start_fade(&m);
}

void ego_spark_shower_task(EgoTaskCall *call)
{
    EgoFloat4 center;
    EgoFloat4 position;
    EgoSparkShower *shower = call->context;

    switch (shower->state) {
    case 0:
        ego_chr_get_bone_pos(shower->chr, 0x70, &center);
        position.w = 1.0f;

        position.x = center.x + (frnd() - 0.99f) * 50.0f;
        position.y = center.y + (frnd() - 0.99f) * 50.0f;
        position.z = center.z + (-60.0f) + frnd() * 40.0f;
        ego_spark_spawn(&shower->sparks[0], &position, frnd());

        position.x = center.x + (frnd() - 0.99f) * 50.0f;
        position.y = center.y - (frnd() - 0.99f) * 50.0f;
        position.z = center.z + (-60.0f) + frnd() * 40.0f;
        ego_spark_spawn(&shower->sparks[1], &position, frnd());

        position.x = center.x - (frnd() - 0.99f) * 50.0f;
        position.y = center.y - (frnd() - 0.99f) * 50.0f;
        position.z = center.z + (-60.0f) + frnd() * 40.0f;
        ego_spark_spawn(&shower->sparks[2], &position, frnd());

        position.x = center.x - (frnd() - 0.99f) * 50.0f;
        position.y = center.y + (frnd() - 0.99f) * 50.0f;
        position.z = center.z + (-60.0f) + frnd() * 40.0f;
        ego_spark_spawn(&shower->sparks[3], &position, frnd());

        ego_flash_init(&shower->flash, &D_01B00B88);
        shower->flash.current.r = shower->flash.current.g = shower->flash.current.b = 128.0f;
        shower->flash.current.a = 128.0f;
        shower->flash.target.r = shower->flash.target.g = shower->flash.target.b = 0.0f;
        shower->flash.target.a = 128.0f;
        ego_flash_start_fade(&shower->flash, 0.1f, 1);

        ego_se_init(&shower->se, &D_01B00B68, &D_01B00940, &D_01B008B0, D_01B00780, 0);
        shower->se.flags |= 6;
        ego_se_start(&shower->se, 0);

        shower->count = 4;
        shower->timer = 60;
        shower->state++;
        break;

    case 1:
        if (shower->timer <= 0) {
            ego_chr_get_bone_pos(shower->chr, 0x70, &center);
            center.x += frnd() * 50.0f + (-75.0f);
            center.y += frnd() * 50.0f + (-75.0f);
            center.z += frnd() * 50.0f + (-75.0f);
            position.x = 1.0f;
            ego_spark_spawn(&shower->sparks[shower->count], &center, frnd() + 0.3f);

            shower->flash.current.r = shower->flash.current.g = shower->flash.current.b = 96.0f;
            shower->flash.current.a = 128.0f;
            shower->flash.target.r = shower->flash.target.g = shower->flash.target.b = 0.0f;
            shower->flash.target.a = 128.0f;
            ego_flash_start_fade(&shower->flash, 0.1f, 1);

            shower->count++;
            shower->timer = 15;
            shower->state++;
        }
        break;

    case 2:
        if (shower->timer <= 0) {
            ego_chr_get_bone_pos(shower->chr, 0x70, &center);
            center.x += frnd() * 50.0f + (-75.0f);
            center.y += frnd() * 50.0f + (-75.0f);
            center.z += frnd() * 50.0f + (-75.0f);
            position.x = 1.0f;
            ego_spark_spawn(&shower->sparks[shower->count], &center, frnd() + 0.3f);

            shower->flash.current.r = shower->flash.current.g = shower->flash.current.b = 96.0f;
            shower->flash.current.a = 128.0f;
            shower->flash.target.r = shower->flash.target.g = shower->flash.target.b = 0.0f;
            shower->flash.target.a = 128.0f;
            ego_flash_start_fade_and_detach(&shower->flash, 0.1f, 1);

            shower->state = 10;
            shower->timer = MsRnd() % 8 + 8;
        }
        break;

    case 10:
        if (shower->timer <= 0) {
            int slot = shower->count % 12;

            if (shower->sparks[slot].state == 20000) {
                ego_chr_get_bone_pos(shower->chr, 0x70, &center);
                center.x += frnd() * 50.0f + (-75.0f);
                center.y += frnd() * 50.0f + (-75.0f);
                center.z += frnd() * 50.0f + (-75.0f);
                ego_spark_spawn(&shower->sparks[slot], &center, frnd() - 0.99f);

                shower->count++;
                shower->timer = MsRnd() % 8 + 1;
            }
        }
        break;

    case 10000:
        ego_task_unlink(call->task);
        ego_task_free(call->task);
        shower->state = 20000;
        break;
    }

    shower->timer--;
}
