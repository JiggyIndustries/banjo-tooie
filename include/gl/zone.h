#ifndef __GL_ZONE_H__
#define __GL_ZONE_H__

#include "common.h"
#include "core1/heap.h"
#include "db/zone.h"

void _glzone_entrypoint_1(void *);
void glzone_entrypoint_2(u8*);
void _glzone_entrypoint_2(u8*);
void _glzone_entrypoint_3(u8*, s32);
s32 _glzone_entrypoint_4(u8*, s32);
s32 _glzone_entrypoint_5(DbZone *, f32[3], s32);

#endif
