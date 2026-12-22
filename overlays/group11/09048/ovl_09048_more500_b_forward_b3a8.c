#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoNdPart_set_delay(void *);
void EgoNdPart_set_active(void *);
void EgoNdPart_start_color_fade(void *);
void func_01B0B840(void *);

void func_01B0B3A8(void *arg)
{
    EgoNdPart_set_delay(arg);
}

void func_01B0B3E0(void *arg)
{
    EgoNdPart_set_active(arg);
}

void func_01B0B418(void *arg)
{
    EgoNdPart_start_color_fade(arg);
}

void func_01B0B450(void *arg)
{
    func_01B0B840(arg);
}
