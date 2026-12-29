#ifndef FFX_OP_DEBUG_H
#define FFX_OP_DEBUG_H

/* The monster override only replaces resources from retail EE memory. */
#define OP_EE_RAM_SIZE 0x02000000U

/* Korean International sends effect diagnostics straight to the SDK.
 * These call sites use a void prototype even though scePrintf returns int.
 * The rest of the same executable still uses the game's DebugPrintf. */
#ifdef FFX_EFFECT_JP
void OpDebugPrintf(char *fmt, ...) __asm__("printf");
#elif defined(FFX_TARGET_JP)
/* The retail Japanese resident library omits the diagnostic calls.
 * The overlay library above still logs to newlib. */
#define OpDebugPrintf(args...) ((void)0)
#elif defined(FFX_TARGET_INTL)
void OpDebugPrintf(char *fmt, ...) __asm__("scePrintf");
#else
void DebugPrintf(char *fmt, ...);
#define OpDebugPrintf DebugPrintf
#endif

#endif
