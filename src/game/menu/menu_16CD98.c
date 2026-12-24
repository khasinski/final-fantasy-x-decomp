/* tu_111 0x16cd98-0x16dc58: low; unk_16CD98 (config/tu_map.tsv) */
/* Getters of the help menu (to_1691C8.c), which calls them through its table of condition functions to test values
 * and fill in texts. Each one tells whether a character has learned one fixed command; the ids here are, with gaps,
 * from 0x3000 to 0x3077. */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/tex_anim.h"

/* One function for every command from 0x3000 to 0x3077: has the character learned it? */

int KernelSaveCommand_3000(int chr) {
    return MsGetSaveCommand(chr, 0x3000);
}

int KernelSaveCommand_3001(int chr) {
    return MsGetSaveCommand(chr, 0x3001);
}

int KernelSaveCommand_3002(int chr) {
    return MsGetSaveCommand(chr, 0x3002);
}

int KernelSaveCommand_3003(int chr) {
    return MsGetSaveCommand(chr, 0x3003);
}

int KernelSaveCommand_3004(int chr) {
    return MsGetSaveCommand(chr, 0x3004);
}

int KernelSaveCommand_3005(int chr) {
    return MsGetSaveCommand(chr, 0x3005);
}

int KernelSaveCommand_3006(int chr) {
    return MsGetSaveCommand(chr, 0x3006);
}

int KernelSaveCommand_3007(int chr) {
    return MsGetSaveCommand(chr, 0x3007);
}

int KernelSaveCommand_3008(int chr) {
    return MsGetSaveCommand(chr, 0x3008);
}

int KernelSaveCommand_3009(int chr) {
    return MsGetSaveCommand(chr, 0x3009);
}

int KernelSaveCommand_300a(int chr) {
    return MsGetSaveCommand(chr, 0x300A);
}

int KernelSaveCommand_300b(int chr) {
    return MsGetSaveCommand(chr, 0x300B);
}

int KernelSaveCommand_300c(int chr) {
    return MsGetSaveCommand(chr, 0x300C);
}

int KernelSaveCommand_300d(int chr) {
    return MsGetSaveCommand(chr, 0x300D);
}

int KernelSaveCommand_300e(int chr) {
    return MsGetSaveCommand(chr, 0x300E);
}

int KernelSaveCommand_300f(int chr) {
    return MsGetSaveCommand(chr, 0x300F);
}

int KernelSaveCommand_3010(int chr) {
    return MsGetSaveCommand(chr, 0x3010);
}

int KernelSaveCommand_3011(int chr) {
    return MsGetSaveCommand(chr, 0x3011);
}

int KernelSaveCommand_3012(int chr) {
    return MsGetSaveCommand(chr, 0x3012);
}

int KernelSaveCommand_3013(int chr) {
    return MsGetSaveCommand(chr, 0x3013);
}

int KernelSaveCommand_3014(int chr) {
    return MsGetSaveCommand(chr, 0x3014);
}

int KernelSaveCommand_3015(int chr) {
    return MsGetSaveCommand(chr, 0x3015);
}

int KernelSaveCommand_3016(int chr) {
    return MsGetSaveCommand(chr, 0x3016);
}

int KernelSaveCommand_3017(int chr) {
    return MsGetSaveCommand(chr, 0x3017);
}

int KernelSaveCommand_3018(int chr) {
    return MsGetSaveCommand(chr, 0x3018);
}

int KernelSaveCommand_3019(int chr) {
    return MsGetSaveCommand(chr, 0x3019);
}

int KernelSaveCommand_301a(int chr) {
    return MsGetSaveCommand(chr, 0x301A);
}

int KernelSaveCommand_301b(int chr) {
    return MsGetSaveCommand(chr, 0x301B);
}

int KernelSaveCommand_301c(int chr) {
    return MsGetSaveCommand(chr, 0x301C);
}

int KernelSaveCommand_301d(int chr) {
    return MsGetSaveCommand(chr, 0x301D);
}

int KernelSaveCommand_301e(int chr) {
    return MsGetSaveCommand(chr, 0x301E);
}

int KernelSaveCommand_301f(int chr) {
    return MsGetSaveCommand(chr, 0x301F);
}

int KernelSaveCommand_3020(int chr) {
    return MsGetSaveCommand(chr, 0x3020);
}

int KernelSaveCommand_3021(int chr) {
    return MsGetSaveCommand(chr, 0x3021);
}

int KernelSaveCommand_3022(int chr) {
    return MsGetSaveCommand(chr, 0x3022);
}

int KernelSaveCommand_3023(int chr) {
    return MsGetSaveCommand(chr, 0x3023);
}

int KernelSaveCommand_3024(int chr) {
    return MsGetSaveCommand(chr, 0x3024);
}

int KernelSaveCommand_3025(int chr) {
    return MsGetSaveCommand(chr, 0x3025);
}

int KernelSaveCommand_3026(int chr) {
    return MsGetSaveCommand(chr, 0x3026);
}

int KernelSaveCommand_3027(int chr) {
    return MsGetSaveCommand(chr, 0x3027);
}

int KernelSaveCommand_3028(int chr) {
    return MsGetSaveCommand(chr, 0x3028);
}

int KernelSaveCommand_3029(int chr) {
    return MsGetSaveCommand(chr, 0x3029);
}

int KernelSaveCommand_302b(int chr) {
    return MsGetSaveCommand(chr, 0x302B);
}

int KernelSaveCommand_302c(int chr) {
    return MsGetSaveCommand(chr, 0x302C);
}

int KernelSaveCommand_302d(int chr) {
    return MsGetSaveCommand(chr, 0x302D);
}

int KernelSaveCommand_302e(int chr) {
    return MsGetSaveCommand(chr, 0x302E);
}

int KernelSaveCommand_302f(int chr) {
    return MsGetSaveCommand(chr, 0x302F);
}

int KernelSaveCommand_3030(int chr) {
    return MsGetSaveCommand(chr, 0x3030);
}

int KernelSaveCommand_3031(int chr) {
    return MsGetSaveCommand(chr, 0x3031);
}

int KernelSaveCommand_3032(int chr) {
    return MsGetSaveCommand(chr, 0x3032);
}

int KernelSaveCommand_3033(int chr) {
    return MsGetSaveCommand(chr, 0x3033);
}

int KernelSaveCommand_3034(int chr) {
    return MsGetSaveCommand(chr, 0x3034);
}

int KernelSaveCommand_3035(int chr) {
    return MsGetSaveCommand(chr, 0x3035);
}

int KernelSaveCommand_3036(int chr) {
    return MsGetSaveCommand(chr, 0x3036);
}

int KernelSaveCommand_3037(int chr) {
    return MsGetSaveCommand(chr, 0x3037);
}

int KernelSaveCommand_3038(int chr) {
    return MsGetSaveCommand(chr, 0x3038);
}

int KernelSaveCommand_3039(int chr) {
    return MsGetSaveCommand(chr, 0x3039);
}

int KernelSaveCommand_303a(int chr) {
    return MsGetSaveCommand(chr, 0x303A);
}

int KernelSaveCommand_303b(int chr) {
    return MsGetSaveCommand(chr, 0x303B);
}

int KernelSaveCommand_303c(int chr) {
    return MsGetSaveCommand(chr, 0x303C);
}

int KernelSaveCommand_303d(int chr) {
    return MsGetSaveCommand(chr, 0x303D);
}

int KernelSaveCommand_303e(int chr) {
    return MsGetSaveCommand(chr, 0x303E);
}

int KernelSaveCommand_303f(int chr) {
    return MsGetSaveCommand(chr, 0x303F);
}

int KernelSaveCommand_3040(int chr) {
    return MsGetSaveCommand(chr, 0x3040);
}

int KernelSaveCommand_3041(int chr) {
    return MsGetSaveCommand(chr, 0x3041);
}

int KernelSaveCommand_3042(int chr) {
    return MsGetSaveCommand(chr, 0x3042);
}

int KernelSaveCommand_3043(int chr) {
    return MsGetSaveCommand(chr, 0x3043);
}

int KernelSaveCommand_3044(int chr) {
    return MsGetSaveCommand(chr, 0x3044);
}

int KernelSaveCommand_3045(int chr) {
    return MsGetSaveCommand(chr, 0x3045);
}

int KernelSaveCommand_3046(int chr) {
    return MsGetSaveCommand(chr, 0x3046);
}

int KernelSaveCommand_3047(int chr) {
    return MsGetSaveCommand(chr, 0x3047);
}

int KernelSaveCommand_3048(int chr) {
    return MsGetSaveCommand(chr, 0x3048);
}

int KernelSaveCommand_3049(int chr) {
    return MsGetSaveCommand(chr, 0x3049);
}

int KernelSaveCommand_304a(int chr) {
    return MsGetSaveCommand(chr, 0x304A);
}

int KernelSaveCommand_304b(int chr) {
    return MsGetSaveCommand(chr, 0x304B);
}

int KernelSaveCommand_304c(int chr) {
    return MsGetSaveCommand(chr, 0x304C);
}

int KernelSaveCommand_304d(int chr) {
    return MsGetSaveCommand(chr, 0x304D);
}

int KernelSaveCommand_304e(int chr) {
    return MsGetSaveCommand(chr, 0x304E);
}

int KernelSaveCommand_304f(int chr) {
    return MsGetSaveCommand(chr, 0x304F);
}

int KernelSaveCommand_3050(int chr) {
    return MsGetSaveCommand(chr, 0x3050);
}

int KernelSaveCommand_3051(int chr) {
    return MsGetSaveCommand(chr, 0x3051);
}

int KernelSaveCommand_3052(int chr) {
    return MsGetSaveCommand(chr, 0x3052);
}

int KernelSaveCommand_3053(int chr) {
    return MsGetSaveCommand(chr, 0x3053);
}

int KernelSaveCommand_3054(int chr) {
    return MsGetSaveCommand(chr, 0x3054);
}

int KernelSaveCommand_3055(int chr) {
    return MsGetSaveCommand(chr, 0x3055);
}

int KernelSaveCommand_3056(int chr) {
    return MsGetSaveCommand(chr, 0x3056);
}

int KernelSaveCommand_3058(int chr) {
    return MsGetSaveCommand(chr, 0x3058);
}

int KernelSaveCommand_3059(int chr) {
    return MsGetSaveCommand(chr, 0x3059);
}

int KernelSaveCommand_305a(int chr) {
    return MsGetSaveCommand(chr, 0x305A);
}

int KernelSaveCommand_305b(int chr) {
    return MsGetSaveCommand(chr, 0x305B);
}

int KernelSaveCommand_305c(int chr) {
    return MsGetSaveCommand(chr, 0x305C);
}

int KernelSaveCommand_305d(int chr) {
    return MsGetSaveCommand(chr, 0x305D);
}

int KernelSaveCommand_305e(int chr) {
    return MsGetSaveCommand(chr, 0x305E);
}

int KernelSaveCommand_305f(int chr) {
    return MsGetSaveCommand(chr, 0x305F);
}

int KernelSaveCommand_3060(int chr) {
    return MsGetSaveCommand(chr, 0x3060);
}

int KernelSaveCommand_3061(int chr) {
    return MsGetSaveCommand(chr, 0x3061);
}

int KernelSaveCommand_3062(int chr) {
    return MsGetSaveCommand(chr, 0x3062);
}

int KernelSaveCommand_3063(int chr) {
    return MsGetSaveCommand(chr, 0x3063);
}

int KernelSaveCommand_3064(int chr) {
    return MsGetSaveCommand(chr, 0x3064);
}

int KernelSaveCommand_3065(int chr) {
    return MsGetSaveCommand(chr, 0x3065);
}

int KernelSaveCommand_3066(int chr) {
    return MsGetSaveCommand(chr, 0x3066);
}

int KernelSaveCommand_3067(int chr) {
    return MsGetSaveCommand(chr, 0x3067);
}

int KernelSaveCommand_3068(int chr) {
    return MsGetSaveCommand(chr, 0x3068);
}

int KernelSaveCommand_3069(int chr) {
    return MsGetSaveCommand(chr, 0x3069);
}

int KernelSaveCommand_306a(int chr) {
    return MsGetSaveCommand(chr, 0x306A);
}

int KernelSaveCommand_306b(int chr) {
    return MsGetSaveCommand(chr, 0x306B);
}

int KernelSaveCommand_306c(int chr) {
    return MsGetSaveCommand(chr, 0x306C);
}

int KernelSaveCommand_306d(int chr) {
    return MsGetSaveCommand(chr, 0x306D);
}

int KernelSaveCommand_306e(int chr) {
    return MsGetSaveCommand(chr, 0x306E);
}

int KernelSaveCommand_306f(int chr) {
    return MsGetSaveCommand(chr, 0x306F);
}

int KernelSaveCommand_3070(int chr) {
    return MsGetSaveCommand(chr, 0x3070);
}

int KernelSaveCommand_3071(int chr) {
    return MsGetSaveCommand(chr, 0x3071);
}

int KernelSaveCommand_3072(int chr) {
    return MsGetSaveCommand(chr, 0x3072);
}

int KernelSaveCommand_3073(int chr) {
    return MsGetSaveCommand(chr, 0x3073);
}

int KernelSaveCommand_3074(int chr) {
    return MsGetSaveCommand(chr, 0x3074);
}

int KernelSaveCommand_3075(int chr) {
    return MsGetSaveCommand(chr, 0x3075);
}

int KernelSaveCommand_3076(int chr) {
    return MsGetSaveCommand(chr, 0x3076);
}

int KernelSaveCommand_3077(int chr) {
    return MsGetSaveCommand(chr, 0x3077);
}
