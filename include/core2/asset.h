#ifndef __CORE2_ASSET_H__
#define __CORE2_ASSET_H__

#include <common.h>
#include "ba/activeplayer.h"

#include "core2/inventory.h"
#include "core1/init.h"
#include "core2/1E7E9A0.h"
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/key.h"
#include "core1/trig.h"
#include "core1/handle.h"
#include "core2/spline.h"
#include "core2/assetcache.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/anim/animtexturecache.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/actorlist.h"
#include "freelist.h"
#include "memory.h"
#include "vector.h"
#include "AssetStructs.h"
#include "gl/spline/cs.h"
#include "gl/spline/node.h"
#include "seq/define.h"
#include "core2/spline_pathfollow.h"




typedef struct {
    u32 unk0_5 : 27; // <<  5
    u32 unk0_1 : 4;  // <<  1
    u32 unk0_0 : 1;  // <<  0
    ModelBin* unk4;
    u32 id : 14;       // << 18
    u32 unk8_17 : 1;   // << 17
    u32 unk8_16 : 1;   // << 16
    u32 unk8_12 : 4;   // << 12
    u32 unk8_8 : 4;    // <<  8
    u32 unk8_0 : 8;    // <<  0
} unkD_8012B800;

extern unkD_8012B800 D_8012B800[136];
extern s16 D_8012BE62;

s32 func_800D6060(s32);
void func_800D61B4(unkD_8012B800*);
s32 asset_findIndex(s32);
void func_800D62E4(s32);
s32 func_800D6378(unkD_8012B800*);
s32 func_800D6408(unkD_8012B800*);
s32 func_800D6550(unkD_8012B800*);
void func_800D66AC(void);
//Load Asset
void *asset_load(s32 a0);
ModelBin *func_800D6B0C(s32);
s32 func_800D6C34(s32);
void func_800D6C64(void);
s32 func_800D6CEC(s32);
void func_800D6D68(void);
void func_800D6E54(s32);
void func_800D7050(s32, s32);
void func_800D70D0(s32);
s32 func_800D70F8(s32, s32);
void func_800D7184(s32, s32);
void func_800D71F4(s32);
s32 func_800D721C(s32, s32);
u8 func_800D731C(s32);
s32 func_800D738C(s32);
s32 func_800D73CC(s32);

#endif
