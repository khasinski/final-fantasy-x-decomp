/* tu_287 0x266f10-0x268680: low; ~ppp (config/tu_map.tsv) */
#include "common.h"
#include "ffx/particle_step.h"
#include "vu0.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"

void func_00266F10(void)
{
    PtrTab3 tab = D_00573F88; /* unused local copy of the table */
}

void func_00266F40(void) {
}

void func_00266F48(R6Link *n) {
    func_002EF240(D_00573F98);
    for (; n != 0; n = n->next) {
        func_002EF240(D_00573FA8, n);
    }
}

void *pppMemAlloc(HHead *heap, HHead *sub, int size)
{
    void *p = pppAlloc(heap, size);

    D_0036F204 = 0;
    if (p == 0) {
        if (sub->first == 0 || (p = pppAlloc(sub, size)) == 0) {
            func_002EF240(D_00573FB0, size);
            D_0036F204 = 1;
            return 0;
        }
    }
    return p;
}

void func_00267028(HHead *heap, HHead *sub, void *p)
{
    HBlk *blk = p;

    if (p != 0) {
        if (blk <= heap->last) {
            ((int (*)(HHead *, void *))pppFree)(heap, p);
        } else {
            ((int (*)(HHead *, void *))pppFree)(sub, p);
        }
    }
}

void func_00267070(T6_ColMgr *grp)
{
    int i;

    for (i = 0; i < grp->callbackCount; i++) {
        T6_PrOps *c = grp->callbacks[i];

        if (c->onStart != 0) {
            c->onStart(grp);
        }
    }
}

void func_002670E0(T6_ColMgr *grp)
{
    int i;

    for (i = 0; i < grp->callbackCount; i++) {
        T6_PrOps *c = grp->callbacks[i];

        if (c->beforeStep != 0) {
            c->beforeStep(grp);
        }
    }
}

void func_00267150(T6_ColMgr *grp)
{
    int i;

    for (i = 0; i < grp->callbackCount; i++) {
        T6_PrOps *c = grp->callbacks[i];

        if (c->afterStep != 0) {
            c->afterStep(grp);
        }
    }
}

/* Unlike work slots, the event table offset is measured from the object start. */
static inline PropertyEvent **scriptEvents(ScriptWork *object, T6_PrDef *def)
{
    return (PropertyEvent **)((u8 *)object + def->eventTableOffset); /* DEBT(CAST): class-specific offset to the event pointer table */
}

static inline PropertyEvent *currentEvent(ScriptWork *object, T6_PrDef *def, T6_PrEnt *property, int index)
{
    PropertyEvent **cursor = scriptEvents(object, def) + index;
    PropertyEvent *event = *cursor;
    PropertyEvent *next = (PropertyEvent *)((u8 *)event + property->eventSize);

    if (next->frameTime == object->frameTime) {
        event = next;
        *cursor = event;
    }
    return event;
}

void func_002671C0(ScriptWork *o)
{
    T6_PrDef *def = o->cls->def;
    PropertyEvent **w = scriptEvents(o, def);
    T6_PrEnt *e;
    int i;

    for (i = 0; i < def->n; i++) {
        e = &def->ent[i];
        *w++ = e->initialEvent;
        if (e->ops != 0 && e->ops->onLoop != 0) {
            e->ops->onLoop(o, e);
        }
    }
}

void func_00267270(ScriptWork *o)
{
    T6_PrDef *def = o->cls->def;
    PropertyEvent **w = scriptEvents(o, def);
    T6_PrEnt *e;
    int i;

    for (i = 0; i < def->n; i++) {
        e = &def->ent[i];
        *w++ = e->initialEvent;
        if (e->ops != 0 && e->ops->onCreate != 0) {
            e->ops->onCreate(o, e);
        }
    }
}

ScriptWork *func_00267320(T6_ColMgr *m, T6_PrCls *cls)
{
    T6_PrDef *def = cls->def;
    ScriptWork *o;
    ScriptWork *cur;
    ScriptWork **prev;
    int prio;

    o = pppMemAlloc(&D_006A3924->main, &D_006A3924->sub, def->eventTableOffset + def->n * sizeof(PropertyEvent *));
    if (o == 0) {
        return 0;
    }
    cur = m->list;
    o->frameTime = 0;
    o->pts = 0;
    o->normals = 0;
    o->cls = cls;
    if (cur == 0) {
        cls->first = o;
        m->list = o;
        o->next = 0;
    } else if (cls->first != 0) {
        ScriptWork **next = &o->next;
        *next = cls->first->next;
        cls->first->next = o;
    } else {
        prio = def->prio;
        prev = &m->list;
        cur = m->list;
        do {
            if (cur->cls->def->prio >= prio) {
                cls->first = o;
                *prev = o;
                o->next = cur;
                goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            prev = &cur->next;
            cur = cur->next;
        } while (cur != 0);
        cls->first = o;
        *prev = o;
        o->next = 0;
    }
done:
    cls->count++;
    func_00267270(o);
    return o;
}

void pppDeletePObject(ScriptWork *o)
{
    T6_PrCls *cls = o->cls;
    T6_PrDef *def = cls->def;
    T6_PrEnt *e;
    int i;

    for (i = 0; i < def->n; i++) {
        e = &def->ent[i];
        if (e->ops != 0 && e->ops->onDelete != 0) {
            e->ops->onDelete(o, e);
        }
    }
    if (--cls->count == 0) {
        cls->first = 0;
    } else if (cls->first == o) {
        cls->first = o->next;
    }
    func_00267028(&D_006A3924->main, &D_006A3924->sub, o);
}

void _pppAllFreePObject(Slot80 *s)
{
    ScriptWork *o;
    ScriptWork *next;

    for (o = s->list; o != 0; o = next) {
        next = o->next;
        pppDeletePObject(o);
    }
    s->list = 0;
    if (s->classes != 0) {
        func_00267028(&D_006A3924->main, &D_006A3924->sub, s->classes);
        s->classes = 0;
    }
    D_006A3BC8 = 0;
}

void pppSetMatrix(Slot80 *slot)
{
    ParticleModelMatrix *matrix = D_006A3930;
    Vec4 *y;
    Vec4 *z;

    pppGetRotMatrixXYZ(matrix, slot->pose.angles);
    __asm__ volatile("qmtc2.ni %0, $vf9\n"
                     "lqc2     $vf10, 0(%1)\n"
                     "vmulx.xyz $vf10, $vf10, $vf9x\n"
                     "sqc2     $vf10, 0(%1)"
                     :
                     : "r"(slot->pose.scale[0]), "r"(matrix)
                     : "memory");

    y = &matrix->basis[1];
    __asm__ volatile("qmtc2.ni %0, $vf9\n"
                     "lqc2     $vf10, 0(%1)\n"
                     "vmulx.xyz $vf10, $vf10, $vf9x\n"
                     "sqc2     $vf10, 0(%1)"
                     :
                     : "r"(slot->pose.scale[1]), "r"(y)
                     : "memory");

    z = &matrix->basis[2];
    __asm__ volatile("qmtc2.ni %0, $vf9\n"
                     "lqc2     $vf10, 0(%1)\n"
                     "vmulx.xyz $vf10, $vf10, $vf9x\n"
                     "sqc2     $vf10, 0(%1)"
                     :
                     : "r"(slot->pose.scale[2]), "r"(z)
                     : "memory");

    matrix->x = slot->pose.position.x;
    matrix->y = slot->pose.position.y;
    matrix->z = slot->pose.position.z;
}

typedef union PdtCallback {
    s32 count;
    u32 index;
    T6_PrOps *ops;
} PdtCallback;

typedef union PdtClass {
    s32 count;
    u32 offset;
    T6_PrDef *def;
} PdtClass;

void _pppStartPart(T6_ColMgr *mng, s32 a1, PppPdt *part, s32 a3)
{
    u32 *pdt = (u32 *)part;
    register u8 *base __asm__("$4"); /* DEBT(REG): retain PDT base in a0 while advancing the header cursor */
    u32 *callbackWords;
    u32 *classWords;
    s32 cnt;
    T6_PrDef *node;
    T6_PrCls *slot;
    u8 idx;

    ppvMng = mng;
    func_00266F10();
    mng->specular = 0;
    mng->scale[0] = 0x1000;
    mng->scale[1] = 0x1000;
    mng->scale[2] = 0x1000;
    mng->scale[3] = 0x1000;
    base = (u8 *)pdt;
    mng->duration = *pdt++;
    mng->looping = *(u8 *)pdt;
    pdt++;
    {
        register u32 off __asm__("$2") = *pdt++; /* DEBT(REG): use v0 for the first table offset */
        callbackWords = (u32 *)(base + off);
    }
    classWords = (u32 *)(base + *pdt++);
    mng->callbackCount = *callbackWords++;
    mng->callbacks = (T6_PrOps **)callbackWords;
    cnt = *classWords++;
    mng->definitions = (T6_PrDef **)classWords;
    mng->count = cnt;
    if (cnt != 0) {
        void *mem = pppMemAlloc(&D_006A3924->main, &D_006A3924->sub, cnt * sizeof(T6_PrCls));
        mng->classes = mem;
        if (mem == 0) {
            mng->status = PPP_SLOT_IDLE;
            return;
        }
    } else {
        mng->classes = 0;
    }
    node = (T6_PrDef *)pdt;
    if (node->next != 0) {
        mng->p2C = 0;
    }
    mng->currentTime = 0;
    mng->stopMode = PPP_STOP_NONE;
    if (mng->count == 0) {
        mng->p2C = 0;
    } else {
        mng->p2C = node;
    }
    mng->step = a1;
    mng->list = 0;
    slot = mng->classes;
    idx = 0;
    do {
        s32 w10 = node->startTime;
        slot->callbackIndex = idx++;
        slot->def = node;
        slot->spawnTime = w10;
        slot->first = 0;
        slot->count = 0;
        node = node->next;
        slot++;
    } while (node != 0);
    if (a3 != 0) {
        func_00267070(mng);
    }
}

void _pppInitPdt(PppPdt *pdt, T6_PrOps *ops)
{
    u8 *base = (u8 *)pdt;
    T6_PrDef *node = &pdt->first;
    PdtCallback *callbacks = (PdtCallback *)(base + pdt->callbackOffset);
    PdtClass *classes = (PdtClass *)(base + pdt->classOffset);
    s32 callbackCount = (callbacks++)->count;
    s32 classCount = (classes++)->count;
    s32 i, j;

    if (node->next == 0) {
        return;
    }

    for (;;) {
        T6_PrDef *next;
        node->next = (T6_PrDef *)((u32)node->next + base);
        for (i = 0; i < node->n; i++) {
            T6_PrEnt *item = &node->ent[i];
            item->initialEvent = (PropertyEvent *)((u32)item->initialEvent + base);
            item->ops = &ops[(u32)item->ops];
            item->slot = (s32 *)((u32)item->slot + base);
        }
        next = node->next;
        if (next->next == 0) {
            break;
        }
        node = next;
    }
    node->next = 0;

    for (j = 0; j < callbackCount; j++) {
        callbacks[j].ops = &ops[callbacks[j].index];
    }
    for (j = 0; j < classCount; j++) {
        classes[j].def = (T6_PrDef *)(classes[j].offset + (u32)base);
    }
}

/* The four tables and their entries store byte offsets from the same
 * file header. Resolve them once before starting any particle instance. */
void _pppInitData(HeapCfg *file, T6_PrOps *ops)
{
    HeapCfg *cfg = file;
    u32 base = (u32)file;
    PppPdt **part;
    T6_LtRes *resource;
    ShapeAnimation **animation;
    T6_LtGrp *group;
    int i, j, k, l;

    cfg->parts = (PppPdt **)((u32)cfg->parts + base);
    cfg->res = (T6_LtRes *)((u32)cfg->res + base);
    cfg->tbl = (ShapeAnimation **)((u32)cfg->tbl + base);
    cfg->grp = (T6_LtGrp *)((u32)cfg->grp + base);
    part = cfg->parts;
    i = cfg->partCount;
    while (i-- != 0) {
        *part = (PppPdt *)((u32)*part + base);
        _pppInitPdt(*part, ops);
        part++;
    }
    resource = cfg->res;
    j = cfg->resourceCount;
    while (j-- != 0) {
        resource->pts = (T6_LtPt *)((u32)resource->pts + base);
        resource->data18 = (void *)((u32)resource->data18 + base);
        resource->shape = (OmdH *)((u32)resource->shape + base);
        resource++;
    }
    animation = cfg->tbl;
    k = cfg->animationCount;
    while (k-- != 0) {
        *animation = (ShapeAnimation *)((u32)*animation + base);
        animation++;
    }
    group = cfg->grp;
    l = cfg->groupCount;
    while (l-- != 0) {
        group->idx = (u16 *)((u32)group->idx + base);
        group++;
    }
}

void pppInitEnv(HeapMgr *m, HeapCfg *cfg, void *buf, int size)
{
    D_006A3924 = m;
    if (cfg != 0) {
        m->res = cfg->res;
        m->tbl = cfg->tbl;
        m->grp = cfg->grp;
    }
    pppCreateHeap(&m->main, buf, size);
    m->sub.first = 0;
}

void func_00267AC0(void) {
}

extern s32 D_0036F20C;
extern char D_00573FD0[];

/* The FP runner aborts immediately if a callback exhausts both heaps. */
static inline void advanceProperties(T6_ColMgr *m, int fp)
{
    int i;
    int j;
    u32 mask;
    ScriptWork *obj;
    ScriptWork **prev;

    for (i = 0; i < m->count; i++) {
        T6_PrCls *cls = &m->classes[i];
        T6_PrDef *def;

        if (fp && m->classes == 0) {
            continue;
        }
        if (cls == 0) {
            continue;
        }
        def = cls->def;
        if (def == 0) {
            continue;
        }
        D_0036F20C += cls->count;
        if (cls->count == 0) {
            continue;
        }
        for (j = 0; j < def->n; j++) {
            T6_PrEnt *pr = &def->ent[j];
            T6_PrOps *ops = pr->ops;
            PropertyFrameCb onFrame;
            PropertyFrameCb afterFrame;
            ScriptWork *cur;
            int cnt;

            if (ops != 0) {
                if (ops->runClass != 0) {
                    ops->runClass(cls, def, pr, j);
                } else {
                    onFrame = ops->onFrame;
                    afterFrame = ops->afterFrame;
                    cur = cls->first;
                    if (onFrame != 0) {
                        if (afterFrame == 0) {
                            cnt = cls->count;
                            do {
                                PropertyEvent *p = currentEvent(cur, def, pr, j);
                                ScriptWork *next;
                                next = cur->next;
                                onFrame(cur, p, pr);
                                if (fp && D_0036F204 != 0) {
                                    return;
                                }
                                cur = next;
                            } while (--cnt != 0);
                        } else {
                            cnt = cls->count;
                            do {
                                PropertyEvent *p = currentEvent(cur, def, pr, j);
                                ScriptWork *next;
                                next = cur->next;
                                onFrame(cur, p, pr);
                                if (fp && D_0036F204 != 0) {
                                    return;
                                }
                                if (!def->skipAfterFrame) {
                                    afterFrame(cur, p, pr);
                                }
                                if (fp && D_0036F204 != 0) {
                                    return;
                                }
                                cur = next;
                            } while (--cnt != 0);
                        }
                    } else if (afterFrame != 0) {
                        if (!def->skipAfterFrame) {
                            cnt = cls->count;
                            do {
                                PropertyEvent *p = currentEvent(cur, def, pr, j);
                                afterFrame(cur, p, pr);
                                if (fp && D_0036F204 != 0) {
                                    return;
                                }
                                cur = cur->next;
                            } while (--cnt != 0);
                        }
                    }
                }
            } else {
                func_002EF240(D_00573FD0);
            }
        }
        if (D_006A3BC4 == 0) {
            ScriptWork *cur = cls->first;
            int cnt = cls->count;

            do {
                cur->frameTime += 0x1000;
                cur = cur->next;
            } while (--cnt != 0);
        }
    }
    if (D_006A3BC4 != 0) {
        return;
    }
    mask = 0;
    prev = &m->list;
    {
        ScriptWork *next;
        for (obj = m->list; obj != 0; obj = next) {
            T6_PrDef *def = obj->cls->def;
            next = obj->next;

            if (m->stopMode == PPP_STOP_NONE && obj->frameTime >= def->loopEnd) {
                obj->frameTime = def->loopStart;
                func_002671C0(obj);
            } else {
                u32 lim = def->endTime;
                mask |= lim;
                if ((u32)obj->frameTime >= lim) {
                    *prev = next;
                    pppDeletePObject(obj);
                    continue;
                }
            }
            prev = &obj->next;
        }
    }
    if (m->stopMode != PPP_STOP_NONE && mask == 0x70000000) {
        obj = m->list;
        while (obj != 0) {
            ScriptWork *del = obj;
            obj = obj->next;
            pppDeletePObject(del);
        }
        m->list = 0;
    }
}
void func_00267AC8(T6_ColMgr *m)
{
    advanceProperties(m, 0);
}

void func_00267F10(T6_ColMgr *m)
{
    T6_PrCls *e;
    int i;

    for (i = 0; i < m->count; i++) {
        e = &m->classes[i];
        if (m->classes == 0 || e == 0) {
            continue;
        }
        if (m->currentTime < e->spawnTime) {
            continue;
        }
        e->spawnTime = 0x7FFFFFFF;
        if (func_00267320(m, e) == 0) {
            break;
        }
    }
}

static inline int advanceManagerTime(T6_ColMgr *m)
{
    if (D_006A3BC4 != 0) {
        return 0;
    }
    m->previousTime = m->currentTime;
    m->currentTime += m->step;
    if (m->looping != 0) {
        if (m->stopMode != PPP_STOP_NONE) {
            return m->list == 0;
        }
        if (m->currentTime > 0x6FFFFFFF) {
            m->currentTime = 0x70000000;
            m->previousTime = 0x70000000 - m->step;
        }
        return 0;
    }
    return m->currentTime >= m->duration;
}

int _pppRunPart(Slot80 *m, int flags)
{
    ppvMng = m;
    if (flags & PARTICLE_BEFORE_STEP) {
        func_002670E0(m);
    }
    func_00267F10(m);
    func_00267AC8(m);
    if (flags & PARTICLE_AFTER_STEP) {
        func_00267150(m);
    }
    return advanceManagerTime(m);
}

void func_00268080(T6_ColMgr *m)
{
    advanceProperties(m, 1);
}

int _pppRunPartFp(void *a, int flags)
{
    T6_ColMgr *m = a;

    ppvMng = m;
    if (flags & PARTICLE_BEFORE_STEP) {
        func_002670E0(m);
    }
    D_0036F204 = 0;
    func_00267F10(m);
    if (D_0036F204 != 0) {
        if (flags & PARTICLE_AFTER_STEP) {
            func_00267150(m);
        }
        return 1;
    }
    func_00268080(m);
    if (D_0036F204 != 0) {
        if (flags & PARTICLE_AFTER_STEP) {
            func_00267150(m);
        }
        return 1;
    }
    if (flags & PARTICLE_AFTER_STEP) {
        func_00267150(m);
    }
    return advanceManagerTime(m);
}

void func_00268610(Slot80 *owner, PartCallback *tbl, void *context)
{
    ScriptWork *n = owner->list;
    ScriptWork *next;

    while (n != 0) {
        PartCallback fn = tbl[n->cls->callbackIndex];

        next = n->next;
        if (fn != 0) {
            fn(n, context);
        }
        n = next;
    }
}
