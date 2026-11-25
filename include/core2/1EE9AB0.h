#ifndef __CORE2_1EE9AB0_H__
#define __CORE2_1EE9AB0_H__

#include <ultra64.h>
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/key.h"
#include "memory.h"
#include "nc/ba/1p.h"
#include "vector.h"
#include "core1/1E2B200.h"
#include "core1/heap.h"
#include "core2/1E6B900.h"
#include "core2/1E7BFA0.h"
#include "core2/1E7E9A0.h"
#include "core2/1EA3AA0.h"
#include "core2/1EAAD80.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECB9F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDFED0.h"
#include "core2/1EE92B0.h"
#include "core2/1EEBA50.h"
#include "freelist.h"

void func_801101C0(void);
// func_80110280
PlayerState* func_80110424(s32, s32);
void func_801104F4(PlayerState*);
// func_80110528
// func_80110588
s32 func_801106A0(PlayerState*);
s32 func_801106A8(PlayerState*, s32);
void func_80110720(PlayerState*, s32);
void func_80110728(PlayerState*, s32);
void func_80110730(PlayerState *, s32);
// func_80110730
void func_80110770(PlayerState*, f32[3]);
void func_80110790(PlayerState*, f32[3]);
void func_801107B0(PlayerState*, f32[3]);
// func_801107D0
void func_801107F0(PlayerState*, f32[3]);
void func_80110818(PlayerState*, Vec3f*);
s32 func_80110840(PlayerState*);
void func_80110848(PlayerState*, f32[3], f32[3]);
// func_80110888
// func_80110890
u8 *func_80110898(PlayerState*);
void func_801108A0(PlayerState*);
void func_80110928(PlayerState*);
void func_80110970(PlayerState*, f32);
void func_80110A24(PlayerState*, f32[3], f32[3]);
void func_80110A68(PlayerState*, f32[3], f32[3]);
// func_80110A9C
void func_80110B68(PlayerState*, s32);
void func_80110BF0(PlayerState *self);
void func_80110C2C(PlayerState *self);
// func_80110C88
void func_80110CC0(PlayerState*, f32, f32, f32, f32);
void func_80110D08();
void func_80110D28(PlayerState*, s32);
void func_80110D58(PlayerState*,f32);
void func_80110D80();
void func_80110DA0(PlayerState*);
void func_80110DC0(PlayerState*);
void func_80110DE0(PlayerState*);
// func_80110E00
s32 func_80110EFC();  
s32 func_80110F44(PlayerState*);
PlayerState* func_80110FCC(PlayerState*, s32);
void func_80111018(PlayerState*, PlayerState*);
// func_8011106C
void func_80111094(PlayerState*, f32[3]);
void func_801110C4(PlayerState*, f32[3]);
s32 func_801110EC(PlayerState*, f32[3], f32);
// func_8011113C
// func_80111144
// func_8011114C
// func_80111154
// func_80111198
// func_801111D0
f32 func_801112B0(PlayerState*);
void func_80111310(PlayerState*);
s32 func_80111340() ;
// func_80111348
// func_801113B8
void func_80111410(PlayerState*, f32[3], f32[3], f32);
void func_80111590(PlayerState*, f32, f32, f32, f32);
// func_801115C8
// func_80111680
// func_80111A38
// func_80111A98
// func_80111ABC
void func_80111AE0(PlayerState*, f32[3]);
void func_80111B8C(PlayerState*, f32, f32);
// func_80111C04
s32 func_80111CC8(PlayerState*, f32[3]);
// func_80111DB0
// func_80111E88
void func_80111F70(PlayerState*, f32[3], f32[3], f32*, f32*);
s32 func_80111FD4(PlayerState*, f32[3]);
void func_801120CC(PlayerState*, f32, f32, f32);

#endif // __CORE2_1EE9AB0_H__
