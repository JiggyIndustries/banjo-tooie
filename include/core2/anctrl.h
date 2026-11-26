#ifndef __CORE2_ANCTRL_H__
#define __CORE2_ANCTRL_H__

#include <ultra64.h>

#include "ba/assets.h"

struct BoneTransformList;

typedef struct {
    /* 0x00 */ void (*matrices)(struct BoneTransformList *, s32);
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

typedef struct anctrl_s {
    /* 0x00 */ f32 timer;
    /* 0x04 */ f32 subrange_start;
    /* 0x08 */ f32 subrange_end;
    /* 0x0C */ f32 duration;
    /* 0x10 */ f32 transition_duration;
    /* 0x14 */ f32 start;
    /* 0x18 */ s16 index;
    /* 0x1A */ u32 playback_type : 8;
    /* 0x1B */ u32 direction : 1;
    /* 0x1B */ u32 smooth : 1;
    /* 0x1B */ u32 default_start : 1;
    /* 0x1B */ u32 timing_mode : 2;
    /* 0x1B */ u32 unk1B_2 : 1;
    /* 0x1B */ u32 unk1B_1 : 1;
    /* 0x1B */ u32 unk1B_0 : 1;
    /* 0x1C */ Animation animation;
} AnimCtrl;

void anctrl_setIndex(AnimCtrl *, AssetId);
void anctrl_reset(AnimCtrl *);
void anctrl_setSmoothTransition(AnimCtrl *, s32);
void anctrl_setDuration(AnimCtrl *, f32);
void anctrl_setSubrange(AnimCtrl *, f32, f32);
void anctrl_setPlaybackType(AnimCtrl *, s32);
Animation *func_8008AEDC(AnimCtrl *);
void func_8008B10C(AnimCtrl *, f32);
int anctrl_isAt(AnimCtrl *, f32);
void anctrl_setStart(AnimCtrl *, f32);
f32 anctrl_getAnimTimer(AnimCtrl *);
void anctrl_start(AnimCtrl *);
s32 anctrl_getPlaybackType(AnimCtrl*);
s32 anctrl_isStopped(AnimCtrl *);
AssetId anctrl_getIndex(AnimCtrl *);

AnimCtrl *func_8008AD80(s32);
void func_8008ADBC(AnimCtrl *);
//Update Anim
void func_8008ADE4(AnimCtrl*);
AnimCtrl *func_8008AEB4(AnimCtrl *);
void func_8008AEE4(AnimCtrl *, void (*)(struct BoneTransformList *, s32));
void func_8008AF04(AnimCtrl *, s32);
void func_8008B1C8(AnimCtrl *, f32);
void func_8008B188(AnimCtrl *, s32);
s32 func_8008B28C(AnimCtrl *);
void func_8008B2E8(AnimCtrl *, s32);
void func_8008B304(AnimCtrl*);
void func_8008B4A8(AnimCtrl *, s32);
struct BoneTransformList *func_8008B4D4(AnimCtrl *);
s32 func_8008B4F4(void);
void func_8008B518(AnimCtrl *, s32);
void func_8008B5E8(AnimCtrl *);

#endif
