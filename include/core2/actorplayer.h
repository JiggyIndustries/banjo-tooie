#ifndef __CORE2_ACTORPLAYER_H__
#define __CORE2_ACTORPLAYER_H__

#include "common.h"
#include "core2/gc/bound.h"
#include "core2/timescore.h"
#include "core2/viewport.h"
#include "core2/mlgeom.h"
#include "core2/mlangle.h"
#include "core2/actorrotation.h"
#include "core2/actorcollision.h"

s32 func_8010C500(Actor*);
s32 func_8010C550(Actor*, s32);
int func_8010C668(Actor*, f32*, f32, f32);
s32 func_8010C710(Actor*);
s32 func_8010C754(Actor *);
void func_8010C820(Actor*, s32, s32);
void func_8010C908(Actor*, f32*);
void func_8010C93C(Actor*, f32*, f32);
void func_8010C964(Actor*);
s32 func_8010C9B0(f32[3], s32);
s32 func_8010C9FC(f32 *, s32, s32, s32);
s32 func_8010CA74(f32*, s32);
s32 func_8010CAC0(f32*, s32);
s32 func_8010CB0C(f32[3], s32, s32, s32);
s32 func_8010CB84(f32*, s32);
s32 func_8010CC10(f32[3], f32);
void func_8010CCE0(void);
s32 func_8010CCEC(void);
f32 func_8010CD28(Actor *);
f32 func_8010CD50(Actor*, u32);
int func_8010CD88(Actor*, f32, f32);
void func_8010CE28(Actor*, f32*);
s32 func_8010CE70(Actor*, s32, s32);
void func_8010CEAC(Actor*);
s32 func_8010CEF8(Actor*, s32);
s32 func_8010CFBC(f32*, s32, s32);
void func_8010D09C(s32, f32*, f32);
void func_8010D1E8(void);
s32 func_8010D23C(void);
s32 func_8010D248(void);
void func_8010D254(f32*);
s32 func_8010D278(void);
s32 func_8010D284(void);
s32 func_8010D290(s32);
s32 func_8010D350(f32[3], f32[3], f32, s32);
s32 func_8010D490(f32*, f32*, f32, f32, s32);
s32 actor_sendGotoDone(Unk80132ED0 *, s32);
void func_8010D600(f32*);
void func_8010D640(f32[3]);
void func_8010D690(Actor*);
void func_8010D6E0(Actor*, f32*, f32, f32);

#endif
