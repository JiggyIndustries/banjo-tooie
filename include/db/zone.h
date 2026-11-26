#ifndef __DB_ZONE_H__
#define __DB_ZONE_H__

#include "common.h"
#include "core2/1EC8070.h"

typedef struct {
    /* 0x00 */ s16 min[3];
    /* 0x06 */ s16 max[3];
    /* 0x0C */ u8 inside;
} DbZoneBox;

typedef struct DbZone {
    /* 0x00 */ u8 count;
    /* 0x02 */ DbZoneBox boxes[1];
} DbZone;

s32 _dbzone_entrypoint_0(DbZone*, u8*, s32);
void _dbzone_entrypoint_1(DbZone*, f32[3], f32, f32[3]);
s32 _dbzone_entrypoint_2(DbZone*, f32[3], s32);
s32 _dbzone_entrypoint_3(DbZone*, f32[3]);
s32 _dbzone_entrypoint_4(DbZone*, f32[3], u8*);

#endif
