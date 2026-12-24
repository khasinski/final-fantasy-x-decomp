/* tu_073 0x13ca30-0x13ca80: low; unk_13CA30 (config/tu_map.tsv) */
/* Returns the code offset of a numbered entry point of a script actor, read from the entry table in its script
 * binary. The signal code uses it to set the program counter when a signal starts or a level is reset. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"

int AtelGetEntryPoint(Actor *s, int i) {
    return ((int *)((char *)s->blob + s->hdr->entryPointsOffset))[i];
}

int AtelGetEntryPointFromID(int id, int i) {
    return AtelGetEntryPoint(AtelGetBasicWork(id), i);
}
