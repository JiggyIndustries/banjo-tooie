#ifndef __GC_SKY_DLL_H__
#define __GC_SKY_DLL_H__

#include "common.h"
#include "core2/1E8A670.h"
#include "core2/1E8BFE0.h"
#include "core2/1E995C0.h"
#include "core2/1EAED30.h"
#include "core2/1EAF950.h"
#include "core2/1EB57A0.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECB9F0.h"

#include "db/tex.h"
#include "gl/idmake.h"
#include "id/worldmake.h"

struct GlIdMake;
struct ModelBin;

typedef struct {
    /* 0x00 */ s16 assetId;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ s32 unkC;
} SkyLayer;

typedef struct {
    /* 0x00 */ s16 map;
    /* 0x04 */ SkyLayer layers[2];
} SkyInfo;

typedef struct {
    /* 0x000 */ UNKfunc_800DBEB0_ARG0* unk0[2];
    /* 0x008 */ struct GlIdMake *unk8[2];
    /* 0x010 */ struct ModelBin *unk10[2];
    /* 0x018 */ DbTexList* unk18[2];
    /* 0x020 */ void* unk20[2][2];
    /* 0x030 */ s32 unk30[0x3C];
    /* 0x120 */ f32 unk120[2];
    /* 0x128 */ f32 unk128[2];
    /* 0x130 */ f32 unk130;
    /* 0x134 */ f32 unk134;
    /* 0x138 */ s32 unk138[2];
} unkD_80128770;

void _gcskyDll_entrypoint_0(unkD_80128770*);
void _gcskyDll_entrypoint_1(unkD_80128770*);
void _gcskyDll_entrypoint_2(unkD_80128770*, MapId);
s32 _gcskyDll_entrypoint_3(void);

#endif
