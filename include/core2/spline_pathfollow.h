#ifndef __CORE2_SPLINE_PATHFOLLOW_H__
#define __CORE2_SPLINE_PATHFOLLOW_H__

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

struct GlSplines;
struct Unk800C7A68;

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
