#include "db/zone.h"

int func_8080010C_dbzone(DbZoneBox *zone, s16 *point);

s32 dbzone_entrypoint_0(DbZone* zone, u8* ids, s32 count)
{
    DbZoneBox* boxes;

    boxes = zone->boxes;
    while (count != 0) {
        if (boxes[*ids].inside) {
            return TRUE;
        }
        count--;
        ids++;
    }
    return FALSE;
}

// Point-in-box test: box is {min x, y, z, max x, y, z}.
int func_8080010C_dbzone(DbZoneBox *zone, s16 *point)
{
    DbZoneBox *box;

    box = zone;
    return point[0] >= box->min[0] && point[0] <= box->max[0] && point[1] >= box->min[1] &&
           point[1] <= box->max[1] && point[2] >= box->min[2] && point[2] <= box->max[2];
}

void dbzone_entrypoint_1(DbZone* zone, f32 pos[3], f32 scale, f32 origin[3])
{
    DbZoneBox* box;
    DbZoneBox* end;
    s32 i;
    s32 pad;
    s16 p[3];

    scale = 1.0f / scale;
    for (i = 0; i < 3; i++) {
        p[i] = (pos[i] - origin[i]) * scale;
    }
    end = zone->count + zone->boxes;
    for (box = zone->boxes; box < end; box++) {
        box->inside = func_8080010C_dbzone(box, p);
    }
}

s32 dbzone_entrypoint_2(DbZone* zone, f32 pos[3], s32 index)
{
    DbZoneBox* box;
    s16 p[3];

    ml_vec3f_to_vec3s(p, pos);
    box = &zone->boxes[index];
    return func_8080010C_dbzone(box, p);
}

s32 dbzone_entrypoint_3(DbZone* zone, f32 pos[3])
{
    DbZoneBox* box;
    DbZoneBox* end;
    DbZoneBox* boxes;
    s16 p[3];

    end = zone->count + zone->boxes;
    ml_vec3f_to_vec3s(p, pos);
    for (box = boxes = zone->boxes; box < end; box++) {
        if (func_8080010C_dbzone(box, p)) {
            return box - boxes;
        }
    }
    return -1;
}

s32 dbzone_entrypoint_4(DbZone* zone, f32 pos[3], u8* ids)
{
    DbZoneBox* box;
    DbZoneBox* end;
    s32 n;
    s16 p[3];
    DbZoneBox* boxes;

    n = 0;
    end = zone->count + zone->boxes;
    ml_vec3f_to_vec3s(p, pos);
    for (box = boxes = zone->boxes; box < end; box++) {
        if (func_8080010C_dbzone(box, p)) {
            ids[n++] = box - boxes;
        }
    }
    return n;
}
