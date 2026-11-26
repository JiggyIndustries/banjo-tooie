#ifndef __CORE2_1EDAEA0_H__
#define __CORE2_1EDAEA0_H__

#include "common.h"
#include "core2/1EDA900.h"
#include "core2/1EDCA30.h"

struct RouteSlot;

struct RouteSlot *func_801015B0(void);
void func_801015BC(void);
BAD_RETURN(s32) func_801015D0(Actor*);
BAD_RETURN(s32) func_801017D0(Actor*);
struct ModelBin *func_80101808(Actor *, BAD_RETURN(s32) (*)(Actor *));
void func_80101870(Actor* arg0, GraphicsBuffers *arg1);
void func_801018A4(Actor *, GraphicsBuffers *);
f32* func_801018D8(Actor*);
f32* func_80101918(f32);
void func_80101934(Actor*);
void func_80101970(Actor*);
#endif
