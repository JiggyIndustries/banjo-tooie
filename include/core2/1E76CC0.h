#ifndef __CORE2_1E76CC0_H__
#define __CORE2_1E76CC0_H__

#include <ultra64.h>

#include "ba/playerstate.h"
#include "core2/1E75920.h"
#include "core2/1E77A20.h"
#include "core2/1E78170.h"
#include "core2/1E9A960.h"
#include "core2/1ECA640.h"
#include "core2/1ECE0B0.h"
#include "core2/rand.h"
#include "ba/data.h"

typedef struct ba_unknown_104_s {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ u8 unk4;
    /* 0x08 */ u32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ u8 unk1C;
} BaUnknown104;

s32 func_8009D454(PlayerState *, u8, s32 *);
void func_8009D4D8(PlayerState*);
void func_8009D5E0(PlayerState*);
void func_8009D658(PlayerState *);
void func_8009D7A4(PlayerState*, f32, f32);
void func_8009D820(PlayerState *, f32);
void func_8009D874(PlayerState *);
void func_8009D89C(PlayerState*, f32);
void func_8009D9D4(PlayerState *);
void func_8009DA40(PlayerState *);
void func_8009DAAC(s32*, f32*);
void func_8009DB04(PlayerState *, s32, f32, s32);
void func_8009DBB0(PlayerState*, s32, f32, f32, s32);
void func_8009DBF0(PlayerState *, s32, f32);
void func_8009DDDC(PlayerState *);
void func_8009DE38(PlayerState *, s32, f32);
void func_8009DE74(PlayerState *, s32, f32, f32);
void func_8009DEC0(PlayerState *, s32, f32, f32, s32, s32);
void func_8009DF18(PlayerState *, s32, f32, s32);
void func_8009DF58(PlayerState *, s32, f32);
void func_8009DF94(PlayerState *, s32, f32, s32);
void func_8009DFD4(PlayerState *, s32, f32, f32, s32, s32);
void func_8009E058(PlayerState *);
void func_8009E084(PlayerState*);
void func_8009E0AC(PlayerState*, s32);
void func_8009E0DC(PlayerState *);
void func_8009E100(PlayerState *);

#endif // __CORE2_1E76CC0_H__
