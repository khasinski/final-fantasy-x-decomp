#ifndef FFX_CHR_SHADE_H
#define FFX_CHR_SHADE_H

struct Chr;

/* The EE ABI allocates integer and float arguments independently.
 * Keep the same source order as the transition routines in ch_110158.c. */
void Ch_SetShadeCol(struct Chr *chr, float x, float y, float z, int frames);
void Ch_SetTransparent(struct Chr *chr, float value, int frames);

#endif
