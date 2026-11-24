#include "db/id.h"

s32 dbid_entrypoint_0(DbId* db, s32 id)
{
    DbIdEntry* entry;
    s32 i;
    s32 runs;
    s32 j;

    entry = db->entries;
    for (i = 0; i < db->count; i++) {
        if (id == entry->id) {
            runs = 0;
            for (j = 1; j < entry->count; j++) {
                if (entry->values[j] != entry->values[j - 1] + 1) {
                    runs++;
                }
            }
            return runs + 1;
        }
        entry = (DbIdEntry*)&entry->values[entry->count];
    }
    return 0;
}

s32 dbid_entrypoint_1(DbId* db)
{
    DbIdEntry* entry;
    s32 total;
    s32 i;

    total = 0;
    entry = db->entries;
    for (i = 0; i < db->count; i++) {
        total += entry->count;
        entry = (DbIdEntry*)&entry->values[entry->count];
    }
    return total;
}

DbIdEntry* dbid_entrypoint_2(DbId* db, s32 id)
{
    DbIdEntry* entry;
    s32 i;

    entry = db->entries;
    for (i = 0; i < db->count; i++) {
        if (id == entry->id) {
            return entry;
        }
        entry = (DbIdEntry*)&entry->values[entry->count];
    }
    return NULL;
}

s32 dbid_entrypoint_3(DbId* db, s32 id, u16* value)
{
    DbIdEntry* entry;
    s32 i;

    entry = dbid_entrypoint_2(db, id);
    if (entry != NULL) {
        for (i = 0; i < entry->count; i++) {
            if (entry->values[i] == *value) {
                return TRUE;
            }
        }
    }
    return FALSE;
}
