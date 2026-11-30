#ifndef __SU_QUIZ_H__
#define __SU_QUIZ_H__

#include "common.h"
#include "core2/flags_bitfield.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC[3];
    /* 0x18 */ f32 buzz_delay;
    /* 0x1C */ f32 elapsed;
    /* 0x20 */ f32 time_left;
    /* 0x24 */ u8 timer_on;
    /* 0x25 */ u8 round;
    /* 0x26 */ s8 unk26;
    /* 0x27 */ u8 unk27;
    /* 0x28 */ s8 buzzed;
    /* 0x29 */ s8 last_buzzed;
    /* 0x2A */ s8 unk2A[7];
    /* 0x31 */ u8 unk31[2];
    /* 0x33 */ u8 pad33[0x1];
    /* 0x34 */ s16 unk34;
    /* 0x36 */ u8 pad36[0x2];
} QuizState;

void _suquiz_entrypoint_0(void);
void _suquiz_entrypoint_1(void);
void _suquiz_entrypoint_2(void);
int _suquiz_entrypoint_3(void);
int _suquiz_entrypoint_4(void);
s32 _suquiz_entrypoint_5(void);
f32 _suquiz_entrypoint_8(s32);
s32 _suquiz_entrypoint_9(s32);
int _suquiz_entrypoint_11(s32);
void _suquiz_entrypoint_13(f32[3]);
void _suquiz_entrypoint_14(f32[3]);
s8 _suquiz_entrypoint_15(s32);
s32 _suquiz_entrypoint_16(void);
s32 _suquiz_entrypoint_17(void);
void _suquiz_entrypoint_18(u32);
void _suquiz_entrypoint_19(s32);
void _suquiz_entrypoint_20(s32);
void _suquiz_entrypoint_22(f32 *, f32 *);
void _suquiz_entrypoint_23(void);
void _suquiz_entrypoint_24(s32, unsigned int);
void _suquiz_entrypoint_25(void);
s32 _suquiz_entrypoint_26(void);
void _suquiz_entrypoint_27(void);
void _suquiz_entrypoint_28(s32, s32, f32 *);

#endif
