    int i;
    int res;
    TtEnt *entry;
    TtSlot *slot;

    if (ring->active == 0) {
        return 0;
    }
    slot = ring->slot;
    entry = ring->entries;
    for (i = 0; i < ring->count; i++, slot++, entry++) {
        /* No run callback means an indefinite entry stays active. */
        res = 777;
        if (slot->enabled != 0) {
            if (ring->frame < entry->start) {
                continue;
            }
            if (ring->frame == entry->start) {
                if (entry->on_start != 0) {
                    entry->on_start(entry->arg);
                }
            }
            if (entry->on_run != 0) {
                res = entry->on_run(entry->arg);
            }
            if (entry->len != -1) {
                if (ring->frame == entry->start + entry->len - 1) {
                    if (!TtFinish(ring, entry, slot)) {
                        return 0;
                    }
                }
            } else if (res == 0) {
                if (!TtFinish(ring, entry, slot)) {
                    return 0;
                }
            }
        }
    }
    if (Sg_GetCurExecFrames() == 0) {
        return 1;
    }
    ring->frame = ring->frame + 1;
    return 1;
