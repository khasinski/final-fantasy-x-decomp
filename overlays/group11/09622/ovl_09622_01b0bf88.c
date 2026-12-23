#include "ffx/oef2.h"
#include "p6_fade_model.h"
#include "p6_messages.h"
#include "p6_pair.h"

extern void *g_SgPacketPtr;
extern void *D_01B004D8;
extern u8 D_01B00960[];
extern u8 D_01B00998[];

extern void power_wave_chr_glow_task(EgoFadeTask *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void EgoChrOvr_init(void *);
extern void EgoChrOvr_build_mdc(void *);

#define SHARED_FN power_wave_chr_glow_start
#define SHARED_S1 power_wave_chr_glow_task
#define SHARED_S2 EgoTask_init
#define SHARED_S3 EgoTaskTag_push_back
#define SHARED_S4 EgoChrOvr_init
#define SHARED_S5 EgoChrOvr_build_mdc
#include "ovl_resident.h"
#include "shared/func_01B0BF88_09622.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
