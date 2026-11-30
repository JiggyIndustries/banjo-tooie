#ifndef __CO_THEMEDLL_H__
#define __CO_THEMEDLL_H__

#include "common.h"
#include "core1/audio_instruments.h"
#include "core2/flags_bitfield.h"
#include "core2/map/gsworld.h"
#include "core2/musicplayer.h"
#include "core2/theme.h"

typedef struct {
    /* 0x00 */ s16 map;
    /* 0x02 */ s16 unk2_15 : 14;
    /* 0x02 */ u16 unk2_1 : 2;
    /* 0x04 */ s16 unk4;
} Unk80800730;

typedef struct {
    /* 0x00 */ s16 map;
    /* 0x02 */ s16 unk2;
} Unk80800CB4;

typedef struct {
    /* 0x00 */ s16 map;
    /* 0x02 */ s16 newMap;
    /* 0x04 */ s16 flag;
} Unk80800D34;

typedef struct {
    /* 0x00 */ f32 unk0; // Volume passed to func_800FC934.
    /* 0x04 */ f32 unk4; // Multiplier for the tempo-derived value.
    /* 0x08 */ s16 unk8; // Main music track id; -1 means none.
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 unk16;
    /* 0x17 */ u8 unk17;
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 pad19[3];
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ s16 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ u8 unk34[2];
    /* 0x36 */ s16 unk36[2];
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ u8 unk40;
    /* 0x41 */ u8 unk41;
} ThemeState;

void _cothemedll_entrypoint_0(s32);
void _cothemedll_entrypoint_2(ThemeState *, s32);
void _cothemedll_entrypoint_4(ThemeState *, s32);
void _cothemedll_entrypoint_5(ThemeState *, u32, s32);

#endif // __CO_THEMEDLL_H__
