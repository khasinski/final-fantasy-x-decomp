#include "common.h"

extern void doom_fade_close_stub(void);

int doom_fade_end(void)
{
    doom_fade_close_stub();
    return 1;
}
