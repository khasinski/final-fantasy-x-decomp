#ifndef OVERLAYS_COLOR_MODULATE_H
#define OVERLAYS_COLOR_MODULATE_H

/* Scales a color or alpha value; full is the alpha that leaves it unchanged. */
static inline int modulate(int value, int alpha, int full)
{
    return value * alpha / full;
}

#endif
