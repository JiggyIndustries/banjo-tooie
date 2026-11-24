#ifndef __GC_MAPSECTS_H__
#define __GC_MAPSECTS_H__

#include "common.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x4C];
    /* 0x4C */ u32 unk4C_31 : 1;
    /* 0x4C */ u32 unk4C_30 : 1;
    /* 0x4C */ u32 pad4C_29 : 30;
    /* 0x50 */ u8 pad50[0x8];
} MapSectsEntry;

typedef struct {
    /* 0x00 */ void* unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ void* unk8;
    /* 0x0C */ void* unkC;
    /* 0x10 */ void* unk10[2];
    /* 0x18 */ void* unk18;
    /* 0x1C */ void* unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ void* unk24;
    /* 0x28 */ u8 unk28;
    /* 0x29 */ u8 unk29;
    /* 0x2A */ u8 unk2A;
    /* 0x2B */ u8 unk2B;
} MapSectsModel;

typedef struct {
    /* 0x00 */ MapSectsModel unk0[2];
    /* 0x58 */ u8 pad58[0x2];
    /* 0x5A */ u16 unk5A;
    /* 0x5C */ u16 unk5C;
    /* 0x5E */ s8 unk5E[3];
    /* 0x61 */ s8 unk61[3];
    /* 0x64 */ u8 pad64[0x4];
    /* 0x68 */ MapSectsEntry* unk68;
    /* 0x6C */ u8 pad6C[0xB];
    /* 0x77 */ u8 unk77;
    /* 0x78 */ u8 pad78[0x6];
    /* 0x7E */ u8 unk7E;
    /* 0x7F */ u8 pad7F[0x5];
    /* 0x84 */ s8 unk84;
    /* 0x85 */ u8 unk85;
    /* 0x86 */ u8 unk86;
    /* 0x87 */ u8 unk87;
    /* 0x88 */ s32 unk88[0x3C];
    /* 0x178 */ void* unk178;
    /* 0x17C */ void* unk17C;
    /* 0x180 */ s32 unk180[3];
    /* 0x18C */ s32 unk18C[3];
    /* 0x198 */ s32 unk198[3];
    /* 0x1A4 */ s32 unk1A4[3];
    /* 0x1B0 */ void* unk1B0;
} MapSectsState;

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC[3];
    /* 0x18 */ f32 unk18[3];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ s16 unk28;
} MapSectsSection;

void _gcmapsects_entrypoint_0(s16, s16, f32[3], f32[3], f32[3], f32);
void _gcmapsects_entrypoint_1(s16, s32);
void _gcmapsects_entrypoint_2(s16, s32);
void _gcmapsects_entrypoint_3(s16, s16);
s32 _gcmapsects_entrypoint_4(f32*);
s32 _gcmapsects_entrypoint_5(s32);
s32 _gcmapsects_entrypoint_6(MapSectsState*, f32[3], f32*);
void _gcmapsects_entrypoint_8(MapSectsState*);
void _gcmapsects_entrypoint_9(MapSectsState*);
void _gcmapsects_entrypoint_10(s32);
void _gcmapsects_entrypoint_12(void (*)(MapSectsState*));
void _gcmapsects_entrypoint_14(s32);
void _gcmapsects_entrypoint_17(MapSectsState*);
void _gcmapsects_entrypoint_18(MapSectsState*, GraphicsBuffers*);
void _gcmapsects_entrypoint_19(MapSectsState*, GraphicsBuffers*);
s32 _gcmapsects_entrypoint_20(MapSectsState*, f32*, f32*, void*, s32, f32);
s32 _gcmapsects_entrypoint_21(MapSectsState*, f32*, f32*, f32*, f32);
s32 _gcmapsects_entrypoint_22(MapSectsState*, f32[3], f32[3], f32[3], s32);
s32 _gcmapsects_entrypoint_23(MapSectsState*, f32*, f32*, f32, s32, s32, s32);
s32 _gcmapsects_entrypoint_24(MapSectsState*);
s32* _gcmapsects_entrypoint_25(void*, s32, f32*, f32*, f32*, s32);
s32 _gcmapsects_entrypoint_26(MapSectsState*, f32*, f32, f32*, s32);

#endif
