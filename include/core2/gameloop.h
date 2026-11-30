#ifndef __CORE2_GAMELOOP_H__
#define __CORE2_GAMELOOP_H__
#include "common.h"
#include "core2/actor_array.h"
#include "core2/demo.h"
#include "core2/map/gsworld.h"
#include "core2/inventory.h"
#include "core2/sfx/source.h"
#include "core1/vimgr.h"
#include "core2/gc/dialog.h"
#include "core2/map/cutscene_triggers.h"
#include "core2/vtx/gclights.h"
#include "core2/view.h"
#include "core2/time.h"
#include "core2/viewport.h"
#include "core2/frame/framesetup.h"
#include "core2/character.h"
#include "core2/musicplayer.h"
#include "core2/1E8DC70.h"
#include "gc/game.h"

struct viewport_s;

GraphicsBuffers* graphics_getGraphicsBuffer(void);
void game_drawScene(s32, s32);
void game_setMode(s32, s32);
void game_changeMap(s32);
void game_draw(s32);
void map_travelToTarget(s32, s32, s32);
void func_800A794C(s32, s32, s32);
void transitionToMap(s32, s32, s32);
void map_setTarget(s32, s32);
void func_800A7A18(s32, s32);
void func_800A7A5C(void);
void game_setNextMap(s32, s32);
void map_setTransition(s32);
void game_setMapTransitionWithStyle(s32, s32);
void map_activateTransition(u32);
void game_free(void);
void game_init(s32);
void func_800A7D30(void);
s32 game_update(void);
void func_800A7FB4(s32,s32);
void game_defrag(void);
void game_skipFrameSubmit(void);
s16 game_is_frozen(void);
s16 getGameMode(void);
int func_800A819C(void);
int func_800A81C4(void);
void func_800A8230(void);
void func_800A8240(void);
s16 func_800A824C(void);
f32 func_800A8258(void);
int game_isMapChangeRequested(void);
void game_updateCrashCombo(void);
void func_800A861C(void);
void func_800A8670(void);
void func_800A8710(void);
s32 func_800A87FC(s32);
View *func_800A88C4(s32, View *);
View *func_800A8948(s32);
View *func_800A8984(s32);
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
#endif // __CORE2_GAMELOOP_H__
