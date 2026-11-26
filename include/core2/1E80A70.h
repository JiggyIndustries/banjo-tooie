#ifndef __CORE2_1E80A70_H__
#define __CORE2_1E80A70_H__
#include "common.h"
#include "core2/1ED8C80.h"
#include "core2/1E831D0.h"
#include "core2/1EC3810.h"
#include "core2/1EAAD80.h"
#include "core2/1E9A960.h"
#include "core1/1E2C940.h"
#include "core2/1E99980.h"
#include "core2/1EA0AA0.h"
#include "core2/1EA1DA0.h"
#include "core2/1EA3AA0.h"
#include "core2/1EB2840.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC1380.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED4E30.h"
#include "core2/1E8DC70.h"
#include "gc/game.h"

struct viewport_s;

GraphicsBuffers* graphics_getGraphicsBuffer(void);
void func_800A73F4(s32, s32);
void game_setMode(s32, s32);
void game_changeMap(s32);
void game_draw(s32);
void game_transitionToMapResettingLevel(s32, s32, s32);
void func_800A794C(s32, s32, s32);
void transitionToMap(s32, s32, s32);
void game_setNextMapResettingLevel(s32, s32);
void func_800A7A18(s32, s32);
void func_800A7A5C(void);
void game_setNextMap(s32, s32);
void game_setMapTransition(s32);
void game_setMapTransitionWithStyle(s32, s32);
void game_setMapChangeRequest(u32);
void game_free(void);
void game_init(s32);
void func_800A7D30(void);
s32 game_update(void);
void func_800A7FB4(s32,s32);
void func_800A7FD4(void);
void func_800A8168(void);
s16 func_800A8178(void);
s16 getGameMode(void);
int func_800A819C(void);
int func_800A81C4(void);
void func_800A8230(void);
void func_800A8240(void);
s16 func_800A824C(void);
f32 func_800A8258(void);
int func_800A8264(void);
void game_updateCrashCombo(void);
void func_800A861C(void);
void func_800A8670(void);
void func_800A8710(void);
s32 func_800A87FC(s32);
Unk800CA334 *func_800A88C4(s32, Unk800CA334 *);
Unk800CA334 *func_800A8948(s32);
Unk800CA334 *func_800A8984(s32);
struct viewport_s *func_800A89A0(s32);
void func_800A89BC(s32);
s32 func_800A89F8(void);
void func_800A8A04(s32, s32 *, s32 *, s32 *, s32 *);
void func_800A8A44(s32, s32*, s32*, s32*, s32*);
void func_800A8A88(s32, f32);
f32 func_800A8AD4(s32);
f32 func_800A8AF0(s32);
void func_800A8B24(Gfx**, s32);
void func_800A8BA8(Gfx**, s32);
s32 func_800A8BD4(Gfx**, s32, s32);
void func_800A8CCC(Gfx**, s32);
void func_800A8D00(s32, s32);
#endif // __CORE2_1E80A70_H__
