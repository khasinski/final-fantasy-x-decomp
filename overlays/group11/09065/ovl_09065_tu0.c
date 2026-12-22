#include "ffx/particle_step.h"
#include "particle_bindings.h"
#include "particle_slot.h"

extern u8 D_01B00000[];
extern T6_PrOps *D_01B00648[];
extern PartPointers D_01B006A0;
extern char D_01B0A578[];
extern char D_01B0A5A8[];
extern HeapCfg *D_01B0A5C0[64];
extern HeapCfg *D_01B0A6C0[64];
extern int D_01B0A7C0[64];
extern Slot80 D_01B0A8C0[64];
extern HeapMgr D_01B0C8C0;
extern Oef2Hdr D_01B0F8D0;
extern u8 D_01B78720[];

OvlR6Obj *opu_init(int a, void *b, Oef2Hdr *c, void *d, int e, int f, int g);

void opus_ovl_part_reset_all(int a);

#define SHARED_FN opus_ovl_init
#define SHARED_S1 D_01B0A8C0
#define SHARED_S2 D_01B0A7C0
#define SHARED_S3 D_01B0A5C0
#define SHARED_S4 D_01B0C8C0
#include "shared/func_01B00878_09065.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

void opus_ovl_shutdown(void)
{
    V6MirrorState *d = &g_OpRuntimeState;

    D_0054D5E8[1] = 0;
    d->b11 = 0;
    if (d->mirror != 0) {
        func_206C3B8(1);
        func_206C3B8(2);
        func_206C3B8(0x8003);
    }
}

void func_01B009F0(void)
{
}

#define SHARED_FN opus_ovl_run_before
#define SHARED_S1 DebugPrintf
#define SHARED_S2 D_01B0A578
#include "shared/func_01B005A8_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

#define SHARED_FN opus_ovl_run_after
#include "shared/func_01B00AA8_09065.inc.c"
#undef SHARED_FN

void func_01B00BA8(void)
{
}

void opus_ovl_run_post(void)
{
    OvlR6Obj *o = D_0054D5E8[1];

    (void)*(volatile u32 *)0x10000000; /* volatile: EE T0_COUNT (HW MMIO) */
    if (o != 0) {
        if (o->w58 == 0) {
            o->w54 = g_OpEffectPacketCursor;
        }
        opu_main_host(1, 2);
        if (o->w58 == 0) {
            g_OpEffectPacketCursor = o->w54;
        }
    }
}

#define SHARED_FN opus_ovl_part_start
#define SHARED_S1 D_01B0C8C0
#define SHARED_S2 D_01B0A7C0
#define SHARED_S3 DebugPrintf
#define SHARED_S4 D_01B0A5A8
#define SHARED_S5 D_01B0A8C0
#include "shared/func_01B007C0_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5

#define SHARED_FN opus_ovl_part_run
#define SHARED_S1 D_01B0C8C0
#define SHARED_S2 D_01B0A7C0
#include "shared/func_01B00958_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

void opus_ovl_part_push_cfgs(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        D_01B0A6C0[i] = D_01B0A5C0[i];
    }
    opus_ovl_part_reset_all(0);
}

void opus_ovl_part_pop_cfgs(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        D_01B0A5C0[i] = D_01B0A6C0[i];
    }
}

void opus_ovl_part_reset_all(int a)
{
    int i;
    int j;

    g_PppCurrentHeapMgr = &D_01B0C8C0;
    for (i = 63; i >= 0; i--) {
        D_01B0A5C0[i] = 0;
    }
    for (j = 0; j < 64; j++) {
        if (D_01B0A7C0[j] != 0) {
            D_01B0A7C0[j] = 0;
            g_PppCurrentHeapMgr = &D_01B0C8C0;
            _pppAllFreePObject(&D_01B0A8C0[j]);
        }
    }
}

int opus_ovl_part_free(V6HeapOwner *o)
{
    Slot80 *s;

    if (o->state == 3) {
        s = o->slot;
        if (s != 0) {
            HeapMgr *m = &D_01B0C8C0;

            g_PppCurrentHeapMgr = m;
            _pppAllFreePObject(s);
            D_01B0A7C0[s->slotIndex] = 0;
            o->slot = 0;
            o->state = 0;
        }
    }
}

void opus_ovl_part_unload_oef2(Oef2Hdr *res)
{
    int i;
    int j;
    void *p;

    for (i = 0; i < res->cnt[8]; i++) {
        p = op_oef2_a_get(res, 8, i);
        if (p != 0) {
            for (j = 0; j < 64; j++) {
                if (D_01B0A5C0[j] == p) {
                    D_01B0A5C0[j] = 0;
                }
            }
        }
    }
}

void opus_ovl_part_init_heap(OvlR6Obj *o)
{
    HeapMgr *m = &D_01B0C8C0;

    if (m->res == 0) {
        pppInitEnv(m, 0, o->heapBuffer, o->heapSize);
        if (g_OpDebugMode != 0) {
            op_heap_display_set_heap(m, 0x8003);
        }
    }
}

void opus_ovl_part_bind_data(ScriptWork *work, void *context)
{
    bindPartData(&D_01B006A0, work, context);
}

void func_01B01230(void)
{
}

int opus_ovl_part_find_cfg(void *target)
{
    Oef2Hdr *res = g_OpusHandlePool.ovl;
    int i;

    if (res != 0) {
        for (i = 0; i < res->cnt[8]; i++) {
            if (op_oef2_a_get(res, 8, i) == target) {
                return i;
            }
        }
    }
    return -1;
}

#define SHARED_FN opus_ovl_boot
#define SHARED_S1 D_01B78720
#define SHARED_S2 D_01B0F8D0
#define SHARED_S3 opus_ovl_init
#include "shared/func_01B012B8_09065.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

void opus_ovl_part_init_slot(V6HeapOwner *o)
{
    INIT_PARTICLE_SLOT(o, D_01B0C8C0, opus_ovl_part_find_cfg, D_01B0A5C0, D_01B00648);
}

void func_01B01418(void)
{
}
