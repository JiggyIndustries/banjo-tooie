#ifndef __CORE2_CUBEPROP_H__
#define __CORE2_CUBEPROP_H__

#include "common.h"
#include "memory.h"
#include "core2/map/gsworld.h"
#include "core2/1E8D2C0.h"
#include "core2/gccube.h"
#include "core2/rand.h"
#include "core2/actor_cubepropsystem.h"
#include "gc/cubesearch.h"
#include "core2/spawnqueue.h"

struct Cube;
struct PropPropRecord;

void func_800E96E0(void);
void func_800E9708(void);
void func_800E9728(void);
void func_800E9774(void);
void func_800E97C0(void);
struct PropPropRecord *func_800E98C0(struct Cube *);
struct PropPropRecord* func_800E99E0(struct Cube *);
Prop* func_800E9A24(struct Cube *);
s32 func_800E9AC0(struct Cube *, Unk80132ED0_2*);
Prop* func_800E9BF4(struct Cube *, s32);
void func_800E9C44(struct Cube *);
void func_800E9CF4(struct Cube *);
Prop* func_800E9D68(struct Cube *);
Prop* func_800E9D90(struct Cube *);
s32 func_800E9DC4(struct Cube *);
s32 func_800E9DCC(struct Cube *);
s32 func_800E9DD4(struct Cube *);
void func_800E9DF8(void);
void func_800E9E4C(struct Cube *, s32*);
void*func_800E9E88(struct Cube *);
void *func_800E9EB4(struct Cube *);

#endif
