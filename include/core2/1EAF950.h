#ifndef __CORE2_1EAF950_H__
#define __CORE2_1EAF950_H__

#include <common.h>
#include "core2/1E691A0.h"

#include "core2/1EAAD80.h"
#include "core1/1E29B60.h"
#include "core2/1E7E9A0.h"
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/key.h"
#include "core1/1E2B200.h"
#include "core1/1E32FE0.h"
#include "core2/1EA1270.h"
#include "core2/1EAED30.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB52C0.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1EDFED0.h"
#include "freelist.h"
#include "memory.h"
#include "vector.h"
#include "AssetStructs.h"
#include "gl/spline/cs.h"
#include "gl/spline/node.h"
#include "seq/define.h"

struct GlSplines;
struct Unk800C7A68;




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
struct GlSplines *func_800D7400(void);
void func_800D740C(void);
void func_800D7418(void);
void func_800D743C(void);
struct Unk800C7A68 *func_800D7520(s32);
s32 func_800D75DC(s32, f32);
f32 func_800D7708(s32, f32, s32);
void func_800D7754(Actor*, s32);
void func_800D7900(Actor*);
void func_800D7908(Actor*, f32[3]);
void func_800D7948(Actor*, s32, s32, s32);
s32 func_800D7DE8(Actor*);
s32 func_800D7E38(Actor*, s32, s32, s32, s32, s32);
s32 func_800D8070(Actor*, s32, s32, s32);
s32 func_800D8588(Actor*, s32, s32, s32);
void func_800D8648(s32, f32*);
void func_800D8674(void);
void func_800D86F0(s32, f32, f32*);
void func_800D8744(void);
void func_800D87D4(Actor*, s32);
void func_800D8800(void);
void func_800D8808(s32);

#endif
