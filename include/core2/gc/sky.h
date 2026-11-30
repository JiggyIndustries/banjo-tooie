#ifndef __CORE2_GC_SKY_H__
#define __CORE2_GC_SKY_H__

#include "common.h"
#include "core2/time.h"
#include "core2/vec3farray.h"
#include "core2/model/modelRender.h"
#include "core2/viewport.h"
#include "core2/map/gsworld.h"
#include "core2/worldeffect.h"
#include "gc/skyDll.h"
#include "gl/id.h"

struct GlIdMake;

void func_800BFCD0(s32, s32);
void func_800BFD00(void);
void func_800BFD6C(GraphicsBuffers*, s32);
void func_800BFF28(void);
void func_800BFF4C(void);
void func_800BFF70(void);
struct GlIdMake *func_800BFFA0(s32);
s32 func_800BFFB4(s32, s32, f32*);
void func_800BFFF4(void);
void func_800C0064(s32);

#endif
