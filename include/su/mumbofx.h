#ifndef __SU_MUMBO_FX_H__
#define __SU_MUMBO_FX_H__

#include "common.h"

typedef struct {
    /* 0x00 */ f32 angle;
    /* 0x04 */ f32 height;
    /* 0x08 */ f32 rise_speed;
    /* 0x0C */ f32 spin_speed;
    /* 0x10 */ f32 pos[3];
    /* 0x1C */ f32 scale;
    /* 0x20 */ f32 phase;
    /* 0x24 */ f32 period;
    /* 0x28 */ f32 fade;
} MumboSpark;

typedef struct {
    /* 0x00 */ s32 sprite;
    /* 0x04 */ f32 intensity;
    /* 0x08 */ f32 fade_total;
    /* 0x0C */ f32 scale;
    /* 0x10 */ f32 time_left;
    /* 0x14 */ f32 duration;
    /* 0x18 */ f32 spawn_timer;
    /* 0x1C */ f32 position[3];
    /* 0x28 */ f32 center[3];
    /* 0x34 */ f32 near_sq;
    /* 0x38 */ f32 far_sq;
    /* 0x3C */ s32 light_color[3];
    /* 0x48 */ s32 tint_color[3];
    /* 0x54 */ s32 tint_strength;
    /* 0x58 */ s16 count;
    /* 0x5A */ s16 spawned;
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ s16 light_id;
    /* 0x60 */ u32 mode : 7;
    /* 0x60 */ u32 dirty : 1;
    /* 0x61 */ u8 drawn;
    /* 0x62 */ u8 music_mode;
    /* 0x63 */ u8 distance_fade;
    /* 0x64 */ MumboSpark sparks[1];
} MumboFx;

void _sumumbofx_entrypoint_0(Actor*, u32, s32, s16);
void _sumumbofx_entrypoint_1(Actor*, u32);
void _sumumbofx_entrypoint_2(MumboFx *);
void _sumumbofx_entrypoint_3(MumboFx *, f32);
void _sumumbofx_entrypoint_4(MumboFx *);
s32 _sumumbofx_entrypoint_5(MumboFx *, f32);
void _sumumbofx_entrypoint_6(MumboFx *, f32, f32, s32, s32, f32[3], f32[3], f32[3]);
void _sumumbofx_entrypoint_7(MumboFx *, f32, s32, s32, f32[3], f32[3], f32[3]);
void _sumumbofx_entrypoint_8(MumboFx *, GraphicsBuffers*);
void _sumumbofx_entrypoint_9(MumboFx *, GraphicsBuffers*);
s32 _sumumbofx_entrypoint_10(MumboFx *);
void _sumumbofx_entrypoint_11(MumboFx *, f32[3]);
void _sumumbofx_entrypoint_12(MumboFx *, f32[3], f32*, s32[3]);
void _sumumbofx_entrypoint_14(MumboFx *);
void _sumumbofx_entrypoint_15(MumboFx *, f32);
void _sumumbofx_entrypoint_16(MumboFx *, f32);
void _sumumbofx_entrypoint_17(MumboFx *, f32);
void _sumumbofx_entrypoint_18(MumboFx *, f32);
void _sumumbofx_entrypoint_19(MumboFx *, u32);
void _sumumbofx_entrypoint_20(MumboFx *, f32);
f32 _sumumbofx_entrypoint_21(MumboFx *);
f32 _sumumbofx_entrypoint_22(MumboFx *);
void _sumumbofx_entrypoint_23(MumboFx *, f32);
void _sumumbofx_entrypoint_24(MumboFx *, f32);
void _sumumbofx_entrypoint_25(MumboFx *, s32, s32[3]);
f32 _sumumbofx_entrypoint_26(MumboFx *);
s32 _sumumbofx_entrypoint_27(MumboFx *);

#endif
