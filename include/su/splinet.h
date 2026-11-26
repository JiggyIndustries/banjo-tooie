#ifndef __SU_SPLINET__
#define __SU_SPLINET__
#include "common.h"

typedef struct {
    /* 0x00 */ f32 vecs[2][3];
    /* 0x18 */ f32 tangents[1][3];
    /* 0x24 */ f32 scalars[3];
    /* 0x30 */ s16 times_offset;
    /* 0x32 */ s16 flags_offset;
    /* 0x34 */ s16 speeds_offset;
    /* 0x36 */ s16 vec_offsets[4];
    /* 0x3E */ s16 scalar_offsets[3];
    /* 0x44 */ f32 cur_time;
    /* 0x48 */ f32 prev_time;
    /* 0x4C */ s16 index;
    /* 0x4E */ s16 count;
    /* 0x50 */ u8 bits[1];
    /* 0x51 */ u8 vec_count;
    /* 0x52 */ u8 scalar_count;
    /* 0x53 */ u8 at_key;
    /* 0x54 */ u32 flags;
    /* 0x58 */ u8 unk58;
    /* 0x59 */ u8 pad59[0x3];
} SplineMemory;

void _susplinet_entrypoint_0(SplineMemory*, s32, s32, s32);
void _susplinet_entrypoint_1(SplineMemory *, s32, s32);
s32 _susplinet_entrypoint_2(SplineMemory *);

s32 _susplinet_entrypoint_6(SplineMemory*);
void _susplinet_entrypoint_7(SplineMemory*, s32, f32*);
f32 _susplinet_entrypoint_8(SplineMemory*, s32);
f32 _susplinet_entrypoint_9(SplineMemory*);
void _susplinet_entrypoint_10(SplineMemory*, f32);
void _susplinet_entrypoint_11(SplineMemory*, f32);
s16* _susplinet_entrypoint_12(SplineMemory*);
s16* _susplinet_entrypoint_13(SplineMemory*);
Vec3f* _susplinet_entrypoint_14(SplineMemory*, s32);
f32* _susplinet_entrypoint_15(SplineMemory*, s32);
void _susplinet_entrypoint_17(SplineMemory*);
s32 _susplinet_entrypoint_18(s32, s32, s32);
void _susplinet_entrypoint_19(SplineMemory*, s32, s32, s32);

#endif
