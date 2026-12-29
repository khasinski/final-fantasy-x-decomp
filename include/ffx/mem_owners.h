#ifndef FFX_MEM_OWNERS_H
#define FFX_MEM_OWNERS_H

/* Every allocation names its programmer. The debug dump prints the labels
 * of g_SgMemOwnerNames (aka, ega, toni ...), and the same names give the
 * prefixes of their code: To_, Tk_, Ms_, Sg_, yi. */
enum {
    MEM_OWNER_AKA, MEM_OWNER_EGA, MEM_OWNER_TONI, MEM_OWNER_YONI, MEM_OWNER_KATA,
    MEM_OWNER_MASA, MEM_OWNER_SUGI, MEM_OWNER_NARI, MEM_OWNER_HASE, MEM_OWNER_THAS,
    MEM_OWNER_SASA, MEM_OWNER_YANA, MEM_OWNER_ISHI,
    MEM_OWNER_ANY /* any owner may free the block */
};
#define MEM_OWNER_KIND(owner) ((owner) + 1)

/* MemBlk.kind, 0, the end marker or the owner plus one */
enum { MEM_KIND_FREE = 0, MEM_KIND_ANY = MEM_OWNER_KIND(MEM_OWNER_ANY), MEM_KIND_END = 0xF };

/* MemBlk.sub_kind, set with Sg_MemSetType and only used by the Sugi blocks */
enum {
    MEM_SUGI_OTHER, MEM_SUGI_CHR_WORK, MEM_SUGI_CHR_FILE, MEM_SUGI_MOTION,
    MEM_SUGI_CACHED, /* a cached file that no character uses now */
    MEM_SUGI_CHR_EFFECT
};

#endif
