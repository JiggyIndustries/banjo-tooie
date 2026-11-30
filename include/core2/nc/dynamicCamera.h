#ifndef __CORE2_NC_DYNAMICCAMERA_H__
#define __CORE2_NC_DYNAMICCAMERA_H__

#include <ultra64.h>
#include "ba/playerstate.h"
#include "nc/dyncam.h"
#include "ba/anim.h"
#include "ba/key.h"
#include "memory.h"
#include "nc/ba/1p.h"
#include "vector.h"
#include "core1/trig.h"
#include "core1/heap.h"
#include "ba/model.h"
#include "ba/stepfx.h"
#include "core2/1E7E9A0.h"
#include "core2/view.h"
#include "core2/inventory.h"
#include "core2/time.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"
#include "core2/character.h"
#include "core2/actorlist.h"
#include "core2/nc/camera_nodemanager.h"
#include "core2/nc/camlookat.h"
#include "freelist.h"

// Camera component 13 (size 0x8C, see func_80111340).
typedef struct DynCamSpring {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ u8 pad1C[0x8];
    /* 0x24 */ f32 vel[3];
    /* 0x30 */ f32 stiffness;
    /* 0x34 */ f32 damping;
    /* 0x38 */ f32 last_target[3];
    /* 0x44 */ f32 unk44[3];
    /* 0x50 */ f32 unk50[3];
    /* 0x5C */ f32 unk5C[3];
    /* 0x68 */ f32 unk68[3];
    /* 0x74 */ f32 unk74;
    /* 0x78 */ f32 unk78;
    /* 0x7C */ f32 unk7C;
    /* 0x80 */ f32 unk80;
    /* 0x84 */ f32 unk84;
    /* 0x88 */ f32 unk88;
} DynCamSpring;

void func_801101C0(void);
// func_80110280
DynCam* func_80110424(Unk8010FB34 *, s32);
void func_801104F4(DynCam*);
void func_80110588(DynCam *);
// func_80110528
// func_80110588
s32 func_801106A0(DynCam*);
void func_801106A8(DynCam*, s32);
void func_80110720(DynCam*, s32);
void func_80110728(DynCam*, s32);
void func_80110730(DynCam *, s32);
// func_80110730
void func_80110770(DynCam*, f32[3]);
void func_80110790(DynCam*, f32[3]);
void func_801107B0(DynCam*, f32[3]);
// func_801107D0
void func_801107F0(DynCam*, f32[3]);
void func_80110818(DynCam*, f32[3]);
s32 func_80110840(DynCam*);
void func_80110848(DynCam*, f32[3], f32[3]);
// func_80110888
// func_80110890
Unk8010FB34 *func_80110898(DynCam*);
void func_801108A0(DynCam*);
void func_80110928(DynCam*);
void func_80110970(DynCam*, f32);
void func_80110A24(DynCam*, f32[3], f32[3]);
void func_80110A68(DynCam*, f32[3], f32[3]);
// func_80110A9C
void func_80110B68(DynCam*, s32);
void func_80110BF0(DynCam *self);
void func_80110C2C(DynCam *self);
// func_80110C88
void func_80110CC0(DynCam*, f32, f32, f32, f32);
void func_80110D08(DynCam *, s32);
void func_80110D28(DynCam*, s32);
void func_80110D58(DynCam*,f32);
void func_80110D80(DynCam *, s32);
void func_80110DA0(DynCam*);
void func_80110DC0(DynCam*);
void func_80110DE0(DynCam*);
// func_80110E00
s32 func_80110EFC(DynCam *, s32);
void func_80110F44(DynCam*);
DynCam* func_80110FCC(DynCam*, Unk8010FB34 *);
void func_80111018(DynCam*, DynCam*);
// func_8011106C
void func_80111094(DynCam*, f32[3]);
void func_801110C4(DynCam*, f32[3]);
s32 func_801110EC(DynCam*, f32[3], f32);
// func_8011113C
// func_80111144
// func_8011114C
// func_80111154
// func_80111198
// func_801111D0
f32 func_801112B0(DynCam*);
void func_80111310(DynCam*);
s32 func_80111340(void) ;
// func_80111348
// func_801113B8
void func_80111410(DynCam*, f32[3], f32[3], f32);
void func_80111590(DynCam*, f32, f32, f32, f32);
// func_801115C8
// func_80111680
// func_80111A38
// func_80111A98
// func_80111ABC
void func_80111AE0(DynCam*, f32[3]);
void func_80111B8C(DynCam*, f32, f32);
// func_80111C04
s32 func_80111CC8(DynCam*, f32[3]);
// func_80111DB0
// func_80111E88
void func_80111F70(DynCam*, f32[3], f32[3], f32*, f32*);
s32 func_80111FD4(DynCam*, f32[3]);
void func_801120CC(DynCam*, f32, f32, f32);

#endif // __CORE2_NC_DYNAMICCAMERA_H__
