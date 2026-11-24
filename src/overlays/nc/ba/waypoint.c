#include "nc/ba/waypoint.h"

s32 ncbawaypoint_entrypoint_0() 
{
    return 0x84;
}

void ncbawaypoint_entrypoint_1(PlayerState* self)
{
    self->waypoint->unk0 = 0;
}

s32 ncbawaypoint_entrypoint_2(PlayerState* self, f32* position, f32* normal, f32 arg3)
{
    NcBaWaypointEntry* entry;

    if (self->waypoint->unk0 >= 4) {
        return FALSE;
    }
    entry = &self->waypoint->entries[self->waypoint->unk0];
    ml_vec3f_copy(entry->position, position);
    ml_vec3f_copy(entry->normal, normal);
    entry->unk18 = arg3;
    self->waypoint->unk0++;
    return TRUE;
}

f32 ncbawaypoint_entrypoint_3(PlayerState* self, f32* arg1, f32* arg2)
{
    NcBaWaypointEntry* end;
    NcBaWaypointEntry* entry;
    NcBaWaypointEntry* prev;
    NcBaWaypointEntry tmp;
    f32 d1;
    f32 d2;
    f32 total;

    total = 0.0f;
    if (self->waypoint->unk0 != 0) {
        end = &self->waypoint->entries[self->waypoint->unk0];
        for (entry = self->waypoint->entries; entry < end; entry++) {
            entry->dist = ml_vec3f_distance(entry->position, arg1);
        }
        for (entry = &self->waypoint->entries[1]; entry < end; entry++) {
            prev = entry - 1;
            aligned4_memcpy(&tmp, entry, sizeof(NcBaWaypointEntry));
            while (prev >= self->waypoint->entries && tmp.dist < prev->dist) {
                aligned4_memcpy(prev + 1, prev, sizeof(NcBaWaypointEntry));
                prev--;
            }
            aligned4_memcpy(prev + 1, &tmp, sizeof(NcBaWaypointEntry));
        }
        for (entry = self->waypoint->entries; entry < end; entry++) {
            d1 = ml_vec3f_dot_product(arg2, entry->normal) - entry->unk18;
            d2 = ml_vec3f_dot_product(arg1, entry->normal) - entry->unk18;
            if ((d2 <= 0.0f && d1 <= 0.0f) || (0.0f <= d2 && 0.0f <= d1)) {
                continue;
            }
            total += ml_vec3f_distance(arg1, entry->position);
            ml_vec3f_copy(arg1, entry->position);
        }
    }
    return total;
}
