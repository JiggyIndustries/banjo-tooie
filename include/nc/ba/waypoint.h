#ifndef __NC_BA_WAYPOINT_H__
#define __NC_BA_WAYPOINT_H__

#include "ba/playerstate.h"
#include "nc/dyncam.h"
#include "memory.h"
#include "core2/1EC8070.h"

typedef struct nc_ba_waypoint_entry_s {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 normal[3];
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 dist;
} NcBaWaypointEntry;

typedef struct nc_ba_waypoint_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ NcBaWaypointEntry entries[4];
} NcBaWaypoint;

void _ncbawaypoint_entrypoint_1(DynCam *);
s32 _ncbawaypoint_entrypoint_2(DynCam*, f32[3], f32[3], f32);
f32 _ncbawaypoint_entrypoint_3(DynCam*, f32[3], f32[3]);

#endif
