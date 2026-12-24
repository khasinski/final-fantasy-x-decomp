#ifndef FFX_V6_RUNTIME_H
#define FFX_V6_RUNTIME_H

#include "ffx/oef2.h"
#include "ffx/op_runtime.h"

#include "particle_runtime.h"

/* A controller looks up its particle slot by a 24-bit key and selects
 * a part from the active configuration at start time. */
typedef struct V6HeapOwner {
    u8 pad00[0x1A];
    u16 keyLow;
    u8 pad1C[2];
    u8 keyHigh;
    u8 pad1F[0x9C];
    u8 state;
    Slot80 *slot;
    u8 padC0[0x10];
    /* DEBT(ORDER): The union keeps the configuration reload after heap setup. */
    union {
        HeapCfg *cfg;
    } u;
    u8 partIndex;
} V6HeapOwner;

typedef OpRuntimeState V6MirrorState;

/* The effect pool, the test controls and the packet cursor. A file that defines V6_SHARED_POOL sees them with the types of the
 * main program (ffx/types_op.h). The others still have a view of their own, OvlR6Obj is OpusPool and V6DebugState is HwRegs2008250. */
#ifdef V6_SHARED_POOL
extern u8 *g_OpEffectPacketCursor;
extern OpusPool *g_OpusPools[];
extern HwRegs2008250 g_OpDebugControls;
#else
typedef struct OvlR6Obj {
    u8 pad00[0x0C];
    void *p0C;
    u8 pad10[0x40];
    void *vt50;
    int w54;
    int w58;
    u8 pad5C[0x44];
    void *heapBuffer;
    int heapSize;
    u8 *pA8;
    int wAC;
    int wB0;
} OvlR6Obj;

typedef struct V6DebugState {
    u8 pad00[0x40];
    u16 h40;
    u8 pad42[0x66];
    Oef2Hdr *wA8;
} V6DebugState;

extern int g_OpEffectPacketCursor;
extern OvlR6Obj *g_OpusPools[];
extern V6DebugState g_OpDebugControls;
#endif

extern u16 g_OpEffectRunBeforeTime;
extern u16 g_OpEffectRunAfterTime;
extern u8 g_OpCameraMatrix[];
extern u8 g_OpScreenMatrix[];
extern HandlePool g_OpusHandlePool;
extern s8 g_OpDebugMode;

void DebugPrintf(char *fmt, ...);
void MsCopyCameraMatrix(void *a);
void MsCopyScreenMatrix(void *a);
int opd_heap_seg_size_sum(u8 *p);
void op_heap_display_set_heap(void *a, int b);
void opu_main_host(int a, int b);
void opu_test_data_read(int a);
void opp_main(unsigned short a);
void op_vram_clear(int a, int b);
void op_oef2_set2(Oef2Hdr *a);
void func_002EA328(int a) __attribute__((noreturn));
void *memset(void *dst, int val, int size);
void opd_heap_display_set(int a);
void opd_heap_display_set_par(int a, int b, int c);

#endif
