#include "common.h"

/* Scene-node forwarding methods, compiled with -O0. */
void EgoNdPart_set_delay(void *);
void EgoNdPart_set_active(void *);
void EgoNdPart_start_color_fade(void *);
void EgoNdPart_stub(void *);

void EgoNdPart_set_delay_thunk(void *arg)
{
    EgoNdPart_set_delay(arg);
}

void EgoNdPart_set_active_thunk(void *arg)
{
    EgoNdPart_set_active(arg);
}

void EgoNdPart_start_color_fade_thunk(void *arg)
{
    EgoNdPart_start_color_fade(arg);
}

void EgoNdPart_stub_thunk(void *arg)
{
    EgoNdPart_stub(arg);
}
