#ifndef __GC_MAPSECTS_H__
#define __GC_MAPSECTS_H__

#include "common.h"
#include "db/tex.h"
#include "gl/idmake.h"

struct CollisionList;
struct CollisionTri;
struct GlIdMake;
struct ModelBin;
struct RtOut;


// What a map is made of: the models and the boxes cut around them.
typedef struct {
    /* 0x0 */ s16 id;
    /* 0x2 */ u16 model[2];
    /* 0x6 */ s8 unk6[3];
    /* 0x9 */ s8 unk9[3];
    /* 0xC */ u8 unkC[2];
} MapEnt;

typedef struct {
    /* 0x00 */ struct CollisionList *unk0;
    /* 0x04 */ struct GlIdMake *unk4;
    /* 0x08 */ struct RtOut *unk8;
    /* 0x0C */ struct ModelBin *unkC;
    /* 0x10 */ void *unk10[2];
    /* 0x18 */ struct DbVpl *unk18;
    /* 0x1C */ struct VpModule *unk1C;
    /* 0x20 */ struct DbZone *unk20;
    /* 0x24 */ struct DbTexList *unk24;
    /* 0x28 */ u8 unk28;
    /* 0x29 */ u8 unk29;
    /* 0x2A */ u8 unk2A;
    /* 0x2B */ u8 unk2B;
} MapSectsModel;

typedef struct {
    /* 0x00 */ f32 origin[3];
    /* 0x0C */ f32 box_min[3];
    /* 0x18 */ f32 box_max[3];
    /* 0x24 */ f32 center[3];
    /* 0x30 */ f32 radius;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ u8 neighbors[4];
    /* 0x3C */ u8 unk3C[4];
    /* 0x40 */ u16 models[2];
    /* 0x44 */ DbTexList *textures[2];
    /* 0x4C */ u32 unk4C_31 : 1;
    /* 0x4C */ u32 unk4C_30 : 1;
    /* 0x4C */ u32 unk4C_29 : 1;
    /* 0x4C */ u32 unk4C_28 : 1;
    /* 0x4C */ u32 unk4C_27 : 1;
    /* 0x4C */ u32 unk4C_26 : 1;
    /* 0x4C */ u32 pad4C_25 : 1;
    /* 0x4C */ u32 unk4C_24 : 1;
    /* 0x4C */ u32 pad4C_0 : 24;
    /* 0x50 */ GlIdMake *unk50[2];
} MapSection;

typedef struct MapSects {
    /* 0x00 */ MapSectsModel unk0[2];
    /* 0x58 */ MapEnt unk58;
    /* 0x68 */ MapSection *unk68;
    /* 0x6C */ void (*unk6C)(struct MapSects *);
    /* 0x70 */ f32 unk70;
    /* 0x74 */ s16 unk74;
    /* 0x76 */ u8 unk76;
    /* 0x77 */ u8 unk77;
    /* 0x78 */ u8 unk78;
    /* 0x79 */ u8 unk79;
    /* 0x7A */ u8 unk7A;
    /* 0x7B */ u8 unk7B;
    /* 0x7C */ u8 unk7C;
    /* 0x7D */ u8 unk7D;
    /* 0x7E */ u8 unk7E;
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ u8 unk80;
    /* 0x81 */ u8 unk81;
    /* 0x82 */ u8 unk82;
    /* 0x83 */ u8 unk83;
    /* 0x84 */ s8 unk84;
    /* 0x85 */ u8 unk85;
    /* 0x86 */ u8 unk86;
    /* 0x87 */ u8 unk87;
    /* 0x88 */ s32 unk88[0x3C];
    /* 0x178 */ struct UNKfunc_800DBEB0_ARG0 *unk178;
    /* 0x17C */ u8 *unk17C;
    /* 0x180 */ s32 unk180[3];
    /* 0x18C */ s32 unk18C[3];
    /* 0x198 */ s32 unk198[3];
    /* 0x1A4 */ s32 unk1A4[3];
    /* 0x1B0 */ struct ModelBin *unk1B0;
} MapSects;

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
u32 _gcmapsects_entrypoint_5(s32);
s32 _gcmapsects_entrypoint_6(MapSects*, f32[3], f32*);
void _gcmapsects_entrypoint_8(MapSects*);
void _gcmapsects_entrypoint_9(MapSects*);
void _gcmapsects_entrypoint_10(s32);
void _gcmapsects_entrypoint_12(void (*)(MapSects*));
void _gcmapsects_entrypoint_14(s32);
void _gcmapsects_entrypoint_16(MapSects *);
void _gcmapsects_entrypoint_17(MapSects*);
void _gcmapsects_entrypoint_18(MapSects*, GraphicsBuffers*);
void _gcmapsects_entrypoint_19(MapSects*, GraphicsBuffers*);
s32 _gcmapsects_entrypoint_20(MapSects*, f32*, f32*, void*, s32, f32);
s32 _gcmapsects_entrypoint_21(MapSects*, f32*, f32*, f32*, f32);
struct CollisionTri *_gcmapsects_entrypoint_22(MapSects*, f32[3], f32[3], f32[3], s32);
struct CollisionTri *_gcmapsects_entrypoint_23(MapSects*, f32*, f32*, f32, f32 *, s32, s32);
s32 _gcmapsects_entrypoint_24(MapSects*);
struct CollisionTri *_gcmapsects_entrypoint_25(MapSects *, s32, f32*, f32*, f32*, u32);
struct CollisionTri *_gcmapsects_entrypoint_26(MapSects*, f32*, f32, f32*, s32);

#endif
