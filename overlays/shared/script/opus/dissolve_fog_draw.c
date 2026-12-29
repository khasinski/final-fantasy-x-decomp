#define DISSOLVE_DRAW_FUNC opus_md_draw_tri_dissolve_fog
#define DISSOLVE_DRAW_VTX_SHIFT 5
#define DISSOLVE_DRAW_TAG0 0x903DC00000008001UL
#define DISSOLVE_DRAW_TAG1 0x9035C00000008001UL
#define DISSOLVE_DRAW_HAS_FOG
#define DISSOLVE_DRAW_TAIL "addi $14, $14, 1\n\tb 5b\n\tnop\n\t"
#include "shared/draw/model_dissolve_draw.inc.c"
