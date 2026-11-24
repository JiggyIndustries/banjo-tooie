#include "gl/zone.h"

u8* glzone_entrypoint_0(DbZone* db)
{
    u8* zone;

    zone = heap_alloc(db->count + 1);
    zone[0] = db->count;
    glzone_entrypoint_2(zone);
    return zone;
}

void glzone_entrypoint_1(void* arg0) 
{
    heap_free(arg0);
}

void glzone_entrypoint_2(u8* zone)
{
    u8* end;

    end = zone[0] + zone + 1;
    for (zone++; zone < end; zone++) {
        *zone = FALSE;
    }
}

void glzone_entrypoint_3(u8* zone, s32 id)
{
    zone[id] = TRUE;
}

s32 glzone_entrypoint_4(u8* zone, s32 id)
{
    return zone[id];
}

s32 glzone_entrypoint_5(DbZone* db, f32 pos[3], s32 id)
{
    if (id != 0 && _dbzone_entrypoint_2(db, pos, id - 1)) {
        return id;
    }
    return _dbzone_entrypoint_3(db, pos) + 1;
}

s32 glzone_entrypoint_6(u8* zone, u8* ids, s32 count)
{
    s32 i;

    for (i = 0; i < count; i++) {
        if (zone[ids[i] + 1]) {
            return TRUE;
        }
    }
    return FALSE;
}
