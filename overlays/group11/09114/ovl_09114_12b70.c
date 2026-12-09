#include "../../color_transition.h"

extern void fn_ovl_12b20(ColorTransitionMessage *);

void ovl_09114_12b70(ColorTransitionMessage *message)
{
    fn_ovl_12b20(message);
    message->transition->flags |= 1;
}
