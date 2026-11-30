#ifndef __GC_CUBE_DLL_H__
#define __GC_CUBE_DLL_H__

#include "common.h"
#include "core1/heap.h"
#include "core2/gccube.h"
#include "core2/map/mapModel.h"
#include "core2/collision/dispatch.h"
#include "core2/gc/bound.h"
#include "core2/cubecollision.h"
#include "core2/hudtimer.h"
#include "core2/cubeprop.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"

#include "gc/collectDLL.h"
#include "gc/mapDll.h"
#include "gs/maker.h"
#include "gs/propsDll.h"

typedef struct Cube {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
} Cube;

typedef struct {
    /* 0x0 */ u8 pad0[0x4];
    /* 0x4 */ s16 position[3];
    /* 0xA */ u8 padA[0x2];
} CubeDllUnk;

typedef struct CubeDll {
    /* 0x00 */ Cube* cubes;
    /* 0x04 */ s32 min[3];
    /* 0x10 */ s32 max[3];
    /* 0x1C */ s32 stride[2];
    /* 0x24 */ s32 cubeCnt;
    /* 0x28 */ s32 size[3];
    /* 0x34 */ Cube unk34;
    /* 0x3C */ s16 unk3C;
    /* 0x3E */ u8 unk3E;
    /* 0x3F */ u8 pad3F[0x1];
    /* 0x40 */ f32 unk40;
    /* 0x44 */ u8* unk44;
} CubeDll;

void _gccubeDll_entrypoint_0(CubeDll*);
void _gccubeDll_entrypoint_1(CubeDll*);
void _gccubeDll_entrypoint_2(CubeDll*);
void _gccubeDll_entrypoint_3(CubeDll*, File*);
void _gccubeDll_entrypoint_4(CubeDll*, File*);
void _gccubeDll_entrypoint_5(CubeDll*);
void _gccubeDll_entrypoint_6(CubeDll*);

#endif
