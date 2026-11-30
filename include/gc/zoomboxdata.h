#ifndef __GC_ZOOMBOXDATA_H__
#define __GC_ZOOMBOXDATA_H__

#include "common.h"
#include "core2/sfx/source.h"
#include "core2/assetcache.h"
#include "core2/rand.h"
#include "core2/musicplayer.h"

typedef struct {
    /* 0x0 */ s16 id;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ f32 unk4;
} ZoomboxDataSound;

typedef struct {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ s8 unk2;
    /* 0x3 */ s8 unk3;
    /* 0x4 */ ZoomboxDataSound* sounds;
    /* 0x8 */ u8 soundCount;
} ZoomboxDataEntry;

void _gczoomboxdata_entrypoint_0(s32);
u16 _gczoomboxdata_entrypoint_1(s32);
s32 _gczoomboxdata_entrypoint_6(s32);
u16 gczoomboxdata_entrypoint_5(s32);

#endif
