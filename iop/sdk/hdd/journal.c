/* HDD.IRX - the journal: headers are written to the log area before they are written in place. */
#include "hdd.h"

#define APA_JOURNAL_MAGIC 0x4150414c /* "LAPA" */
#define APA_SECTOR_LOG_DATA 10

typedef struct {
    u32 magic;
    int num;
    u32 sectors[126];
} apa_journal_t;

static apa_journal_t journalBuf;

int apaJournalFlush(int device)
{
    if (apaFlushCache(device) || fioSectorIo(device, &journalBuf, APA_SECTOR_LOG, 1, 1) || apaFlushCache(device))
        return -EIO;
    return 0;
}

int apaJournalReset(int device)
{
    memset(&journalBuf, 0, sizeof(journalBuf));
    journalBuf.magic = APA_JOURNAL_MAGIC;
    return apaJournalFlush(device);
}

int apaJournalWrite(apa_cache_t *clink)
{
    clink->header->checksum = apaCheckSum(clink->header);
    if (fioSectorIo(clink->device, clink->header, journalBuf.num * 2 + APA_SECTOR_LOG_DATA, 2, 1))
        return -EIO;
    journalBuf.sectors[journalBuf.num++] = clink->sector;
    return 0;
}

int apaJournalRestore(int device)
{
    apa_cache_t *clink;
    int i;

    printf("hdd: checking log...\n");
    if (fioSectorIo(device, &journalBuf, APA_SECTOR_LOG, 1, 0) || journalBuf.magic != APA_JOURNAL_MAGIC)
        return apaJournalReset(device);
    if (journalBuf.num == 0)
        return 0;
    clink = apaCacheAlloc();
    for (i = 0; i < journalBuf.num; i++) {
        if (fioSectorIo(device, clink->header, (i << 1) + APA_SECTOR_LOG_DATA, 2, 0))
            break;
        if (fioSectorIo(device, clink->header, journalBuf.sectors[i], 2, 1))
            break;
    }
    apaCacheFree(clink);
    return apaJournalReset(device);
}
