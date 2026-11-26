#ifndef __ID_BOUNCE_H__
#define __ID_BOUNCE_H__

#include "common.h"

struct GlIdMake;

typedef struct {
    /* 0x00 */ u8 mode;
    /* 0x01 */ u8 pad1[0x3];
    /* 0x04 */ f32 player_pos[3];
    /* 0x10 */ u8 pad10[0xC];
    /* 0x1C */ f32 dt;
    /* 0x20 */ f32 sag;
    /* 0x24 */ f32 *vel_buf;
    /* 0x28 */ f32 *vel_cur;
    /* 0x2C */ f32 *vel_end;
    /* 0x30 */ f32 strength;
    /* 0x34 */ f32 inner_radius;
    /* 0x38 */ f32 outer_radius;
    /* 0x3C */ f32 falloff_scale;
    /* 0x40 */ f32 spring;
    /* 0x44 */ f32 damping;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ f32 inv_scale;
    /* 0x54 */ f32 origin[3];
} IdBounceData;

void _idbounce_entrypoint_3(IdBounceData *);
void _idbounce_entrypoint_4(IdBounceData *, s32, struct GlIdMake *, s32, s32);
void _idbounce_entrypoint_5(IdBounceData *, struct GlIdMake *, s32);
void _idbounce_entrypoint_6(void);
void _idbounce_entrypoint_7(void);

#endif
