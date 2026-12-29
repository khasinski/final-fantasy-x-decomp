#ifndef FFX_V6_RUNTIME_H
#define FFX_V6_RUNTIME_H

#include "ffx/oef2.h"
#include "ffx/op_runtime.h"
#include "ffx/types.h"

#include "shared/particle/particle_resource_bindings.h"

typedef OpRuntimeState V6MirrorState;

extern u8 *g_OpEffectPacketCursor;
extern OpusPool *g_OpusPools[];
extern OpDebugControls g_OpDebugControls;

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
