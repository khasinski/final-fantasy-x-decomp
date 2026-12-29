#ifndef OVERLAYS_RANDOM_UNIT_H
#define OVERLAYS_RANDOM_UNIT_H

/* Random numbers from rand(), 15 bits: from 0 to 1, and from -1 to 1. */
#define RANDOM_UNIT() ((float)(rand() & 0x7FFF) / 32767.0f)
#define RANDOM_SIGNED() ((RANDOM_UNIT() - 0.5f) * 2.0f)

#endif
