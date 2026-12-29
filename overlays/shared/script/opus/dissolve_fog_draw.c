#define P1_MD_7938_FUNC opus_md_draw_tri_dissolve_fog
#define P1_MD_7938_VTX_SHIFT 5
#define P1_MD_7938_TAG0 0x903DC00000008001UL
#define P1_MD_7938_TAG1 0x9035C00000008001UL
#define P1_MD_7938_HAS_FOG
#define P1_MD_7938_TAIL "addi $14, $14, 1\n\tb 5b\n\tnop\n\t"
#include "shared/draw/model_dissolve_draw.inc.c"
