#include "particle_step.h"
#include "ffx/types.h"
#include "scene.h"

#include "vu0.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern u8 D_006A3BB0[];
extern void *D_006A3BCC;

extern void func_00267658(Slot80 *, s32, PppPdt *, s32);
extern void func_01B02038(void *, s32, s32, s32);
extern void func_01B017F8(void *, void *);
extern void func_002DD3C0(void *, void *, void *);
extern void func_002DD948(void *, void *);
extern s32 func_01B01B20(SoundSequence *);

SceneParticle *ovl_09088_20b8(ParticleManager *mgr, SceneParticle *obj, s32 idx, s32 a3, s32 t0, s32 t1, float scale)
{
    obj->position[0] = obj->position[1] = obj->position[2] = 0.0f;
    obj->position[3] = 1.0f;
    obj->scaleX = obj->scaleY = obj->scaleZ = obj->scaleW = scale;
    D_006A3924 = mgr;
    obj->angles[0] = obj->angles[1] = obj->angles[2] = obj->angles[3] = 0;
    func_00267658((Slot80 *)obj, 0x1000, mgr->cfg->parts[idx], 1);
    func_01B02038(obj, a3, t0, t1);
    func_01B026C0(&mgr->list, obj);
    return obj;
}

s32 ovl_09088_2198(ParticleManager *mgr, void *a1)
{
    float m00[4][4];
    float m40[4][4];
    float v80[4];
    s32 cnt;
    ParticleList *list = &mgr->list;
    SceneParticle *e;
    float (*m40p)[4];

    list->links.val = list->links.prev;
    cnt = 0;
    D_006A3924 = mgr;
    if (a1 != 0) {
        D_006A3BCC = a1;
    }
    func_01B017F8(D_006A3A70, D_006A3970);
    m40p = m40;
    func_002DD128(m40p);

    while ((e = func_01B029B0(list)) != 0) {
        if (e->flags & 0x8000) {
            if (!(e->flags & 1)) {
                if (e->delay == 0) {
                    Slot80 *slot = (Slot80 *)e;
                    if (e->onTick != 0) {
                        e->onTick(e);
                    }
                    if (e->onFrame != 0 && e->trigger == e->frame) {
                        e->onFrame(e);
                    }
                    switch (e->mode) {
                    case 1:
                        func_002DD3C0(m00, m40p, e->rotation);
                        break;
                    case 2:
                        __asm__ volatile("lq       $7, 0(%0)\n"
                                         "sq       $7, 0(%1)"
                                         :
                                         : "r"(e->basisX), "r"(m00[0])
                                         : "$7", "memory");
                        copy_vec(m00[1], e->basisY);
                        copy_vec(m00[2], e->basisZ);
                        copy_vec(m00[3], m40[3]);
                        break;
                    default:
                        func_002DD1C8(m00, m40p, e->rotation[2]);
                        func_002DD270(m00, m00, e->rotation[0]);
                        func_002DD318(m00, m00, e->rotation[1]);
                        break;
                    }
                    func_002DCE08(v80, m00, e->offset);
                    func_002DD998(m00[0], m00[0], e->scaleX);
                    func_002DD998(m00[1], m00[1], e->scaleY);
                    func_002DD998(m00[2], m00[2], e->scaleZ);
                    m00[3][0] = e->translation[0] + v80[0];
                    m00[3][1] = e->translation[1] + v80[1];
                    m00[3][2] = e->translation[2] + v80[2];
                    func_002DD948(e->position, m00[3]);
                    func_002DD0C0(D_006A3930, m00);
                    if (e->slotCallbacks != 0) {
                        D_006A3BC8 = e->slotCallbacks;
                    }
                    copy_vec(D_006A3BB0, e->color);
                    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
                    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
                    D_006A3924 = mgr;
                    if (func_00267FA0(slot, PARTICLE_STEP_CALLBACKS) == 1) {
                        D_006A3924 = mgr;
                        func_00267530(slot);
                        e->flags &= 0x7FFF;
                        func_01B02820(list, e);
                    } else if (e->partCallbacks != 0) {
                        func_00268610(slot, e->partCallbacks, 0);
                    }
                    if (e->sound != 0) {
                        if (func_01B01B20(e->sound) == 1) {
                            e->sound = 0;
                        }
                    }
                    e->frame++;
                } else {
                    e->delay--;
                }
            }
            cnt++;
        }
        if (e == func_01B029B0(list)) {
            func_01B02950(list);
        }
    }

    return cnt == 0;
}
