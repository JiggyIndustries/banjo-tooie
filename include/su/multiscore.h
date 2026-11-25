#ifndef __SU_MULTISCORE_H__
#define __SU_MULTISCORE_H__

#include "common.h"

typedef struct {
    /* 0x00 */ u16 x;
    /* 0x02 */ u16 y;
} MultiScorePosition;

typedef struct {
    /* 0x00 */ u8 kind;
    /* 0x01 */ u8 pos_index;
    /* 0x02 */ u16 sprite;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 alpha;
    /* 0x06 */ u8 value;
    /* 0x07 */ u8 winner;
    /* 0x08 */ s16 score;
    /* 0x0A */ s8 text_pos[2];
    /* 0x0C */ s8 offset_x;
    /* 0x0D */ s8 offset_y;
    /* 0x0E */ u8 padE[2];
    /* 0x10 */ f32 scale;
    /* 0x14 */ f32 timer;
    /* 0x18 */ f32 blink_timer;
    /* 0x1C */ s32 selection;
} MultiScoreCard;

typedef struct {
    /* 0x000 */ MultiScorePosition positions[6];
    /* 0x018 */ MultiScoreCard cards[9];
    /* 0x138 */ s32 owner;
} MultiScorePlayer;

typedef struct {
    /* 0x000 */ s32 card_count;
    /* 0x004 */ s32 card_index[9];
    /* 0x028 */ MultiScorePlayer players[4];
    /* 0x518 */ s32 player_count;
} MultiScoreBoard;

s32 _sumultiscore_entrypoint_2(s32 *, s32 *, s32 *, s32, s32);
void _sumultiscore_entrypoint_3(MultiScoreBoard *);
void _sumultiscore_entrypoint_4(MultiScoreBoard *, u32, s32, s32);
void _sumultiscore_entrypoint_5(MultiScoreBoard *, s32, s32, s32);
void _sumultiscore_entrypoint_6(MultiScoreBoard *);
void _sumultiscore_entrypoint_7(MultiScoreBoard *, s32, s32, s32);
s16 _sumultiscore_entrypoint_8(MultiScoreBoard *, s32, s32);
void _sumultiscore_entrypoint_12(MultiScoreBoard *, GraphicsBuffers *, s32);

#endif
