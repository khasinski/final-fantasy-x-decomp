#include "mesh_draw.h"

void opus_screen_dome_draw(ScriptThread *th, ScriptSub *sub);

s16 *opus_cmd_screen_dome(ScriptThread *th, s16 *pc)
{
    ScriptSub *sub = th->sub;

    switch ((s16)th->flags & 0xF000) {
    case 0:
        sub->data.draw.flags = 0;
        pc += 1;
        break;
    case 0x1000:
        opus_screen_dome_draw(th, sub);
        pc += 1;
        break;
    }
    return pc;
}
