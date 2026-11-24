#ifndef __CORE2_1E64F00_H__
#define __CORE2_1E64F00_H__

#include "common.h"
#include "ba/anim.h"
#include "ba/key.h"
#include "core1/heap.h"
#include "core2/1E875C0.h"
#include "core2/1EAAD80.h"
#include "core2/1EAF950.h"
#include "core2/1EDFED0.h"
#include "freelist.h"
#include "memory.h"
#include "vector.h"
#include "core2/1EB9940.h"

typedef struct {
    /* 0x00 */ void (*matrices)(BoneTransformList*, s32);
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 unk8;
    /* 0x0A */ s16 animcache_index[3];
    /* 0x10 */ f32 timer;
    /* 0x14 */ f32 duration;
    /* 0x18 */ s16 index;
    /* 0x1A */ u8 unk1A;
    /* 0x1B */ u8 reset;
    /* 0x1C */ u8 triple_buffer;
    /* 0x1D */ u8 unk1D;
    /* 0x1E */ u8 unk1E;
} Animation;

void func_8008B610(void);
void func_8008B64C(void);
void func_8008B6E0(void);
void func_8008B768(void);
void func_8008B850(void);
s16 func_8008B8E0(void);
s32 func_8008B90C(s16);
void func_8008B954(s16);
s32 func_8008B9C4(s16, BoneTransformList**);
void func_8008BA5C(void);
void func_8008BBF0(Animation*, s32);
void func_8008BC2C(Animation*);
void func_8008BC4C(Animation*);
s32 func_8008BC6C(Animation*, s32);
s32 func_8008BC94(Animation*);
s32 func_8008BCB4(Animation*);
BoneTransformList* func_8008BCEC(Animation*, s32);
BoneTransformList* func_8008BD1C(Animation*);
BoneTransformList* func_8008BD3C(Animation*);
BoneTransformList* func_8008BD74(Animation*);
void func_8008BD94(Animation*);
void func_8008BEB4(Animation*);
void func_8008C038(Animation*);
void func_8008C0AC(Animation*);
s32 func_8008C0B8(void);
s32 func_8008C0C0(Animation*);
f32 func_8008C0C8(Animation*);
f32 func_8008C0D0(Animation*);
void func_8008C0D8(Animation*);
void func_8008C124(Animation*, s32);
void func_8008C1B8(Animation*, s32);
void func_8008C1C0(Animation*, f32);
void func_8008C1CC(Animation*, s32);
void func_8008C1D4(Animation*, void (*)(BoneTransformList*, s32));
void func_8008C1DC(Animation*, s32);
void func_8008C1E4(Animation*, f32);
void func_8008C1F0(Animation*, s32);
void func_8008C200(s16, void*, Animation*);
void func_8008C238(s16, void*, Animation*);
void func_8008C270(Animation*);
BoneTransformList* func_8008C27C(Animation*);

#endif
