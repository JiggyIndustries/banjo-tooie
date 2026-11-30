#ifndef __CORE2_ACTORLAYER_H__
#define __CORE2_ACTORLAYER_H__

#include "common.h"
#include "core2/viewport.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/actor_array.h"
#include "core2/actormodel.h"
#include "core2/actorlist.h"
#include "su/baddiezone.h"

void func_8010A730(Actor *, GraphicsBuffers *);
void func_8010A73C(Actor*, GraphicsBuffers *);
void func_8010A764(Actor*, GraphicsBuffers*);
void actor_drawIfVisible(Actor*, GraphicsBuffers*);
void func_8010A800(Actor*, s32);
void func_8010A828(Actor*, u32);
u32 func_8010A848(Actor*);
void func_8010A85C(Actor*, s32);
void func_8010A874(GraphicsBuffers *);

#endif
