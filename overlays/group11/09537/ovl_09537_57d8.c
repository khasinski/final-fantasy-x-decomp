#include "ego_init.h"
#include "ovl_resident.h"

/* Fire Fury: four explosions around the target, one after the other. */
typedef struct FireFuryBurst {
    EgoTask task;
    u8 pad018[8];
    EgoNdPart parts[4];         /* 0x020 */
    EgoVec positions[4];        /* 0x420 */
    EgoVec scales[4];           /* 0x4E0 */
    EgoVec center;              /* 0x5A0 */
    EgoStdMat transforms[4];    /* 0x5D0 */
    float time;                 /* 0xB10 seconds */
    float size;                 /* 0xB14 */
    int index;                  /* 0xB18 next explosion */
    int state;                  /* 0xB1C 255: free */
    EgoChr *target;             /* 0xB20 */
    EgoSe se;                   /* 0xB24 */
} FireFuryBurst;

extern float g_burst_times_sec[];           /* time of each explosion */
extern int g_caster_id;
extern EgoIVec g_root_rot;           /* default rotation */
extern EgoStdMat g_root_mat;         /* world */
extern EgoNode g_scene_root;           /* parent of the transforms */
extern EgoNode g_effect_root;           /* parent of the drawn objects */
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void EgoSe_detach(void *);
extern void EgoSe_free(void *);

static __inline__ void ego_se_detach(EgoSe *se)
{
    EgoSe *m = se;
    EgoSe_detach(&m);
}

static __inline__ void ego_se_free(EgoSe *se)
{
    EgoSe *m = se;
    EgoSe_free(&m);
}

void fire_fury_burst_task(EgoTaskCall *call)
{
    FireFuryBurst *burst = call->context;
    int i;
    int done;

    burst->time += 1.0f / 30.0f;
    switch (burst->state) {
    case 0:
        if (burst->time >= g_burst_times_sec[burst->index]) {
            if (burst->index == 2) {
                MsSetDamage(g_caster_id, burst->target->id, 32);
            }
            ego_vec_init(&burst->positions[burst->index], &g_scene_root);
            burst->positions[burst->index].v.x = (frnd() - 1.0f) * 8.0f - 4.0f;
            burst->positions[burst->index].v.y = 2.5f - (frnd() - 1.0f) * 7.0f;
            burst->positions[burst->index].v.z = (frnd() - 1.0f) * 8.0f - 4.0f;
            sceVu0ScaleVector(&burst->positions[burst->index].v, &burst->positions[burst->index].v, burst->size);
            sceVu0AddVector(&burst->positions[burst->index].v, &burst->positions[burst->index].v, &burst->center.v);
            burst->positions[burst->index].v.w = 1.0f;

            ego_vec_init(&burst->scales[burst->index], &g_scene_root);
            burst->scales[burst->index].v.x = 1.0f;
            burst->scales[burst->index].v.y = 1.0f;
            burst->scales[burst->index].v.z = 1.0f;
            sceVu0ScaleVector(&burst->scales[burst->index].v, &burst->scales[burst->index].v, burst->size);
            burst->scales[burst->index].v.w = (frnd() - 1.0f) * 0.6f + 0.9f;
            ego_std_mat_init(&burst->transforms[burst->index], &g_scene_root, &g_root_mat, &burst->positions[burst->index], &g_root_rot,
                             &burst->scales[burst->index]);
            ego_part_init(&burst->parts[burst->index], &g_effect_root, &burst->transforms[burst->index], g_particle_cfg, &g_particle_heap_mgr, 0);

            if (++burst->index >= 4) {
                burst->state++;
            }
        }
        break;
    case 1:
        done = 4;
        for (i = 0; i < 4; i++) {
            done &= burst->parts[i].flags;
        }
        if (done) {
            for (i = 0; i < 4; i++) {
                ego_vec_detach(&burst->positions[i]);
                ego_vec_free(&burst->positions[i]);
                ego_vec_detach(&burst->scales[i]);
                ego_vec_free(&burst->scales[i]);
                ego_std_mat_detach(&burst->transforms[i]);
                ego_std_mat_free(&burst->transforms[i]);
            }
            ego_vec_detach(&burst->center);
            ego_vec_free(&burst->center);
            ego_se_detach(&burst->se);
            ego_se_free(&burst->se);
            ego_task_unlink(call->task);
            burst->state = 255;
        }
        break;
    }
}
