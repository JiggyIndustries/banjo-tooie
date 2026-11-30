#ifndef __CORE2_MAP_GSWORLD_H__
#define __CORE2_MAP_GSWORLD_H__

#include "common.h"
#include "core2/nc/camera_motor2.h"
#include "core2/character.h"
#include "core2/gamestate.h"
#include "maps.h"
#include "core1/handle.h"
#include "core2/gameloop.h"
#include "core2/model/modelbin.h"
#include "core2/gc/dialog.h"
#include "core2/asset.h"
#include "core2/anim/animtexturecache.h"
#include "core2/1EC2350.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/ml.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorlist.h"
#include "core2/huditem.h"
#include "co/themedll.h"
#include "gs/worldDll.h"

struct CollisionTri;
struct Cube;

typedef struct Unk800CD6B4 {
    /* 0x00 */ struct CollisionTri *(*unk0)(Unk80132ED0*, f32*, f32*, f32*, s32);
    /* 0x04 */ struct CollisionTri *(*unk4)(Unk80132ED0*, f32*, f32*, f32, f32 *, s32, s32);
    /* 0x08 */ struct CollisionTri *(*unk8)(Unk80132ED0*, f32*, f32, f32*, s32);
    /* 0x0C */ s32 (*unkC)(Unk80132ED0*, f32*, f32, f32*, s32);
} Unk800CD6B4;

void func_800E9F20(s32, s32);
MapId map_getCurrent(void);
s32 func_800EA068(s32);
s32 map_getCurrentExit(void);
s32 func_800EA09C(void);
void func_800EA0A8(void);
void func_800EA0CC(s32, s32, s32);
void func_800EA148(s32);
s32 func_800EA170(void);
void func_800EA334(s32);
s32 func_800EA340(void);
void gsworld_setEnableDraw(s32);
s32 gsworld_getEnableDraw(void);
u16 func_800EA364(void);
void func_800EA370(void);
void func_800EA390(void);
void func_800EA398(void);
void func_800EA3A0(void);
void func_800EA45C(void);
void func_800EA51C(void);
void func_800EA600(void (*)(Unk80132ED0*, Unk80132ED0*), Unk80132ED0*);
void func_800EA614(void);
struct CollisionTri *func_800EA628(struct Cube *, f32*, f32*, f32*, s32);
struct CollisionTri *func_800EAA2C(struct Cube *, f32*, f32*, f32, f32 *, s32, s32);
struct CollisionTri *func_800EADFC(struct Cube *, f32*, f32, f32*, s32);
int func_800EB15C(Unk80132ED0* arg0);
void marker_callCollisionFunc(Unk80132ED0*, Unk80132ED0*, s32);
void func_800EB2DC(Unk80132ED0*, Unk80132ED0*, s32);
s32 func_800EB350(Actor*, f32[3], f32[3]);
#endif
