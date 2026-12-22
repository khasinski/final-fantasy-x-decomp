/* 09220 context callback wrapper (20 B). */

extern void effect_target_get_bone_pos(int, int, int, void *);

void ovl_09220_0da8(char *ctx)
{
    effect_target_get_bone_pos(-1, 52, 0, ctx + 0xD0);
}
