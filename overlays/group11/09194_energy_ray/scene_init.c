#include "common.h"
#include "shared/battle/aeon_attack_scene_globals.h"

#include "shared/particle/beam/energy_ray_scene.h"

typedef struct {
    void *chr;
    void *parent;
    s32 id;
    u8 keepPlace;
} ChrInit;

extern u8 g_target_ids;
extern EgoTaskTag g_task_tag;
extern u8 g_caster_pos[];
extern u8 g_caster_rot[];
extern EgoChr g_summoner_ego_chr;
extern EgoChr g_target_ego_chr;

extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void EgoLookAng_init(void *);
extern void EgoChr_init(void *);

void energy_ray_scene_start(EnergyRayScene *scene) {
    union {
        void *p[4];
        EgoTaskInit init;
        EgoTaskArg queue;
        ChrInit chr;
    } msg;

    msg.init.obj = &scene->task;
    msg.init.func = energy_ray_scene_task;
    msg.init.context = scene;
    EgoTask_init(&msg.init);

    msg.queue.task = &g_task_tag;
    msg.queue.link = &scene->task.link;
    EgoTaskTag_push_back(&msg.queue);

    scene->state = 0;
    msg.p[0] = &scene->casterLook;
    msg.p[1] = g_caster_rot;
    msg.p[2] = &g_target_center;
    msg.p[3] = g_caster_pos;
    EgoLookAng_init(&msg);

    {
        float rise = -3.0f;
        s32 halfPi;
        EgoChr *summoner;
        s32 casterId;
        scene->casterLook.flag51 = 1;
        scene->velocity.x = 0;
        halfPi = -0x2000;
        casterId = g_caster_id;
        summoner = &g_summoner_ego_chr;
        scene->casterLook.rate[0] = 0;
        scene->casterLook.rate[1] = 0;
        scene->casterLook.rate[2] = 0;
        scene->velocity.y = rise;
        scene->casterLook.angleOffset[0] = halfPi;

        if (MsGetSummonerNum(casterId) == 0xFF) {
            s32 one = 1;
            msg.chr.chr = summoner;
            msg.chr.parent = &g_scene_root;
            msg.chr.id = 1;
            msg.chr.keepPlace = 0;
            EgoChr_init(&msg);
        } else {
            s32 v = MsGetSummonerNum(g_caster_id);
            msg.chr.chr = summoner;
            msg.chr.parent = &g_scene_root;
            msg.chr.id = v;
            msg.chr.keepPlace = 0;
            EgoChr_init(&msg);
        }

        msg.chr.chr = &g_target_ego_chr;
        msg.chr.parent = &g_scene_root;
        msg.chr.id = g_target_ids;
        msg.chr.keepPlace = 0;
        EgoChr_init(&msg);
    }
}
