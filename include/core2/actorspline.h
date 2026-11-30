#ifndef __CORE2_ACTORSPLINE_H__
#define __CORE2_ACTORSPLINE_H__

#include "common.h"
#include "freelist.h"
#include "memory.h"
#include "vector.h"
#include "core2/asset.h"
#include "core2/inflate.h"
#include "core2/actor_array.h"
#include "core2/actormodel.h"
#include "core2/actorcollision.h"
#include "core2/actormove.h"
#include "gl/id.h"
#include "core2/mesheffect.h"

// The state of an actor that follows a spline.
typedef struct Unk80105494 {
    /* 0x00 */ u32 script_id : 8;
    /* 0x00 */ u32 script_pos : 13;
    /* 0x00 */ s32 path_index : 10;
    /* 0x00 */ u32 unk0_0 : 1;
    /* 0x04 */ f32 script_time;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 path_t;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 speed;
    /* 0x18 */ u32 unk18_31 : 1;
    /* 0x18 */ u32 unk18_30 : 1;
    /* 0x18 */ u32 pad18_0 : 30;
    /* 0x1C */ f32 anim_duration;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ u32 anim_id : 15;
    /* 0x24 */ u32 pad24_16 : 1;
    /* 0x24 */ u32 unk24_15 : 1;
    /* 0x24 */ u32 unk24_14 : 1;
    /* 0x24 */ u32 unk24_13 : 1;
    /* 0x24 */ u32 unk24_9 : 4;
    /* 0x24 */ u32 unk24_6 : 3;
    /* 0x24 */ u32 unk24_5 : 1;
    /* 0x24 */ u32 pad24_0 : 5;
    /* 0x28 */ u32 unk28_29 : 3;
    /* 0x28 */ u32 unk28_28 : 1;
    /* 0x28 */ u32 follow_mode : 2;
    /* 0x28 */ u32 unk28_18 : 8;
    /* 0x28 */ u32 pad28_16 : 2;
    /* 0x28 */ u32 unk28_7 : 9;
    /* 0x28 */ u32 unk28_6 : 1;
    /* 0x28 */ u32 unk28_0 : 6;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 seg_speed_start;
    /* 0x34 */ f32 seg_speed_end;
    /* 0x38 */ f32 seg_t_start;
    /* 0x3C */ f32 seg_t_end;
    /* 0x40 */ u32 seg_yaw_end : 9;
    /* 0x40 */ u32 seg_yaw_start : 9;
    /* 0x40 */ u32 seg_pitch_start : 9;
    /* 0x40 */ u32 pad40_0 : 5;
    /* 0x44 */ u32 unk44_31 : 1;
    /* 0x44 */ u32 seg_flags : 2;
    /* 0x44 */ u32 seg_pitch_end : 9;
    /* 0x44 */ u32 pad44_0 : 20;
} Unk80105494;

void func_80105410(void);
void func_80105438(void);
void func_8010545C(void);
Unk80105494 *func_80105494(Actor*);
s32 func_801054D4(Actor*);
Unk80105494* func_8010556C(Actor*);
void func_80105634(Actor*);
s32 func_8010568C(Actor*, s32);
void func_801056EC(Actor*, f32);
void func_8010573C(Actor*, f32);
void func_80105834(Actor*);
void func_80105854(Actor*);
void func_8010588C(Actor *);
void func_801058C4(Actor*, s32, f32, u32);
s32 func_80105998(Actor*, f32); 
s32 func_80105A5C(Actor*);
void func_80105A9C(Actor*, f32);
void func_80105BAC(Actor*);
f32 func_80105AE8(Actor*);
void func_80105BE0(Actor *, s32);

#endif
