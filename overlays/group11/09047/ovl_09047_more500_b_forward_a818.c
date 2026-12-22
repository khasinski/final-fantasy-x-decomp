#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoNdPart_set_delay(void *);
void EgoNdPart_set_active(void *);
void EgoNdPart_start_color_fade(void *);
void func_01B0ACB0(void *);

void func_01B0A818(void *arg)
{
    EgoNdPart_set_delay(arg);
}

void func_01B0A850(void *arg)
{
    EgoNdPart_set_active(arg);
}

void func_01B0A888(void *arg)
{
    EgoNdPart_start_color_fade(arg);
}

void func_01B0A8C0(void *arg)
{
    func_01B0ACB0(arg);
}
