#ifndef __CORE2_ACTORDRAW_H__
#define __CORE2_ACTORDRAW_H__

#include "common.h"
#include "core2/actorevent.h"
#include "core2/actormodel.h"

struct RouteSlot;

struct RouteSlot *func_801015B0(void);
void func_801015BC(void);
BAD_RETURN(s32) actor_predrawMethod(Actor*);
BAD_RETURN(s32) actor_sendPreDrawEvent(Actor*);
struct ModelBin *actor_drawWithPreDraw(Actor *, BAD_RETURN(s32) (*)(Actor *));
void actor_draw(Actor* arg0, GraphicsBuffers *arg1);
void actor_drawWithPreDrawEvent(Actor *, GraphicsBuffers *);
f32* func_801018D8(Actor*);
f32* func_80101918(f32);
void func_80101934(Actor*);
void func_80101970(Actor*);
#endif
