#include "scene.h"
#include "ffx/chr_shade.h"
#include "vu0.h"
#include "externs.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern void D_01B04400(P8Task *);

extern void func_01B04168(SeededTrail *a0);
extern void func_01B045E0(SceneMotion *a0, s32 a1);
extern void func_01B066E8(void);

void func_01B04620(void *a0)
{
    float v00[4];
    Scene9688 *g = D_01B0DCA8;
    TrailGroup *subA = &g->subA;
    SceneMotion *ent = subA->entries;
    s32 count = g->cur_slot->count;
    s32 i;

    func_01B066A0(v00);
    for (i = 0; i < count; i++, ent++) {
        s32 target = g->cur_slot->targets[i];
        s32 frames;
        P8Task *t;

        copy_vec(ent->start, v00);
        effect_target_get_pos(target, ent->end, 4);
        vec3_dir_to_pitch_yaw(ent->rotation, ent->start, ent->end);
        frames = (s32)(vec3_distance(ent->start, ent->end) / 6.0f);
        ent->remaining = frames;
        if (frames < 0) {
            ent->remaining = 1;
        }
        ent->duration = ent->remaining;
        if (subA->mode == 0) {
            func_01B04168(&ent->trail);
        }
        func_01B045E0(ent, subA->mode);
        copy_vec(ent->object.rot.f, ent->rotation);
        ent->index = i;
        ent->target = target;
        t = effect_task_alloc(D_01B04400);
        t->arg.work = ent;
        effect_task_enqueue(t);
    }

    subA->count = count;
    subA->completed = 0;
    func_01B066E8();
    Ch_SetTransparent(func_01B06578(), 0.0f, 1);
}

void func_01B047C0(EffectScript *a0)
{
    TrailGroup *subA = &D_01B0DCA8->subA;
    if (subA->count == subA->completed) {
        subA->done = 1;
        a0->state = EFFECT_SCRIPT_RUNNING;
    }
}

void func_01B047F0(void)
{
    Scene9688 *g = D_01B0DCA8;
    P8PObj *it = &g->items[16];
    particle_mgr_start(&D_01B0DBE0, it, 16, 0, 0, 0, 0.1f);
    copy_vec(g->items[16].trans.f, g->origin);
    it->rot.v.y = g->heading;
}
