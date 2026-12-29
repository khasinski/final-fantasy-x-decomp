#ifndef FFX_P6_MESSAGES_H
#define FFX_P6_MESSAGES_H

/* Synchronous setup calls reuse a single scratch array. The second message
 * starts one EE quadword in, then a longer message reuses the whole array. */
enum { P6_SECOND = 4 };
typedef void *EgoMessages5[P6_SECOND + 5];
typedef void *EgoMessages6[P6_SECOND + 6];

#endif
