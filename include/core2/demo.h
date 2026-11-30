#ifndef __CORE2_DEMO_H__
#define __CORE2_DEMO_H__

#include "common.h"
#include "core2/health.h"
#include "core2/frame/jigsawbuffer.h"
#include "gc/goto.h"
#include "core2/gamestate.h"
#include "core1/init.h"
#include "core1/joy.h"
#include "core2/gameloop.h"
#include "core2/map/gsworld.h"
#include "gl/record.h"
#include "gs/attract.h"
#include "maps.h"

typedef enum {
	DEMO_1_JIGGYWIGGY = 1,
	DEMO_2_ATTRACT = 2
} DemoState;

void func_800A98E0(void);
void demo_enter(s16, u8);
void demo_begin(void);
void demo_update(void);
void demo_draw(Gfx**);
void demo_end(void);
void func_800A9B84(void);
void demo_setReturnMap(s32, s32);
void demo_playDemo(DemoState, MapId, s32);
void demo_leave(void);
s32 demo_isActive(void);
s32 demo_isActive2(void);
DemoState demo_getState(void);
void func_800A9CDC(void);
void func_800A9D00(void);
void func_800A9D08(void);

#endif
