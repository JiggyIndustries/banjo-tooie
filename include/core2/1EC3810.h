#ifndef __CORE2_1EC3810_H__
#define __CORE2_1EC3810_H__

#include "common.h"
#include "core2/1EBAA10.h"
#include "core2/1ECE0B0.h"
#include "core2/1EAD060.h"
#include "maps.h"
#include "core1/1E32FE0.h"
#include "core2/1E80A70.h"
#include "core2/1E8BFE0.h"
#include "core2/1E99980.h"
#include "core2/1EAF950.h"
#include "core2/1EB52C0.h"
#include "core2/1EC2350.h"
#include "core2/1EC4CC0.h"
#include "core2/1EC8070.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDFED0.h"
#include "core2/1EABAC0.h"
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
