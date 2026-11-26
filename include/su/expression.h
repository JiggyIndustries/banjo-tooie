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
void _suexpression_entrypoint_4(ExpressionState *, s16);
ExpressionState *_suexpression_entrypoint_7(Actor*, s32, s16);
void _suexpression_entrypoint_8(Actor*, s32);
void _suexpression_entrypoint_9(ExpressionState *);
void _suexpression_entrypoint_10(ExpressionState *, Unk80132ED0*, f32 *);
void _suexpression_entrypoint_11(ExpressionState *, Actor*);
void _suexpression_entrypoint_12(ExpressionState *, f32, f32);
void _suexpression_entrypoint_13(ExpressionState *, f32*, f32*);
void _suexpression_entrypoint_14(ExpressionState *, f32, f32);
void _suexpression_entrypoint_17(ExpressionState *, u32);
void _suexpression_entrypoint_18(ExpressionState *, u32);
void _suexpression_entrypoint_19(ExpressionState *, Actor*);
ExpressionState *_suexpression_entrypoint_20(Actor *);

#endif
