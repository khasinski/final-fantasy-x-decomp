/* MODLOAD - finds a file in the boot ROM through its ROMDIR table. */
typedef unsigned int u32;

typedef struct {
    u32 name[2];
    short name_end; /* last two characters of the 10-byte name */
    short ext_info_size;
    u32 size;
} romdir_entry_t;

/* Scans [start, end) for the directory (its first entry, "RESET", sizes the data before it) and returns the
 * address of the file called like *name, or 0. */
void *romdir_find(romdir_entry_t *start, romdir_entry_t *end, romdir_entry_t *name)
{
    romdir_entry_t *e;
    u32 offset;

    for (e = start, offset = 0; e < end; e++, offset += 16) {
        if (e->name[0] == 0x45534552 && e->name[1] == 0x54 && e->name_end == 0
            && ((e->size + 15) & ~15) == offset) {
            offset = 0;
            do {
                if (e->name[0] == name->name[0] && e->name[1] == name->name[1] && e->name_end == name->name_end)
                    return (char *)start + offset;
                offset += (e->size + 15) & ~15;
                e++;
            } while (e->name[0] != 0);
        }
    }
    return 0;
}
