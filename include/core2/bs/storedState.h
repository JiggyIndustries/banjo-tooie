#ifndef __CORE2_BS_STOREDSTATE_H__
#define __CORE2_BS_STOREDSTATE_H__

#include "common.h"
#include "gameflags.h"
#include "core2/abilityprogress.h"
#include "core2/gamestate.h"
#include "core2/flags_bitfield.h"

typedef union {
    struct {
        /* 0x0 */ s16 map;
        /* 0x2 */ s16 entrance;
    };
    s32 word;
} ReturnPoint;

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ u8 transformation;
    /* 0x10 */ ReturnPoint points[4];
    /* 0x20 */ u8 count;
} UnkD_80127040;

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 pad11[0x3];
    /* 0x14 */ s16 unk14;
    /* 0x18 */ s32 unk18;
} UnkD_80127068;

void func_8009E880(void);
void func_8009E8B4(void);
void func_8009E8D4(void);
u8 func_8009E958(void);
u8 func_8009E964(void);
f32 func_8009E970(void);
f32 func_8009E97C(void);
f32 func_8009E988(void);
u8 func_8009E994(void);
void func_8009E9A0(void);
void func_8009E9A8(void);
void func_8009E9D8(TransformationId);
void func_8009E9E4(s32);
void func_8009E9F0(f32);
void func_8009E9FC(f32);
void func_8009EA08(f32);
f32 func_8009EA14(void);
u8 func_8009EA20(void);
s32 bs_getDragonKazooieState(void);
u8 func_8009EA4C(void);
s32 func_8009EA58(void);
s32 func_8009EA64(void);
u8 func_8009EA70(void);
f32 func_8009EA7C(void);
f32 func_8009EA88(void);
void func_8009EA94(f32);
void func_8009EAA0(s32);
void bs_setDragonKazooieState(s32);
void func_8009EAD0(s32);
void func_8009EADC(s32);
void func_8009EAE8(PropId);
void func_8009EAF4(s32);
void func_8009EB00(f32);
void func_8009EB0C(f32);
void func_8009EB18(s32);
void func_8009EB24(s16, s16);
void func_8009EB8C(s16, s16);
void func_8009EBD0(void);
s32 func_8009EC08(s16*, s16*);
void func_8009EC3C(void);
void func_8009EC60(s16, s16);
u8 func_8009EC7C(void);
s32 func_8009EC88(s32, s32, s32, s32);

#endif // __CORE2_BS_STOREDSTATE_H__
