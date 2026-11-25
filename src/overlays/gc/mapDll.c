#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "memory.h"
#include "core2/1E8A670.h"
#include "core2/1E8BFE0.h"
#include "core2/1E97EF0.h"
#include "core2/1EA1DA0.h"
#include "core2/1EAED30.h"
#include "core2/1EAF950.h"
#include "core2/1EB57A0.h"
#include "core2/1EC3810.h"
#include "db/tex.h"
#include "gl/id.h"
#include "gl/idmake.h"
#include "db/light.h"
#include "gl/zone.h"
#include "id/worldmake.h"
#include "rt/light.h"
#include "vp/module.h"

// What a map is made of: the models and the boxes cut around them (see MapSects.unk5E, unk61).
typedef struct {
    /* 0x0 */ s16 id;
    /* 0x2 */ u16 model[2];
    /* 0x6 */ s8 unk6[3];
    /* 0x9 */ s8 unk9[3];
    /* 0xC */ u8 unkC[2];
} MapEnt;

// MapSectsModel and MapSects with the types of what the pointers point to. unk4 is a GlIdMake *.
typedef struct {
    /* 0x00 */ void *unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ void *unk8;
    /* 0x0C */ ModelBin *unkC;
    /* 0x10 */ void *unk10[2];
    /* 0x18 */ DbVpl *unk18;
    /* 0x1C */ VpModule *unk1C;
    /* 0x20 */ DbZone *unk20;
    /* 0x24 */ DbTexList *unk24;
    /* 0x28 */ u8 unk28;
    /* 0x29 */ u8 unk29;
    /* 0x2A */ u8 unk2A;
    /* 0x2B */ u8 unk2B;
} GcMapModel;

typedef struct {
    /* 0x00 */ GcMapModel unk0[2];
    /* 0x58 */ MapEnt unk58;
    /* 0x66 */ u8 pad66[0x11];
    /* 0x77 */ u8 unk77;
    /* 0x78 */ u8 pad78[0xD];
    /* 0x85 */ u8 unk85;
    /* 0x86 */ u8 unk86;
    /* 0x87 */ u8 unk87;
    /* 0x88 */ s32 unk88[0x3C];
    /* 0x178 */ UNKfunc_800DBEB0_ARG0 *unk178;
    /* 0x17C */ u8 *unk17C;
    /* 0x180 */ s32 unk180[3];
    /* 0x18C */ s32 unk18C[3];
    /* 0x198 */ s32 unk198[3];
    /* 0x1A4 */ s32 unk1A4[3];
    /* 0x1B0 */ void *unk1B0;
} GcMap;

s32 _glid_entrypoint_6_raw();
extern u8 *_glzone_entrypoint_0(DbZone *);
extern void *_rtlight_entrypoint_1(void *, void *, void *);
extern void func_800B2464(void *, s32[3], void *);
extern void _gcmapsects_entrypoint_15(GcMap *);
typedef struct {
    s16 map;
    s16 region;
} MapRegionRecord;

MapEnt D_80800F10_gcmapDll[229] = {
    {0xA1, {0x1CF9, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xA2, {0x1CF9, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xA3, {0x1CF9, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xA4, {0x1CF9, 0x1CFA}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xA5, {0x1CF9, 0x1CFA}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xA6, {0x1CF9, 0x1CFA}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xA7, {0x1CF9, 0x1CFA}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x18B, {0x1CF9, 0x1CFA}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x193, {0x1CF9, 0x1CFA}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xA8, {0x1CFB, 0x1CFC}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xA9, {0x1CFB, 0x1CFC}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xAA, {0x1CFB, 0x1CFC}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xAB, {0x1CFB, 0x1CFC}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xAC, {0x1CFB, 0x1CFC}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x18C, {0x1DBB, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x18D, {0x1DBB, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x194, {0x1DBB, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x195, {0x1DBB, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x18E, {0x1DB9, 0x1DBA}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x18F, {0x1DB9, 0x1DBA}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x196, {0x1DB9, 0x1DBA}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x197, {0x1DB9, 0x1DBA}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x190, {0x1DC1, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x198, {0x1DC1, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x17E, {0x1DD2, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x199, {0x1DD1, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x191, {0x1DD0, 0x1DD3}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x192, {0x1DD0, 0x1DD3}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x19C, {0x1DBD, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x19D, {0x1DBD, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x158, {0x80B, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x159, {0x0, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xAF, {0x1CF9, 0x1CFA}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x173, {0x1D08, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xAE, {0x1CFE, 0x1CFF}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xAD, {0x1CFD, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x141, {0x1D04, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xB6, {0x1D00, 0x1D05}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xB7, {0x1D01, 0x1D02}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xB8, {0x1D0A, 0x1D0B}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xB9, {0x1D0C, 0x1D0D}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xBA, {0x1D0E, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xBB, {0x1D0F, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xBC, {0x1D10, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xC4, {0x1D11, 0x1D12}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xC5, {0x1D13, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xC6, {0x1D14, 0x0}, {0, -1, 0}, {0, 0, 0}, {0, 0}},
    {0xC8, {0x1D14, 0x0}, {0, -1, 0}, {0, 0, 0}, {0, 0}},
    {0xC9, {0x1D14, 0x0}, {0, -1, 0}, {0, 0, 0}, {0, 0}},
    {0x177, {0x1D15, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x178, {0x1D16, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x179, {0x1D17, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x17A, {0x1D15, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x17F, {0x1D14, 0x0}, {0, -1, 0}, {0, 0, 0}, {0, 0}},
    {0xC7, {0x1D25, 0x1D36}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xCA, {0x1D19, 0x1D32}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xCB, {0x1D1A, 0x1D28}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xCC, {0x1D1B, 0x1D2D}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xCD, {0x1D1C, 0x1D30}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xCE, {0x1D1D, 0x1D26}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xCF, {0x1D1E, 0x1D2B}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xD0, {0x1D1F, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xD1, {0x1D20, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xD2, {0x1D21, 0x1D2A}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xD3, {0x1D22, 0x1D2E}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xD4, {0x1D23, 0x1D29}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xD7, {0x1D24, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xD9, {0x1D01, 0x1D02}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xD8, {0x1D2C, 0x1D37}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xDA, {0x1D2F, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xDB, {0x1D27, 0x1D31}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xDC, {0x1D34, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x163, {0x1D35, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xE9, {0x1D00, 0x1D05}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x121, {0x1D33, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x16F, {0x1D25, 0x1D36}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x170, {0x1D25, 0x1D36}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xD6, {0x1D38, 0x1D44}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x124, {0x1D38, 0x1D44}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xD5, {0x1D00, 0x1D05}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xDD, {0x1D41, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xDE, {0x1D42, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xDF, {0x1D42, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xE0, {0x1D42, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xE1, {0x1D39, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x13B, {0x1D39, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xE2, {0x1D3B, 0x0}, {0, 0, 0}, {0, 0, 0}, {1, 0}},
    {0xE3, {0x1D3A, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xE4, {0x1D46, 0x0}, {0, 0, 0}, {0, 0, 0}, {1, 0}},
    {0x17B, {0x1D4B, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xE5, {0x1D46, 0x0}, {0, 0, 0}, {0, 0, 0}, {1, 0}},
    {0x17C, {0x1D4B, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xE6, {0x1D40, 0x1D45}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x13C, {0x1D40, 0x1D45}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xE7, {0x1D3C, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xEA, {0x1D3D, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xEB, {0x1D3E, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xEC, {0x1D3F, 0x1D4A}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xF9, {0x1D43, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x176, {0x1D01, 0x1D02}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x186, {0x1D42, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xED, {0x1D57, 0x1D63}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xEE, {0x1D59, 0x1D5A}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xEF, {0x1D01, 0x1D02}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xF1, {0x1D4C, 0x1D64}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xF4, {0x1D4D, 0x1D4E}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xF6, {0x1D4F, 0x1D50}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xF7, {0x1D51, 0x1D52}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xF8, {0x1D53, 0x1D54}, {0, 0, 0}, {0, 0, 0}, {1, 0}},
    {0xFA, {0x1D55, 0x1D5D}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xFC, {0x1D58, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xFF, {0x1D5B, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x120, {0x1D00, 0x1D07}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x181, {0x1D60, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x182, {0x1D60, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x125, {0x1D5F, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x126, {0x1D5E, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x184, {0x1D61, 0x1D62}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x1A7, {0x0, 0x1D5C}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x1A6, {0x729, 0x736}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x1A8, {0x0, 0x1D5C}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x1A9, {0x0, 0x1D5C}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x112, {0x1D66, 0x1D72}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x113, {0x1D6B, 0x1D75}, {0, 3, 0}, {0, -4, 0}, {0, 1}},
    {0x114, {0x1D6E, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x115, {0x1D6F, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x116, {0x1D69, 0x1D6A}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x117, {0x1D6C, 0x1D6D}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x118, {0x1D68, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x119, {0x1D70, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x11A, {0x1D71, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x11B, {0x1D67, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x11E, {0x1D00, 0x1D05}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x122, {0x1D03, 0x1D06}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x123, {0x1D73, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x183, {0x1D73, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x171, {0x1D01, 0x1D02}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x100, {0x1D76, 0x1D88}, {4, 0, 4}, {-3, 1, -3}, {0, 0}},
    {0x101, {0x1D77, 0x1D87}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x102, {0x1D7D, 0x1D8C}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x103, {0x1D82, 0x1D95}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x104, {0x1D7E, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x105, {0x1D7B, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x106, {0x1D78, 0x1D8F}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x107, {0x1D80, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x108, {0x1D79, 0x1D90}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x109, {0x1D7F, 0x1D94}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x10A, {0x1D8A, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x10B, {0x1D7A, 0x1D91}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x10C, {0x1D84, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x10D, {0x1D85, 0x1D89}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x10E, {0x1D83, 0x1D92}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x10F, {0x1D7C, 0x1D93}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x110, {0x1D8B, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x111, {0x1D81, 0x1D86}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x11F, {0x1D00, 0x1D05}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x172, {0x1D01, 0x1D02}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x17D, {0x1D8A, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x162, {0x1D8D, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x187, {0x1D8E, 0x1D96}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x127, {0x1D99, 0x1D9A}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x128, {0x1D9B, 0x1D9C}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x129, {0x1DA0, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x12A, {0x1D9E, 0x1D9F}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x12B, {0x1DA5, 0x1DA9}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x12C, {0x1DA6, 0x1DAA}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x12D, {0x1DA3, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x12E, {0x1DA7, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x12F, {0x1DA7, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x130, {0x1DA7, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x131, {0x1D9D, 0x1DA8}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x132, {0x1DA1, 0x1DA2}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x133, {0x1DA4, 0x0}, {0, 0, 0}, {0, 0, 0}, {1, 0}},
    {0x134, {0x1D01, 0x1D02}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x135, {0x1D00, 0x1D05}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x180, {0x1DA7, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x136, {0x1DAB, 0x1DB3}, {-3, 0, -3}, {3, 1, 0}, {0, 0}},
    {0x137, {0x1DB1, 0x1DB2}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x138, {0x1DB0, 0x1DB6}, {0, 0, 0}, {0, 0, 0}, {1, 0}},
    {0x139, {0x1DB5, 0x1DB7}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x13A, {0x1DAC, 0x1DB4}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x13D, {0x1DAD, 0x1DAE}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x13E, {0x1D01, 0x1D02}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x13F, {0x1D01, 0x1D02}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x140, {0x1D00, 0x1D05}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x185, {0x1DB1, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x188, {0x1DB5, 0x1DB7}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x161, {0x1DAB, 0x1DB3}, {-3, 0, -3}, {3, 1, 0}, {0, 0}},
    {0x15D, {0x1DB9, 0x1DBA}, {0, 0, 0}, {0, 0, 0}, {1, 0}},
    {0x19A, {0x1DBF, 0x1DBA}, {0, 0, 0}, {0, 1, 0}, {0, 1}},
    {0x15E, {0x1DBC, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x15F, {0x1DBD, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x160, {0x1DBB, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x189, {0x1DBD, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x18A, {0x1DBE, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x142, {0x1DC1, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x143, {0x1DD0, 0x1DD3}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x144, {0x1DD1, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x19B, {0x1DD2, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x145, {0x1DCF, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x146, {0x1DCF, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x147, {0x1DCF, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x148, {0x1DCF, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x149, {0x1DCF, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x14A, {0x1DCF, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x14B, {0x1DCF, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x14C, {0x1DCF, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x14D, {0x1DCF, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x14E, {0x1DCF, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x14F, {0x1DC2, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x150, {0x1DC7, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x151, {0x1DC3, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x152, {0x1DC4, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x153, {0x1DCE, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x154, {0x1DC5, 0x1DC6}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x157, {0x1D00, 0x1D05}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x155, {0x1DC8, 0x0}, {0, 0, 0}, {0, 0, 0}, {1, 0}},
    {0x156, {0x1D01, 0x1D02}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x15A, {0x1DC9, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x15B, {0x1DCC, 0x1DCD}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x15C, {0x1DCA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x165, {0x1D34, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x164, {0x1D8D, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x166, {0x1D16, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x167, {0x1D0A, 0x1D0B}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x168, {0x1D9B, 0x1D9C}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x169, {0x1DD0, 0x1DD3}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x16A, {0x1DBB, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x0, {0x0, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
};
s16 D_80801B98_gcmapDll[4] = {1, 0, 2, 1};
s16 D_80801BA0_gcmapDll[4] = {1, 1, 2, 0};
s16 D_80801BA8_gcmapDll[4] = {1, 0, 2, 1};
s16 D_80801BB0_gcmapDll[4] = {1, 1, 2, 0};
s16 D_80801BB8_gcmapDll[8] = {1, 1, 2, 0, 3, 1, 4, 0};
s16 D_80801BC8_gcmapDll[8] = {1, 0, 2, 1, 3, 0, 4, 1};
s16 D_80801BD8_gcmapDll[8] = {1, 0, 2, 0, 3, 1, 4, 0};
MapRegionRecord D_80801BE8_gcmapDll[26] = {
    0xB8,  0x5DC, 0x178, 0x320, 0x166, 0x320, 0xDC,  0x320, 0xF9,  0x898, 0x181, 0xA28, 0xFC,
    0x708, 0x1A7, 0x6D6, 0x1A8, 0x6D6, 0x1A9, 0x6D6, 0x112, 0x5DC, 0x123, 0x3E8, 0x106, 0x44C,
    0x108, 0x44C, 0x10B, 0x44C, 0x10E, 0x3E8, 0x162, 0x320, 0x128, 0x3E8, 0x136, 0x5DC, 0x139,
    0x640, 0x143, 0x320, 0x183, 0x3E8, 0x164, 0x320, 0x165, 0x320, -0x1,  0x514, 0x0,   0x0};

// Returns the 14-byte record for map_id, or 0 if there is none.
MapEnt *func_80800000_gcmapDll(s32 map_id)
{
    MapEnt *entry = D_80800F10_gcmapDll;

    while (entry->id != 0) {
        if (entry->id == map_id) {
            return entry;
        }
        entry++;
    }
    return NULL;
}

s32 gcmapDll_entrypoint_0(s32 map_id)
{
    MapEnt *entry;
    for (entry = D_80800F10_gcmapDll; entry->id != 0; entry++) {
        if (map_id == entry->id) {
            return 1;
        }
    }
    return 0;
}

// Sets up lighting, vertex modules, effect groups and textures for both model layers (A and B).
void gcmapDll_entrypoint_1(GcMap *lights)
{
    s32 tint[3];
    void *light_data;
    void *has_effect;

    func_800C87DC(tint);
    if (lights->unk0[0].unkC != NULL && func_800A946C() < 3) {
        light_data = func_800B27BC(lights->unk0[0].unkC);
    } else {
        light_data = NULL;
    }
    if (light_data != NULL) {
        _dblight_entrypoint_0(light_data, lights->unk0[0].unk10[0], tint);
        _dblight_entrypoint_1(light_data, lights->unk0[0].unk10[0], func_800B27A0(lights->unk0[0].unkC));
    }
    if (light_data != NULL) {
        lights->unk0[0].unk8 = _rtlight_entrypoint_1(light_data, lights->unk0[0].unk10[0], func_800B27A0(lights->unk0[0].unkC));
    } else {
        lights->unk0[0].unk8 = NULL;
    }
    if (lights->unk0[1].unkC != NULL && func_800A946C() < 3) {
        light_data = func_800B27BC(lights->unk0[1].unkC);
    } else {
        light_data = NULL;
    }
    if (light_data != NULL) {
        _dblight_entrypoint_0(light_data, lights->unk0[1].unk10[0], tint);
        _dblight_entrypoint_1(light_data, lights->unk0[1].unk10[0], func_800B27A0(lights->unk0[1].unkC));
    }
    if (light_data != NULL) {
        lights->unk0[1].unk8 = _rtlight_entrypoint_1(light_data, lights->unk0[1].unk10[0], func_800B27A0(lights->unk0[1].unkC));
    } else {
        lights->unk0[1].unk8 = NULL;
    }
    if (lights->unk0[0].unkC != NULL && func_800A946C() < 3 &&
        (lights->unk0[0].unk18 = func_800B2868(lights->unk0[0].unkC)) != NULL) {
        lights->unk0[0].unk1C = _vpmodule_entrypoint_0(lights->unk0[0].unk18, lights->unk0[0].unk10[0], tint);
    } else {
        lights->unk0[0].unk1C = NULL;
    }
    if (lights->unk0[1].unkC != NULL && func_800A946C() < 3 &&
        (lights->unk0[1].unk18 = func_800B2868(lights->unk0[1].unkC)) != NULL) {
        lights->unk0[1].unk1C = _vpmodule_entrypoint_0(lights->unk0[1].unk18, lights->unk0[1].unk10[0], tint);
    } else {
        lights->unk0[1].unk1C = NULL;
    }
    if (lights->unk0[0].unkC != NULL && lights->unk0[0].unk18 == NULL && lights->unk0[0].unk8 == NULL) {
        func_800B2464(lights->unk0[0].unk10[0], tint, lights->unk0[0].unk10[0]);
    }
    if (lights->unk0[1].unkC != NULL && lights->unk0[1].unk18 == NULL && lights->unk0[1].unk8 == NULL) {
        func_800B2464(lights->unk0[1].unk10[0], tint, lights->unk0[1].unk10[0]);
    }
    if (lights->unk0[0].unkC != NULL && func_800A946C() < 3) {
        has_effect = func_800B274C(lights->unk0[0].unkC);
    } else {
        has_effect = NULL;
    }
    if (has_effect != NULL) {
        lights->unk0[0].unk4 = _glidmake_entrypoint_5(lights->unk58.model[0], 0);
    } else {
        lights->unk0[0].unk4 = 0;
    }
    if (lights->unk0[0].unk4 != 0) {
        _idworldmake_entrypoint_0(lights->unk0[0].unk4, 1);
    }
    if (lights->unk0[1].unkC != NULL && func_800A946C() < 3) {
        has_effect = func_800B274C(lights->unk0[1].unkC);
    } else {
        has_effect = NULL;
    }
    if (has_effect != NULL) {
        lights->unk0[1].unk4 = _glidmake_entrypoint_5(lights->unk58.model[1], 0);
    } else {
        lights->unk0[1].unk4 = 0;
    }
    if (lights->unk0[1].unk4 != 0) {
        _idworldmake_entrypoint_0(lights->unk0[1].unk4, 1);
    }
    if (lights->unk0[0].unk10[0] != NULL && lights->unk58.unkC[0] != 0) {
        lights->unk0[0].unk10[1] = func_800B2400(lights->unk0[0].unk10[0], 1);
    } else {
        lights->unk0[0].unk10[1] = NULL;
    }
    if (lights->unk0[1].unk10[0] != NULL && lights->unk58.unkC[1] != 0) {
        lights->unk0[1].unk10[1] = func_800B2400(lights->unk0[1].unk10[0], 1);
    } else {
        lights->unk0[1].unk10[1] = NULL;
    }
    if (lights->unk0[0].unk4 != 0 && lights->unk0[0].unk10[1] != NULL) {
        _glid_entrypoint_6_raw(lights->unk0[0].unk4, lights->unk0[0].unk10[1]);
    }
    if (lights->unk0[1].unk4 != 0 && lights->unk0[1].unk10[1] != NULL) {
        _glid_entrypoint_6_raw(lights->unk0[1].unk4, lights->unk0[1].unk10[1]);
    }
}

// Layer bounds: from the model header, else hard-coded boxes for the JRL maps and map 0x159.
void func_8080045C_gcmapDll(GcMap *param_0, s32 param_1, s32 *param_2, s32 *param_3)
{
    if (param_0->unk0[param_1].unk10[0]) {
        func_800B2198(param_0->unk0[param_1].unk10[0], param_2, param_3);
        return;
    }
    switch (map_getCurrent()) {
        case 0x1A7:
            param_2[0] = -18000;
            param_2[1] = -6000;
            param_2[2] = -16000;
            param_3[0] = 3000;
            param_3[1] = 12000;
            param_3[2] = 15000;
            return;
        case 0x1A8:
            param_2[0] = -20000;
            param_2[1] = -8000;
            param_2[2] = -3000;
            param_3[0] = 7000;
            param_3[1] = 2000;
            param_3[2] = 15000;
            return;
        case 0x1A9:
            param_2[0] = 1000;
            param_2[1] = -12000;
            param_2[2] = -13000;
            param_3[0] = 17000;
            param_3[1] = 0;
            param_3[2] = 12000;
            return;
        case 0x159:
            param_2[0] = param_2[1] = param_2[2] = -100;
            param_3[0] = 100;
            param_3[1] = 100;
            param_3[2] = 100;
    }
}

// Computes the combined bounds of both layers.
void func_808005A8_gcmapDll(GcMap *param_0)
{
    func_8080045C_gcmapDll(param_0, 0, param_0->unk180, param_0->unk18C);
    ml_vec3i_copy(param_0->unk198, param_0->unk180);
    ml_vec3i_copy(param_0->unk1A4, param_0->unk18C);
    if (param_0->unk0[1].unkC) {
        s32 local_2;
        s32 local_0[3];
        s32 local_1[3];

        func_8080045C_gcmapDll(param_0, 1, local_0, local_1);
        for (local_2 = 0; local_2 < 3; local_2++) {
            if (local_0[local_2] < param_0->unk198[local_2]) {
                param_0->unk198[local_2] = local_0[local_2];
            }
            if (param_0->unk1A4[local_2] < local_1[local_2]) {
                param_0->unk1A4[local_2] = local_1[local_2];
            }
        }
    }
}

int func_80800668_gcmapDll(GcMap *param_0, s16 *param_1, s32 param_2)
{
    s32 local_2;
    for (local_2 = 0; local_2 < param_2; local_2++) {
        func_800BF744(param_1[local_2 * 2], param_1[local_2 * 2 + 1]);
    }
}

// Applies the per-map func_800BF744 option pairs.
void gcmapDll_entrypoint_2(param_0) GcMap *param_0;
{
    s32 local_0;

    local_0 = map_getCurrent();

    switch (local_0) {
        case 0xA1:
        case 0xA2:
        case 0xA3:
        case 0xA4:
        case 0xA5:
        case 0xA6:
        case 0x18B:
            func_80800668_gcmapDll(param_0, D_80801B98_gcmapDll, 2);
            return;
        case 0xA7:
        case 0xAF:
        case 0x193:
            func_80800668_gcmapDll(param_0, D_80801BA0_gcmapDll, 2);
            return;
        case 0xB7:
        case 0xD9:
        case 0xEF:
        case 0x13E:
        case 0x13F:
        case 0x156:
        case 0x171:
        case 0x172:
        case 0x176:
            func_80800668_gcmapDll(param_0, D_80801BB0_gcmapDll, 2);
            return;
        case 0x134:
            func_80800668_gcmapDll(param_0, D_80801BA8_gcmapDll, 2);
            return;
        case 0x160:
            if (flag_getValue(0x360) != 0) {
                func_80800668_gcmapDll(param_0, D_80801BC8_gcmapDll, 4);
                return;
            }
            func_80800668_gcmapDll(param_0, D_80801BB8_gcmapDll, 4);
            return;
        case 0x18C:
            func_80800668_gcmapDll(param_0, D_80801BB8_gcmapDll, 4);
            return;
        case 0x18D:
            func_80800668_gcmapDll(param_0, D_80801BD8_gcmapDll, 4);
            return;
        case 0x194:
        case 0x195:
            func_80800668_gcmapDll(param_0, D_80801BC8_gcmapDll, 4);
    }
}

void gcmapDll_entrypoint_3(GcMap *this)
{
    s32 i;

    for (i = 0; i < 60; i++) {
        this->unk88[i] = 0;
    }
    func_800BF744(1, 0);
    gcmapDll_entrypoint_2(this);
    this->unk85 = this->unk86 = this->unk87 = 0xFF;
    this->unk17C = NULL;
    rare_memcpy(&this->unk58, func_80800000_gcmapDll(map_getCurrent()), 0xE);
    this->unk0[1].unk29 = 0;
    this->unk0[0].unk29 = 0;
    this->unk0[1].unk10[1] = NULL;
    this->unk0[0].unk10[1] = NULL;
    if (this->unk58.model[0]) {
        this->unk0[0].unkC = asset_load(this->unk58.model[0]);
        func_800D70D0(1);
        func_800D71F4(1);
        this->unk0[0].unk0 = func_800B2720(this->unk0[0].unkC);
        this->unk0[0].unk10[0] = func_800B2840(this->unk0[0].unkC);
        this->unk0[0].unk20 = func_800B284C(this->unk0[0].unkC);

        if (1) {
        }
        if (this->unk0[0].unk20 && func_800EA068(0x80)) {
            this->unk17C = _glzone_entrypoint_0(this->unk0[0].unk20);
        }

    } else {
        this->unk0[0].unkC = NULL;
        this->unk0[0].unk0 = NULL;
        this->unk0[0].unk10[0] = NULL;
        this->unk0[0].unk20 = NULL;
    }
    this->unk1B0 = NULL;
    if (this->unk58.model[1]) {
        this->unk0[1].unkC = asset_load(this->unk58.model[1]);
        func_800D70D0(1);
        func_800D71F4(1);
        this->unk0[1].unk0 = func_800B2720(this->unk0[1].unkC);
        this->unk0[1].unk10[0] = func_800B2840(this->unk0[1].unkC);
        this->unk0[1].unk20 = func_800B284C(this->unk0[1].unkC);
    } else {
        this->unk0[1].unkC = NULL;
        this->unk0[1].unk0 = NULL;
        this->unk0[1].unk10[0] = NULL;
        this->unk0[1].unk20 = NULL;
    }
    this->unk178 = func_800DBFF8();
    if (this->unk0[0].unkC) {
        this->unk0[0].unk28 = func_800D731C(this->unk58.model[0]);
    } else {
        this->unk0[0].unk28 = 0;
    }
    if (this->unk0[1].unkC) {
        this->unk0[1].unk28 = func_800D731C(this->unk58.model[1]);
    } else {
        this->unk0[1].unk28 = 0;
    }
    if (this->unk0[0].unk0) {
        this->unk0[0].unk2A = 1;
    } else {
        this->unk0[0].unk2A = 0;
    }
    if (this->unk0[1].unk0) {
        this->unk0[1].unk2A = 1;
    } else {
        this->unk0[1].unk2A = 0;
    }
    _gcmapsects_entrypoint_15(this);
    func_808005A8_gcmapDll(this);
    this->unk0[0].unk2B = this->unk0[1].unk2B = 1;
}

void func_80800A94_gcmapDll(GcMap *param_0, s32 param_1)
{
    GcMapModel *local_0;
    local_0 = &param_0->unk0[param_1];
    if (local_0->unk24 != NULL) {
        _dbtex_entrypoint_1(local_0->unk24);
        local_0->unk24 = NULL;
    }
    if (local_0->unk10[1] != NULL)
        func_800B23E0(local_0->unk10[1]);
    if (local_0->unk4 != 0)
        _glidmake_entrypoint_4(local_0->unk4);
    if (local_0->unk8 != NULL) {
        _rtlight_entrypoint_0(local_0->unk8);
        local_0->unk8 = NULL;
    }
    if (local_0->unk1C != NULL) {
        _vpmodule_entrypoint_1(local_0->unk1C, local_0->unk18);
        local_0->unk1C = NULL;
    }
}

int gcmapDll_entrypoint_4(GcMap *param_0)
{
    s32 local_0;
    GcMap *local_1 = param_0;
    for (local_0 = 0; local_0 < 2; local_0++) {
        func_80800A94_gcmapDll(local_1, local_0);
    }

    if (local_1->unk0[0].unkC != NULL) {
        func_800D70F8(local_1->unk58.model[0], 0);
        func_800D721C(local_1->unk58.model[0], 0);
        func_800D6CEC(local_1->unk58.model[0]);
        local_1->unk0[0].unkC = NULL;
    }
    if (local_1->unk0[1].unkC != NULL) {
        func_800D70F8(local_1->unk58.model[1], 0);
        func_800D721C(local_1->unk58.model[1], 0);
        func_800D6CEC(local_1->unk58.model[1]);
        local_1->unk0[1].unkC = NULL;
    }
    if (local_1->unk17C != NULL) {
        _glzone_entrypoint_1(local_1->unk17C);
    }
    func_800DBFD8(local_1->unk178);
    if (local_1->unk77 != 0) {
        _gcmapsects_entrypoint_16(local_1);
    }
}

s32 gcmapDll_entrypoint_5(void)
{
    s32 local_0;
    s32 local_1;

    local_0 = map_getCurrent();
    for (local_1 = 0; D_80801BE8_gcmapDll[local_1].map != -1; local_1++) {
        if (local_0 == D_80801BE8_gcmapDll[local_1].map) {
            break;
        }
    }
    return D_80801BE8_gcmapDll[local_1].region;
}

void gcmapDll_entrypoint_6(GcMap *param_0, s32 param_1)
{
    MapEnt *local_0;
    local_0 = func_80800000_gcmapDll(param_1);
    if (local_0->model[0] != 0) {
        func_800D5B24();
        param_0->unk0[0].unk24 =
            _dbtex_entrypoint_0(func_800B27FC(asset_load(local_0->model[0])));
    }
    if (local_0->model[1] != 0) {
        func_800D5B24();
        param_0->unk0[1].unk24 =
            _dbtex_entrypoint_0(func_800B27FC(asset_load(local_0->model[1])));
    }
}
