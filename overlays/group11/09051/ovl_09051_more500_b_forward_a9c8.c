#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoNdPart_set_delay(void *);
void EgoNdPart_set_active(void *);
void EgoNdPart_start_color_fade(void *);
void func_01B0AE60(void *);

void func_01B0A9C8(void *arg)
{
    EgoNdPart_set_delay(arg);
}

void func_01B0AA00(void *arg)
{
    EgoNdPart_set_active(arg);
}

void func_01B0AA38(void *arg)
{
    EgoNdPart_start_color_fade(arg);
}

void func_01B0AA70(void *arg)
{
    func_01B0AE60(arg);
}
