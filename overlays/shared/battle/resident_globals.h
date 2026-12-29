#ifndef OVL_GLOBALS_H
#define OVL_GLOBALS_H

/* Frequently referenced resident globals shared across group11 overlay units.
 * Pure C types are used so this header can be included before common.h, and
 * declarations match oef_overlay.h / effect_scheduler.h without conflicting with
 * particle_resource_bindings.h (which declares g_PppCurrentHeapMgr separately). */
extern int g_RcefMainCaster;
extern float eff_sin_t[];
extern unsigned char g_pppWorldMatrix[];
extern unsigned char g_pppCameraMatrix[];
extern unsigned char g_pppWorldViewMatrix[];
extern unsigned char g_pppScreenMatrix[];
extern unsigned char g_pppWorldScreenMatrix[];
extern int g_pppUpdatePaused;

#endif /* OVL_GLOBALS_H */
