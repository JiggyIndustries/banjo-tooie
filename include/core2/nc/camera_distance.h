#ifndef __CORE2_NC_CAMERA_DISTANCE_H__
#define __CORE2_NC_CAMERA_DISTANCE_H__

#include "common.h"
#include "core2/map/gsworld.h"
#include "ba/playerstate.h"

typedef struct {
    /* 0x00 */ s16 map;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4[9];
} Struct_1E7F220_0;

typedef struct {
    /* 0x00 */ s32 level;
    /* 0x04 */ Struct_1E7F220_0* unk4;
} Struct_1E7F220_1;

Struct_1E7F220_0* func_800A5930(s32);
void func_800A59B8(s32, s32*, s32*, s32*, s32*, s32*, s32*, s32*, s32*, s32*);
void func_800A5A4C(void);

#endif
