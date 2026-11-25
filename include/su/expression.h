#ifndef __SU_EXPRESSION_H__
#define __SU_EXPRESSION_H__

#include "common.h"

typedef struct {
    /* 0x00 */ s16 joint_offset;
    /* 0x02 */ s16 morph_offset;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 model_id;
    /* 0x0E */ s16 range;
    /* 0x10 */ u8 split_a;
    /* 0x11 */ u8 split_b;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
} ExpressionState;

int _suexpression_entrypoint_1(u8);
void _suexpression_entrypoint_4(s16 *, s32);
s32 _suexpression_entrypoint_7(Actor*, u32, s16);
void _suexpression_entrypoint_8(Actor*, u32);
void _suexpression_entrypoint_9(void *);
void _suexpression_entrypoint_10(u32*, Unk80132ED0*, u32);
void _suexpression_entrypoint_11(void*, Actor*);
void _suexpression_entrypoint_12(void*, f32, f32);
void _suexpression_entrypoint_13(s16 *, f32*, f32*);
void _suexpression_entrypoint_14(void*, f32, f32);
void _suexpression_entrypoint_17(s32, s32);
void _suexpression_entrypoint_18(void *, s32);
void _suexpression_entrypoint_19(void*, Actor*);
void *_suexpression_entrypoint_20();

#endif
