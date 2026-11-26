#ifndef __SU_SPLINE_H__
#define __SU_SPLINE_H__

#include "common.h"

typedef struct {
    /* 0x00 */ f32 vecs[4][3];
    /* 0x30 */ f32 scalars[3];
    /* 0x3C */ f32 position[3];
    /* 0x48 */ f32 last_position[3];
    /* 0x54 */ f32 speed_scale;
    /* 0x58 */ f32 progress;
    /* 0x5C */ f32 last_progress;
    /* 0x60 */ f32 speed;
    /* 0x64 */ f32 step;
    /* 0x68 */ s16 vec_offsets[4];
    /* 0x70 */ s16 scalar_offsets[4];
    /* 0x78 */ s16 count;
    /* 0x7A */ s16 index;
    /* 0x7C */ s16 current;
    /* 0x7E */ u8 key_bits[9];
    /* 0x87 */ u8 angle_bits[1];
    /* 0x88 */ u8 vec_count;
    /* 0x89 */ u8 scalar_count;
    /* 0x8A */ u8 flags;
    /* 0x8B */ u8 at_key;
} SplineMem;

void _suspline_entrypoint_0(SplineMem *, s32, s32);
s32 _suspline_entrypoint_1(SplineMem *);
void _suspline_entrypoint_3(SplineMem *, s32, f32 *);
void _suspline_entrypoint_5(SplineMem *, f32 *);
s32 _suspline_entrypoint_7(SplineMem *);
void _suspline_entrypoint_13(SplineMem *);
void _suspline_entrypoint_14(SplineMem *);
void _suspline_entrypoint_15(SplineMem *, f32);
void _suspline_entrypoint_16(SplineMem *);
void _suspline_entrypoint_17(SplineMem *);
s32 _suspline_entrypoint_18(unsigned int, s32, s32);
void _suspline_entrypoint_19(SplineMem *, s32, s32, s32, s32, s32);

#endif
