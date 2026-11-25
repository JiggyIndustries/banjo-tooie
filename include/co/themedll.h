#ifndef __CO_THEMEDLL_H__
#define __CO_THEMEDLL_H__

#include "common.h"
#include "core1/1E2E730.h"
#include "core2/1EB3750.h"
#include "core2/1EC3810.h"
#include "core2/1ED4E30.h"
#include "core2/1ED68A0.h"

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
    /* 0x00 */ u8 pad0[0x4];
    /* 0x04 */ f32 unk4;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 padF;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 unk16;
    /* 0x17 */ u8 pad17[0x1C - 0x17];
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ s16 unk24;
    /* 0x26 */ u8 pad26[0x28 - 0x26];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ u8 pad30[0x41 - 0x30];
    /* 0x41 */ u8 unk41;
} Unk801359C0;

void _cothemedll_entrypoint_0(s32);
void _cothemedll_entrypoint_2(Unk801359C0 *, s32);
void _cothemedll_entrypoint_4(Unk801359C0 *, s32);
void _cothemedll_entrypoint_5(Unk801359C0 *, s32, s32);

#endif // __CO_THEMEDLL_H__
